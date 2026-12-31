#include "global.h"
#include "campus_life.h"
#include "berry.h"
#include "easy_chat.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "field_name_box.h"
#include "fieldmap.h"
#include "item.h"
#include "item_menu.h"
#include "main.h"
#include "overworld.h"
#include "random.h"
#include "rtc.h"
#include "string_util.h"
#include "constants/berry.h"
#include "constants/characters.h"
#include "constants/easy_chat.h"
#include "constants/event_objects.h"
#include "constants/flags.h"
#include "constants/items.h"
#include "constants/vars.h"

// Save layout (all in vars freed from unused Hoenn route states, see constants/vars.h):
//   VAR_CAMPUS_STUDENT_n_ID     personality 0-3, girl 4, likes both 5, ambition 6-7, interest 8-10, quirk 11-13
//   VAR_CAMPUS_STUDENT_n_BOND   affinity low byte, trust high byte (0-100 each)
//   VAR_CAMPUS_STUDENT_n_HEART  romance 0-6, status 7-8, special events done 9-12
//   VAR_CAMPUS_STUDENT_n_LAST_GIFT  last item given (repeat gifts count for less)
//   VAR_CAMPUS_PLAYER_STYLE     player tendencies, one signed nibble per axis
//   VAR_CAMPUS_STATE            bit 0 setup done, bit 1 tour done, bit 2 met Paige, bits 4-5 next class discussion student
//   Daily flags FLAG_DAILY_CAMPUS_Sn_* reset every day: talk count (2 bits), gift, hangout.

#define STATE_SETUP_DONE    (1 << 0)
#define STATE_TOUR_DONE     (1 << 1)
#define STATE_MET_PAIGE     (1 << 2)
#define STATE_DISCUSS_SHIFT 4

#define ID_PERSONALITY(v)   ((v) & 0xF)
#define ID_IS_GIRL(v)       (((v) >> 4) & 1)
#define ID_LIKES_BOTH(v)    (((v) >> 5) & 1)
#define ID_AMBITION(v)      (((v) >> 6) & 3)
#define ID_INTEREST(v)      (((v) >> 8) & 7)
#define ID_QUIRK(v)         (((v) >> 11) & 7)

#define HEART_ROMANCE(v)    ((v) & 0x7F)
#define HEART_STATUS(v)     (((v) >> 7) & 3)
#define HEART_EVENTS(v)     (((v) >> 9) & 0xF)

#define STAT_MAX 100

#define FRIEND_AFFINITY       20
#define CLOSE_AFFINITY        45
#define CLOSE_TRUST           25
#define DATE_MIN_ROMANCE      20
#define CONFESS_ROMANCE       60
#define CONFESS_TRUST         50

EWRAM_DATA u8 gCampusLifeText[1000] = {0};
static EWRAM_DATA u8 sCampusLifeNarration[160] = {0};
static EWRAM_DATA u16 sCampusWord = 0;
static EWRAM_DATA u8 sLastEventTier = 0; // Tier CampusLife_CompleteEvent just finished, for CampusLife_EventAfterword
static EWRAM_DATA u8 sStudentMapLoc = CAMPUS_LOC_NONE; // CAMPUS_LOC_* of the map the students were last set up on

static const u16 sIdVars[CAMPUS_STUDENT_COUNT] = {VAR_CAMPUS_STUDENT_0_ID, VAR_CAMPUS_STUDENT_1_ID, VAR_CAMPUS_STUDENT_2_ID, VAR_CAMPUS_STUDENT_3_ID};
static const u16 sBondVars[CAMPUS_STUDENT_COUNT] = {VAR_CAMPUS_STUDENT_0_BOND, VAR_CAMPUS_STUDENT_1_BOND, VAR_CAMPUS_STUDENT_2_BOND, VAR_CAMPUS_STUDENT_3_BOND};
static const u16 sHeartVars[CAMPUS_STUDENT_COUNT] = {VAR_CAMPUS_STUDENT_0_HEART, VAR_CAMPUS_STUDENT_1_HEART, VAR_CAMPUS_STUDENT_2_HEART, VAR_CAMPUS_STUDENT_3_HEART};
static const u16 sGiftVars[CAMPUS_STUDENT_COUNT] = {VAR_CAMPUS_STUDENT_0_LAST_GIFT, VAR_CAMPUS_STUDENT_1_LAST_GIFT, VAR_CAMPUS_STUDENT_2_LAST_GIFT, VAR_CAMPUS_STUDENT_3_LAST_GIFT};
static const u16 sTalkAFlags[CAMPUS_STUDENT_COUNT] = {FLAG_DAILY_CAMPUS_S0_TALK_A, FLAG_DAILY_CAMPUS_S1_TALK_A, FLAG_DAILY_CAMPUS_S2_TALK_A, FLAG_DAILY_CAMPUS_S3_TALK_A};
static const u16 sTalkBFlags[CAMPUS_STUDENT_COUNT] = {FLAG_DAILY_CAMPUS_S0_TALK_B, FLAG_DAILY_CAMPUS_S1_TALK_B, FLAG_DAILY_CAMPUS_S2_TALK_B, FLAG_DAILY_CAMPUS_S3_TALK_B};
static const u16 sGiftFlags[CAMPUS_STUDENT_COUNT] = {FLAG_DAILY_CAMPUS_S0_GIFT, FLAG_DAILY_CAMPUS_S1_GIFT, FLAG_DAILY_CAMPUS_S2_GIFT, FLAG_DAILY_CAMPUS_S3_GIFT};
static const u16 sDateFlags[CAMPUS_STUDENT_COUNT] = {FLAG_DAILY_CAMPUS_S0_DATE, FLAG_DAILY_CAMPUS_S1_DATE, FLAG_DAILY_CAMPUS_S2_DATE, FLAG_DAILY_CAMPUS_S3_DATE};
static const u16 sEventFlags[CAMPUS_STUDENT_COUNT] = {FLAG_DAILY_CAMPUS_S0_EVENT, FLAG_DAILY_CAMPUS_S1_EVENT, FLAG_DAILY_CAMPUS_S2_EVENT, FLAG_DAILY_CAMPUS_S3_EVENT};

// ---------------------------------------------------------------------------
// Fixed career identities
// ---------------------------------------------------------------------------

static const u8 *const sStudentNames[CAMPUS_STUDENT_COUNT][2] =
{
    [CAMPUS_STUDENT_RESEARCHER] = {COMPOUND_STRING("EZRA"),   COMPOUND_STRING("IRIS")},
    [CAMPUS_STUDENT_JOURNALIST] = {COMPOUND_STRING("THEO"),   COMPOUND_STRING("NADIA")},
    [CAMPUS_STUDENT_NURSE]      = {COMPOUND_STRING("MARCUS"), COMPOUND_STRING("CELESTE")},
    [CAMPUS_STUDENT_BATTLER]    = {COMPOUND_STRING("DANTE"),  COMPOUND_STRING("RHEA")},
};

static const u16 sStudentGfx[CAMPUS_STUDENT_COUNT][2] =
{
    [CAMPUS_STUDENT_RESEARCHER] = {OBJ_EVENT_GFX_RICH_BOY,    OBJ_EVENT_GFX_PICNICKER},
    [CAMPUS_STUDENT_JOURNALIST] = {OBJ_EVENT_GFX_REPORTER_M,  OBJ_EVENT_GFX_REPORTER_F},
    [CAMPUS_STUDENT_NURSE]      = {OBJ_EVENT_GFX_BOY_2,       OBJ_EVENT_GFX_GIRL_2},
    [CAMPUS_STUDENT_BATTLER]    = {OBJ_EVENT_GFX_BOY_3,       OBJ_EVENT_GFX_LASS},
};

static const u8 *const sCareerWhy[CAMPUS_STUDENT_COUNT] =
{
    [CAMPUS_STUDENT_RESEARCHER] = COMPOUND_STRING("I'm on the RESEARCHER track up in\nthe SCIENCE CENTER.\pPOKéMON still do things nobody can\nexplain. That drives me nuts."),
    [CAMPUS_STUDENT_JOURNALIST] = COMPOUND_STRING("I'm on the JOURNALIST track at the\nMEDIA CENTER.\pEvery TRAINER has a story. Most of\nthem never get told."),
    [CAMPUS_STUDENT_NURSE]      = COMPOUND_STRING("I'm on the NURSE track. I do my\nshifts at the HEALTH CENTER.\pBattles are fun to watch, but\nsomebody has to patch them up."),
    [CAMPUS_STUDENT_BATTLER]    = COMPOUND_STRING("I'm on the BATTLER track. You'll\nfind me at the GYMNASIUM.\pNot varsity yet. Yet."),
};

static const u8 *const sAmbitions[CAMPUS_STUDENT_COUNT][4] =
{
    [CAMPUS_STUDENT_RESEARCHER] =
    {
        COMPOUND_STRING("document a POKéMON behavior\nnobody has ever recorded"),
        COMPOUND_STRING("run my own field station out\nin the wild"),
        COMPOUND_STRING("work under a real regional\nPOKéMON PROFESSOR"),
        COMPOUND_STRING("write the textbook freshmen\nwill groan about"),
    },
    [CAMPUS_STUDENT_JOURNALIST] =
    {
        COMPOUND_STRING("anchor the evening news on\nregional TV"),
        COMPOUND_STRING("run an investigative column\nthat actually changes things"),
        COMPOUND_STRING("call play-by-play for the\nbig POKéMON LEAGUE matches"),
        COMPOUND_STRING("photograph every POKéMON\nin the region"),
    },
    [CAMPUS_STUDENT_NURSE] =
    {
        COMPOUND_STRING("run my very own POKéMON\nCENTER"),
        COMPOUND_STRING("be a rescue medic who works\nwith the RANGERS"),
        COMPOUND_STRING("specialize in EGGS and\nnewborn POKéMON"),
        COMPOUND_STRING("open a free clinic in a\nsmall town"),
    },
    [CAMPUS_STUDENT_BATTLER] =
    {
        COMPOUND_STRING("go pro on the battle\ncircuit"),
        COMPOUND_STRING("become a GYM LEADER\nsomeday"),
        COMPOUND_STRING("coach a team like COACH\nBRIGGS does"),
        COMPOUND_STRING("win the Collegiate Cup as\nteam captain"),
    },
};

static const u8 *const sStruggles[CAMPUS_STUDENT_COUNT] =
{
    [CAMPUS_STUDENT_RESEARCHER] = COMPOUND_STRING("Honestly? Half my experiments\nfail, and I start wondering if I'm\lcut out for this."),
    [CAMPUS_STUDENT_JOURNALIST] = COMPOUND_STRING("Honestly? I'm scared that one bad\nstory could end my career before\lit even starts."),
    [CAMPUS_STUDENT_NURSE]      = COMPOUND_STRING("Honestly? Some nights a POKéMON\ncomes in that I can't help.\pThose nights stay with me."),
    [CAMPUS_STUDENT_BATTLER]    = COMPOUND_STRING("Honestly? Every loss feels like\nproof I'm not good enough.\pI hate that it gets to me."),
};

static const u8 *const sInterests[8] =
{
    COMPOUND_STRING("cooking"), COMPOUND_STRING("old movies"), COMPOUND_STRING("stargazing"), COMPOUND_STRING("birdwatching"),
    COMPOUND_STRING("making music"), COMPOUND_STRING("card games"), COMPOUND_STRING("long-distance running"), COMPOUND_STRING("baking"),
};

static const u8 *const sQuirks[8] =
{
    COMPOUND_STRING("I carry snacks for every\nPOKéMON I might meet."),
    COMPOUND_STRING("I talk to my POKéMON like it's\nmy roommate. It talks back. Sort of."),
    COMPOUND_STRING("I hum when I'm nervous. Loudly.\nIn exams."),
    COMPOUND_STRING("I never fall asleep before two in\nthe morning."),
    COMPOUND_STRING("I keep a lucky charm in every\npocket. Every single one."),
    COMPOUND_STRING("I'm trying to quit smoking. The\nSTEAM PLANT crowd isn't helping."),
    COMPOUND_STRING("I collect BOTTLE CAPS. Don't\nlaugh."),
    COMPOUND_STRING("I'm secretly scared of BUG\nPOKéMON. Tell no one."),
};

// ---------------------------------------------------------------------------
// Personalities. Ids are bit combinations: outgoing 1, imaginative 2, spontaneous 4, competitive 8.
// Each personality loves certain gifts and dislikes what its opposite (id ^ 15) loves.
// ---------------------------------------------------------------------------

struct CampusPersonality
{
    const u8 *name;
    const u8 *greeting;
    const u8 *giftHint;
    const u8 *hangout;
    const u16 *loves;
};

static const u16 sLoves_Traditionalist[] = {ITEM_POKE_BALL, ITEM_POTION, ITEM_ORAN_BERRY, ITEM_MOOMOO_MILK, ITEM_NONE};
static const u16 sLoves_Caretaker[]      = {ITEM_FULL_HEAL, ITEM_REVIVE, ITEM_LUM_BERRY, ITEM_SOOTHE_BELL, ITEM_NONE};
static const u16 sLoves_Idealist[]       = {ITEM_HEART_SCALE, ITEM_PEARL, ITEM_BIG_PEARL, ITEM_SHELL_BELL, ITEM_NONE};
static const u16 sLoves_Visionary[]      = {ITEM_STARDUST, ITEM_STAR_PIECE, ITEM_COMET_SHARD, ITEM_MOON_STONE, ITEM_NONE};
static const u16 sLoves_Observer[]       = {ITEM_SCOPE_LENS, ITEM_WIDE_LENS, ITEM_ZOOM_LENS, ITEM_BRIGHT_POWDER, ITEM_NONE};
static const u16 sLoves_Adventurer[]     = {ITEM_ESCAPE_ROPE, ITEM_MAX_REPEL, ITEM_TINY_MUSHROOM, ITEM_HARD_STONE, ITEM_NONE};
static const u16 sLoves_Dreamer[]        = {ITEM_SHOAL_SHELL, ITEM_BLUE_SHARD, ITEM_SWEET_HEART, ITEM_PINK_SCARF, ITEM_NONE};
static const u16 sLoves_FreeSpirit[]     = {ITEM_HONEY, ITEM_LAVA_COOKIE, ITEM_RAGE_CANDY_BAR, ITEM_SODA_POP, ITEM_NONE};
static const u16 sLoves_Perfectionist[]  = {ITEM_PP_UP, ITEM_ELIXIR, ITEM_MAX_POTION, ITEM_FULL_RESTORE, ITEM_NONE};
static const u16 sLoves_Organizer[]      = {ITEM_SUPER_POTION, ITEM_REPEL, ITEM_ANTIDOTE, ITEM_GREAT_BALL, ITEM_NONE};
static const u16 sLoves_Scholar[]        = {ITEM_HELIX_FOSSIL, ITEM_DOME_FOSSIL, ITEM_OLD_AMBER, ITEM_RARE_BONE, ITEM_NONE};
static const u16 sLoves_Showman[]        = {ITEM_RED_SCARF, ITEM_YELLOW_SCARF, ITEM_SILK_SCARF, ITEM_SHINY_STONE, ITEM_NONE};
static const u16 sLoves_Strategist[]     = {ITEM_EVERSTONE, ITEM_DIRE_HIT, ITEM_X_ACCURACY, ITEM_GUARD_SPEC, ITEM_NONE};
static const u16 sLoves_Maverick[]       = {ITEM_TOXIC_ORB, ITEM_FLAME_ORB, ITEM_IRON_BALL, ITEM_RING_TARGET, ITEM_NONE};
static const u16 sLoves_Enigma[]         = {ITEM_DUSK_STONE, ITEM_SPELL_TAG, ITEM_CLEANSE_TAG, ITEM_ODD_KEYSTONE, ITEM_NONE};
static const u16 sLoves_Innovator[]      = {ITEM_UPGRADE, ITEM_METAL_COAT, ITEM_MAGNET, ITEM_ELECTIRIZER, ITEM_NONE};

static const struct CampusPersonality sPersonalities[CAMPUS_PERSONALITY_COUNT] =
{
    [CAMPUS_PERSONALITY_TRADITIONALIST] =
    {
        .name = COMPOUND_STRING("TRADITIONALIST"),
        .greeting = COMPOUND_STRING("Same bench, same time, every day.\nI like knowing where I stand."),
        .giftHint = COMPOUND_STRING("I'm simple. A good old POKé BALL or\nsome MOOMOO MILK makes my day.\pClassic things never go out of\nstyle."),
        .hangout = COMPOUND_STRING("You walk the old campus loop\ntogether, past the FOUNDERS'\lFOUNTAIN and the LIBRARY steps.\pThe same route they've walked a\nhundred times. It feels like home."),
        .loves = sLoves_Traditionalist,
    },
    [CAMPUS_PERSONALITY_CARETAKER] =
    {
        .name = COMPOUND_STRING("CARETAKER"),
        .greeting = COMPOUND_STRING("Did you eat today? Are your\nPOKéMON okay? Just checking!"),
        .giftHint = COMPOUND_STRING("Anything that helps POKéMON feel\nbetter. A FULL HEAL, a LUM BERRY…\pOr a SOOTHE BELL. Those are the\nsweetest."),
        .hangout = COMPOUND_STRING("You spend the afternoon at the\nPOKéMON day park, brushing coats\land refilling water bowls.\pEvery POKéMON there seems to know\nthem by name."),
        .loves = sLoves_Caretaker,
    },
    [CAMPUS_PERSONALITY_IDEALIST] =
    {
        .name = COMPOUND_STRING("IDEALIST"),
        .greeting = COMPOUND_STRING("I signed up for three volunteer\ndrives this week. Want to join one?"),
        .giftHint = COMPOUND_STRING("I keep little keepsakes. A HEART\nSCALE, a PEARL, a SHELL BELL…\pThings that mean something."),
        .hangout = COMPOUND_STRING("You help them run a campus food\ndrive, stacking boxes and making\lsigns until the sun goes down.\pThey keep smiling at you when they\nthink you're not looking."),
        .loves = sLoves_Idealist,
    },
    [CAMPUS_PERSONALITY_VISIONARY] =
    {
        .name = COMPOUND_STRING("VISIONARY"),
        .greeting = COMPOUND_STRING("Ten years from now, this whole\nregion's going to look different.\pI want to be part of that."),
        .giftHint = COMPOUND_STRING("STARDUST, STAR PIECES, MOON\nSTONES… Anything from the sky.\pIt reminds me how big the world is."),
        .hangout = COMPOUND_STRING("You tour the SCIENCE CENTER's new\nlabs while they sketch out the\lfuture on every whiteboard.\pThey have plans for everything.\nSome of them include you."),
        .loves = sLoves_Visionary,
    },
    [CAMPUS_PERSONALITY_OBSERVER] =
    {
        .name = COMPOUND_STRING("OBSERVER"),
        .greeting = COMPOUND_STRING("…Oh. Hi. I was watching that\nPIDGEY. It's been circling for an\lhour."),
        .giftHint = COMPOUND_STRING("Lenses. A SCOPE LENS, a WIDE LENS,\na ZOOM LENS…\pAnything that helps me see better."),
        .hangout = COMPOUND_STRING("You take a slow, quiet walk along\nthe edge of campus.\pThey point out a dozen little things\nyou'd never have noticed alone."),
        .loves = sLoves_Observer,
    },
    [CAMPUS_PERSONALITY_ADVENTURER] =
    {
        .name = COMPOUND_STRING("ADVENTURER"),
        .greeting = COMPOUND_STRING("Hey! I found a trail behind the\nSTEAM PLANT nobody uses. Let's go!"),
        .giftHint = COMPOUND_STRING("Gear for the road! ESCAPE ROPES,\nMAX REPELS, weird stuff you find\lin caves…\pA HARD STONE? Love it."),
        .hangout = COMPOUND_STRING("You go exploring off the trail\nnorth of campus and get a little\llost on purpose.\pThey laugh the whole way back."),
        .loves = sLoves_Adventurer,
    },
    [CAMPUS_PERSONALITY_DREAMER] =
    {
        .name = COMPOUND_STRING("DREAMER"),
        .greeting = COMPOUND_STRING("Did you ever notice the clouds\nover the quad look like LAPRAS?"),
        .giftHint = COMPOUND_STRING("Pretty things I can make art with.\nSHOAL SHELLS, BLUE SHARDS…\pA SWEET HEART is basically a\nsculpture you can eat."),
        .hangout = COMPOUND_STRING("You find a hill above WILLOW LAKE\nand watch the clouds drift by.\pThey sketch the view. You end up in\nthe corner of the drawing."),
        .loves = sLoves_Dreamer,
    },
    [CAMPUS_PERSONALITY_FREE_SPIRIT] =
    {
        .name = COMPOUND_STRING("FREE SPIRIT"),
        .greeting = COMPOUND_STRING("I skipped my plans today.\nPlans are overrated anyway!"),
        .giftHint = COMPOUND_STRING("Surprise me! HONEY, LAVA COOKIES,\nSODA POP…\pIf it's sweet and random, I'm in."),
        .hangout = COMPOUND_STRING("They grab your hand and drag you\nonto the first bus out of town.\pNeither of you knows where it goes.\nThat's the whole point."),
        .loves = sLoves_FreeSpirit,
    },
    [CAMPUS_PERSONALITY_PERFECTIONIST] =
    {
        .name = COMPOUND_STRING("PERFECTIONIST"),
        .greeting = COMPOUND_STRING("I re-wrote my notes three times.\nThey're almost good enough now."),
        .giftHint = COMPOUND_STRING("Quality matters. PP UPS, ELIXIRS,\nMAX POTIONS…\pIf it's the best version of\nsomething, I'll treasure it."),
        .hangout = COMPOUND_STRING("You share a quiet table at the\ncampus café and study together.\pThey correct your notes. Gently.\nThen they buy you a cocoa."),
        .loves = sLoves_Perfectionist,
    },
    [CAMPUS_PERSONALITY_ORGANIZER] =
    {
        .name = COMPOUND_STRING("ORGANIZER"),
        .greeting = COMPOUND_STRING("I'm putting together a study group.\nYou're in. I already wrote you down."),
        .giftHint = COMPOUND_STRING("Useful supplies, honestly. SUPER\nPOTIONS, REPELS, GREAT BALLS…\pI hand them out to the whole floor."),
        .hangout = COMPOUND_STRING("You help them run a study session\nat the student union.\pThey keep the whole table on\nschedule. Everyone aces the quiz."),
        .loves = sLoves_Organizer,
    },
    [CAMPUS_PERSONALITY_SCHOLAR] =
    {
        .name = COMPOUND_STRING("SCHOLAR"),
        .greeting = COMPOUND_STRING("Did you read the new paper on\nEVOLUTION STONES? It's fascinating!"),
        .giftHint = COMPOUND_STRING("Research materials! Fossils, OLD\nAMBER, a RARE BONE…\pThe older, the better."),
        .hangout = COMPOUND_STRING("You spend hours in the CULTURAL\nMUSEUM reading every placard.\pThey know more than the placards\ndo. They tell you all of it."),
        .loves = sLoves_Scholar,
    },
    [CAMPUS_PERSONALITY_SHOWMAN] =
    {
        .name = COMPOUND_STRING("SHOWMAN"),
        .greeting = COMPOUND_STRING("{PLAYER}! Did you see me on the\ncampus radio? Everyone did!"),
        .giftHint = COMPOUND_STRING("Something with flair! A bright\nSCARF, a SHINY STONE…\pIf it sparkles on stage, I want it."),
        .hangout = COMPOUND_STRING("You watch them rehearse a skit on\nthe quad lawn.\pThey pull you into the scene. A\ncrowd gathers anyway."),
        .loves = sLoves_Showman,
    },
    [CAMPUS_PERSONALITY_STRATEGIST] =
    {
        .name = COMPOUND_STRING("STRATEGIST"),
        .greeting = COMPOUND_STRING("I've planned out my whole week.\nYou were on it. Right about now."),
        .giftHint = COMPOUND_STRING("Planners and reference books are\nmy thing. In POKéMON terms?\pAn EVERSTONE or a DIRE HIT. Tools\nfor people who plan ahead."),
        .hangout = COMPOUND_STRING("You play strategy board games in\nthe union lounge all afternoon.\pThey win most rounds. The one you\nwin, they talk about all day."),
        .loves = sLoves_Strategist,
    },
    [CAMPUS_PERSONALITY_MAVERICK] =
    {
        .name = COMPOUND_STRING("MAVERICK"),
        .greeting = COMPOUND_STRING("Everyone says don't. So naturally,\nI'm going to."),
        .giftHint = COMPOUND_STRING("Weird stuff nobody else wants.\nA TOXIC ORB, an IRON BALL…\pIf the manual says don't, I'll\ntake two."),
        .hangout = COMPOUND_STRING("They talk you into trying the\nweirdest thing on the café menu.\pIt's terrible. You both laugh so hard\nyou get asked to leave."),
        .loves = sLoves_Maverick,
    },
    [CAMPUS_PERSONALITY_ENIGMA] =
    {
        .name = COMPOUND_STRING("ENIGMA"),
        .greeting = COMPOUND_STRING("…You found me. Most people don't\nbother looking."),
        .giftHint = COMPOUND_STRING("Something uncommon. A DUSK STONE,\na SPELL TAG…\pThoughtful beats expensive."),
        .hangout = COMPOUND_STRING("You sit in an empty classroom while\nthe rest of campus is at lunch.\pThey tell you things they've never\ntold anyone. You can tell."),
        .loves = sLoves_Enigma,
    },
    [CAMPUS_PERSONALITY_INNOVATOR] =
    {
        .name = COMPOUND_STRING("INNOVATOR"),
        .greeting = COMPOUND_STRING("I rewired the dorm microwave. It\nnow plays music. Mostly on purpose."),
        .giftHint = COMPOUND_STRING("Gadgets and gizmos! An UP-GRADE,\nMETAL COAT, MAGNET…\pExperimental stuff is the best."),
        .hangout = COMPOUND_STRING("You try out every new gadget at\nthe tech fair in the MEDIA CENTER.\pThey take apart two of them.\nNobody notices. Probably."),
        .loves = sLoves_Innovator,
    },
};

// Hangouts in the evening or at night. The `hangout` text above is the daytime version.
static const u8 *const sHangoutsNight[CAMPUS_PERSONALITY_COUNT] =
{
    [CAMPUS_PERSONALITY_TRADITIONALIST] = COMPOUND_STRING("You walk the old campus loop under\nthe lamps, past the quiet FOUNDERS'\lFOUNTAIN.\pThey know every bench by heart.\nTonight, they save one for you."),
    [CAMPUS_PERSONALITY_CARETAKER]      = COMPOUND_STRING("You help settle the POKéMON at\nthe day park's overnight kennels.\pA little SKITTY dozes off in their\narms. Neither of you dares move."),
    [CAMPUS_PERSONALITY_IDEALIST]       = COMPOUND_STRING("You fold flyers for tomorrow's food\ndrive in a corner of the union.\pThey hum while they work. Every\nflyer gets a little drawn heart."),
    [CAMPUS_PERSONALITY_VISIONARY]      = COMPOUND_STRING("You sit on the roof of the\nSCIENCE CENTER and talk about the\lfuture until the stars come out.\pThey have plans for everything.\nSome of them include you."),
    [CAMPUS_PERSONALITY_OBSERVER]       = COMPOUND_STRING("You lie on the quad lawn and watch\nfor HOOTHOOT in the dark trees.\pThey whisper a fact about each one.\nYou spot the last one first."),
    [CAMPUS_PERSONALITY_ADVENTURER]     = COMPOUND_STRING("You sneak out to the trail north of\ncampus with one flashlight.\pEvery rustle makes them grab your\narm. They swear it's for your sake."),
    [CAMPUS_PERSONALITY_DREAMER]        = COMPOUND_STRING("You find a hill above WILLOW LAKE\nand watch the moon rise.\pThey sketch the view by its light.\nYou end up in the corner of it."),
    [CAMPUS_PERSONALITY_FREE_SPIRIT]    = COMPOUND_STRING("They grab your hand and drag you\nonto the last bus out of town.\pNeither of you knows where it goes.\nYou both make it back by dawn."),
    [CAMPUS_PERSONALITY_PERFECTIONIST]  = COMPOUND_STRING("You share a desk in the LIBRARY's\nlate-night study room.\pThey correct your notes. Gently.\nThen they share their cocoa."),
    [CAMPUS_PERSONALITY_ORGANIZER]      = COMPOUND_STRING("You help run a group trivia night\nat the student union.\pThey keep the whole room on\nschedule. Your team wins."),
    [CAMPUS_PERSONALITY_SCHOLAR]        = COMPOUND_STRING("The CULTURAL MUSEUM is closed, so\nthey give you the tour from memory,\lright there on the front steps.\pThey don't miss a single placard."),
    [CAMPUS_PERSONALITY_SHOWMAN]        = COMPOUND_STRING("You go to an open-mic night at the\nstudent union.\pThey drag you up on stage. The\ncrowd goes wild anyway."),
    [CAMPUS_PERSONALITY_STRATEGIST]     = COMPOUND_STRING("You play strategy board games in\nthe union lounge until closing.\pThey win most rounds. The one you\nwin, they talk about all night."),
    [CAMPUS_PERSONALITY_MAVERICK]       = COMPOUND_STRING("They talk you into the weirdest\nthing at the late-night food cart.\pIt's terrible. You both laugh until\nthe cart closes."),
    [CAMPUS_PERSONALITY_ENIGMA]         = COMPOUND_STRING("You talk late into the night in an\nempty lecture hall.\pThey tell you things they've never\ntold anyone. You can tell."),
    [CAMPUS_PERSONALITY_INNOVATOR]      = COMPOUND_STRING("You stay late in the MEDIA CENTER\nwhile they fix a broken radio.\pIt picks up a station three regions\naway. They high-five you."),
};

static const u16 sCareerLikes[CAMPUS_STUDENT_COUNT][5] =
{
    [CAMPUS_STUDENT_RESEARCHER] = {ITEM_FIRE_STONE, ITEM_WATER_STONE, ITEM_THUNDER_STONE, ITEM_LEAF_STONE, ITEM_NONE},
    [CAMPUS_STUDENT_JOURNALIST] = {ITEM_FRESH_WATER, ITEM_LEMONADE, ITEM_BERRY_JUICE, ITEM_MOOMOO_MILK, ITEM_NONE},
    [CAMPUS_STUDENT_NURSE]      = {ITEM_POTION, ITEM_SUPER_POTION, ITEM_FULL_HEAL, ITEM_REVIVE, ITEM_NONE},
    [CAMPUS_STUDENT_BATTLER]    = {ITEM_PROTEIN, ITEM_IRON, ITEM_CALCIUM, ITEM_X_ATTACK, ITEM_NONE},
};

// What each student gives back, by relationship status.
static const u16 sReturnGifts[CAMPUS_STUDENT_COUNT][4] =
{
    [CAMPUS_STUDENT_RESEARCHER] = {ITEM_POKE_BALL, ITEM_GREAT_BALL, ITEM_ULTRA_BALL, ITEM_RARE_CANDY},
    [CAMPUS_STUDENT_JOURNALIST] = {ITEM_FRESH_WATER, ITEM_SODA_POP, ITEM_LEMONADE, ITEM_PP_UP},
    [CAMPUS_STUDENT_NURSE]      = {ITEM_POTION, ITEM_SUPER_POTION, ITEM_HYPER_POTION, ITEM_REVIVE},
    [CAMPUS_STUDENT_BATTLER]    = {ITEM_X_ATTACK, ITEM_X_SPEED, ITEM_PROTEIN, ITEM_HP_UP},
};

// What each student gives back for a gift they didn't like: a common item their track keeps plenty of.
static const u16 sDislikedReturnGifts[CAMPUS_STUDENT_COUNT] =
{
    [CAMPUS_STUDENT_RESEARCHER] = ITEM_POKE_BALL,
    [CAMPUS_STUDENT_JOURNALIST] = ITEM_FRESH_WATER,
    [CAMPUS_STUDENT_NURSE]      = ITEM_POTION,
    [CAMPUS_STUDENT_BATTLER]    = ITEM_ORAN_BERRY,
};

static const u8 *const sDislikedReturnLines[CAMPUS_STUDENT_COUNT] =
{
    [CAMPUS_STUDENT_RESEARCHER] = COMPOUND_STRING("\pUm… here, take this. The lab\norders them by the crate."),
    [CAMPUS_STUDENT_JOURNALIST] = COMPOUND_STRING("\pHere… the newsroom fridge is full\nof these anyway."),
    [CAMPUS_STUDENT_NURSE]      = COMPOUND_STRING("\pUm, here. There's a whole closet of\nthese at the HEALTH CENTER."),
    [CAMPUS_STUDENT_BATTLER]    = COMPOUND_STRING("\pHere. COACH BRIGGS hands these\nout after every practice."),
};

// ---------------------------------------------------------------------------
// Reusable dialogue pieces (shared by every personality that has the trait)
// ---------------------------------------------------------------------------

static const u8 *const sStatusGreetings[4] =
{
    COMPOUND_STRING("Oh, hi, {PLAYER}."),
    COMPOUND_STRING("Hey, {PLAYER}! Good to see you."),
    COMPOUND_STRING("{PLAYER}! I was hoping you'd\nstop by."),
    COMPOUND_STRING("{PLAYER}… hi. You look nice\ntoday."),
};

// sPeoplePrefs[axis][pole]: what kind of people this student gets along with.
static const u8 *const sPeoplePrefs[CAMPUS_AXIS_COUNT][2] =
{
    [CAMPUS_AXIS_SOCIAL] =
    {
        COMPOUND_STRING("I like people who don't need to\nfill every silence.\pQuiet company is the best company."),
        COMPOUND_STRING("I like people who are easy to talk\nto. Awkward silences make me itch."),
    },
    [CAMPUS_AXIS_IMAGINATION] =
    {
        COMPOUND_STRING("I trust people who think things\nthrough. Show me the numbers!"),
        COMPOUND_STRING("I love people with wild ideas.\nThe weirder, the better."),
    },
    [CAMPUS_AXIS_SPONTANEITY] =
    {
        COMPOUND_STRING("People who keep their word are\neverything to me. Plans matter."),
        COMPOUND_STRING("I get along with people who can\nroll with it. Life's not a syllabus."),
    },
    [CAMPUS_AXIS_COMPETITION] =
    {
        COMPOUND_STRING("I like people who help each other\nout. We all do better together."),
        COMPOUND_STRING("Give me a rival any day. Someone\nwho pushes me to be better."),
    },
};

// Reactions to a conversation tone. [tone] where tone = axis * 2 + pole.
static const u8 *const sToneAgree[8] =
{
    [CAMPUS_TONE_RESERVED]    = COMPOUND_STRING("Yeah… me too. Sometimes the quiet\nis the best part."),
    [CAMPUS_TONE_OUTGOING]    = COMPOUND_STRING("Ha! You're a people person.\nI knew we'd get along!"),
    [CAMPUS_TONE_LOGICAL]     = COMPOUND_STRING("Exactly! Somebody who actually\nthinks. Finally."),
    [CAMPUS_TONE_IMAGINATIVE] = COMPOUND_STRING("Ooh, I love that. Your brain\nworks the way mine does."),
    [CAMPUS_TONE_PLANNED]     = COMPOUND_STRING("Right? Having a plan just feels\nbetter. You get it."),
    [CAMPUS_TONE_SPONTANEOUS] = COMPOUND_STRING("Yes! Just go for it! That's the\nspirit!"),
    [CAMPUS_TONE_COOPERATIVE] = COMPOUND_STRING("That's so sweet. We really are\nbetter together."),
    [CAMPUS_TONE_COMPETITIVE] = COMPOUND_STRING("Heh. Now THAT'S an answer.\nI like your fire."),
};

static const u8 *const sToneDisagree[8] =
{
    [CAMPUS_TONE_RESERVED]    = COMPOUND_STRING("Huh. I'd go crazy without people\naround, but okay. Honest answer."),
    [CAMPUS_TONE_OUTGOING]    = COMPOUND_STRING("Really? Crowds wear me out.\nBut I see why you'd like that."),
    [CAMPUS_TONE_LOGICAL]     = COMPOUND_STRING("Hmm. A little dry for me, but\nyou're not wrong."),
    [CAMPUS_TONE_IMAGINATIVE] = COMPOUND_STRING("…That's a little out there.\nI'll think about it."),
    [CAMPUS_TONE_PLANNED]     = COMPOUND_STRING("A plan? Boring! …Okay, maybe a\nlittle useful."),
    [CAMPUS_TONE_SPONTANEOUS] = COMPOUND_STRING("Whoa, whoa. Look before you leap,\nokay? But I admire the guts."),
    [CAMPUS_TONE_COOPERATIVE] = COMPOUND_STRING("Together, huh? I'd rather earn it\nmyself. But that's kind of nice."),
    [CAMPUS_TONE_COMPETITIVE] = COMPOUND_STRING("Always about winning with you?\nGuess somebody has to be."),
};

// Said when the player keeps leaning hard one way. [axis][pole]
static const u8 *const sRecognize[CAMPUS_AXIS_COUNT][2] =
{
    [CAMPUS_AXIS_SOCIAL] =
    {
        COMPOUND_STRING("You're the quiet type, huh?\nYou always seem to think first."),
        COMPOUND_STRING("You can talk to anybody. I've\nwatched you do it all week."),
    },
    [CAMPUS_AXIS_IMAGINATION] =
    {
        COMPOUND_STRING("You always think things through.\nIt's kind of your thing."),
        COMPOUND_STRING("You always come up with the most\ncreative ideas. Every time."),
    },
    [CAMPUS_AXIS_SPONTANEITY] =
    {
        COMPOUND_STRING("You're a planner. I can tell.\nYou never wing anything."),
        COMPOUND_STRING("You just go for things, don't\nyou? No hesitation."),
    },
    [CAMPUS_AXIS_COMPETITION] =
    {
        COMPOUND_STRING("You always side with teamwork.\nYou really mean it, too."),
        COMPOUND_STRING("You always want to win. Always.\nI've noticed."),
    },
};

static const u8 sText_RecognizeAgree[] = _("That's what I like about you.");
static const u8 sText_RecognizeRespect[] = _("Not how I'd do it… but I respect\nit.");

static const u8 *const sWordQuestions[] =
{
    COMPOUND_STRING("Quick, one word. What makes a\ngreat TRAINER?"),
    COMPOUND_STRING("Free afternoon, no classes. What\nare you doing? One word!"),
    COMPOUND_STRING("Describe yourself in one word.\nGo!"),
    COMPOUND_STRING("What's the best part of a POKéMON\nbattle? One word."),
    COMPOUND_STRING("Perfect weekend. Sum it up in one\nword."),
    COMPOUND_STRING("What do you want people to say\nabout you? One word."),
};

static const u8 sText_WordNeutral[] = _("{STR_VAR_2}? Huh. Not what I\nexpected, but okay!");
static const u8 sText_WordHonest[] = _("{STR_VAR_2}… Yeah. Some days are\nlike that.\pThanks for being real with me.");
static const u8 sText_WordSkipped[] = _("No answer? You're mysterious.\nI'll get it out of you someday.");

static const u8 sText_Tired[] = _("Again? {PLAYER}, I love talking,\nbut I need a breather.\pCome find me tomorrow, okay?");
static const u8 sText_GiftHintIntro[] = _("Want to know a secret?");
static const u8 sText_InterestIntro[] = _("Can I tell you something? I'm\nreally into {STR_VAR_2}.\pNobody here ever asks about it.");
static const u8 sText_QuirkIntro[] = _("Confession time.");
static const u8 sText_AmbitionIntro[] = _("Someday, I want to {STR_VAR_2}.");

// Gifts
static const u8 sText_GiftAlreadyToday[] = _("You already gave me something\ntoday! Save it for tomorrow.");
static const u8 sText_GiftWhat[] = _("For me? What is it?");
static const u8 *const sGiftReactions[4][2] =
{
    // [level][outgoing]
    {COMPOUND_STRING("Oh. {STR_VAR_2}.\nThat's… not really my thing."), COMPOUND_STRING("{STR_VAR_2}? Um… thanks?\nI'll find a use for it. Maybe.")},
    {COMPOUND_STRING("{STR_VAR_2}. Thanks, that's\nthoughtful."), COMPOUND_STRING("Ooh, {STR_VAR_2}! Thanks,\n{PLAYER}!")},
    {COMPOUND_STRING("{STR_VAR_2}… I'll take good care\nof it. Really."), COMPOUND_STRING("{STR_VAR_2}? That's great!\nYou know me pretty well!")},
    {COMPOUND_STRING("…{STR_VAR_2}. How did you know?\nI… thank you. Seriously."), COMPOUND_STRING("NO WAY! {STR_VAR_2}!\nYou're the best, {PLAYER}!")},
};
static const u8 sText_GiftRepeat[] = _("\pThough… you gave me one of these\nlast time too.");
static const u8 sText_GiftReturn[] = _("\pHere, I want you to have this.\nFair trade!");

// Hangouts
static const u8 sText_HangoutAlready[] = _("We already hung out today!\nLet's do it again tomorrow.");
static const u8 sText_DateAsk[] = _("A date? With me? …Yes. Obviously,\nyes. Let's go!");
static const u8 sText_HangAsk[] = _("Hang out? Sure! I know exactly\nwhere we should go.");
static const u8 *const sHangoutReactions[2][2] =
{
    // [romantic][agree]
    {COMPOUND_STRING("{STR_VAR_1} nods along.\pThey seem to be having a nice\ntime, at least."), COMPOUND_STRING("{STR_VAR_1} grins from ear to ear.\p“This was the best day I've had\nin a while, {PLAYER}.”")},
    {COMPOUND_STRING("{STR_VAR_1} smiles, a little shyly.\p“That was… nice. Really.”"), COMPOUND_STRING("{STR_VAR_1}'s face goes pink.\p“You always know exactly what to\ndo, don't you?”")},
};
static const u8 sText_Confession[] = _("\p{STR_VAR_1}: {PLAYER}, can I say\nsomething?\pI don't want to just be friends\nanymore. I like you. A lot.\p…There. I said it.");

// Feelings
static const u8 *const sFeelingsStatus[4] =
{
    COMPOUND_STRING("You're {PLAYER}, right? We should\ntalk more. I don't know you yet."),
    COMPOUND_STRING("We're friends! Obviously!\nYou're fun to be around."),
    COMPOUND_STRING("Honestly? You're one of my\nclosest friends here."),
    COMPOUND_STRING("…You know how I feel about you.\nDon't make me say it twice."),
};
static const u8 sText_FeelingsPersonality[] = _("\pPeople say I'm a real\n{STR_VAR_2}. I think they're right.");
static const u8 sText_FeelingsLowTrust[] = _("\pI don't open up to people easily,\nthough. Give it time.");
static const u8 sText_FeelingsNeedEvent[] = _("\pFeels like we're overdue for a\nreal heart-to-heart.");
static const u8 sText_FeelingsCrush[] = _("\p…Why are you looking at me like\nthat? You're making me nervous.");

// Status changes. Narration: shown in its own box, without the student's name box (see AppendNarration).
static const u8 *const sStatusUp[4] =
{
    NULL,
    COMPOUND_STRING("{STR_VAR_1} now thinks of you as a\nFRIEND!"),
    COMPOUND_STRING("{STR_VAR_1} now thinks of you as a\nCLOSE FRIEND!"),
    COMPOUND_STRING("{STR_VAR_1} and {PLAYER} are now\nmore than friends!"),
};

// Special events
static const u8 sText_EventBond[] = _("Something between you and\n{STR_VAR_1} just changed.");
static const u8 sText_EventAgree[] = _("You really get me, {PLAYER}.\nThank you.");
static const u8 sText_EventDisagree[] = _("I didn't expect that answer…\nbut I'm glad you were honest.");

// Class discussions [competitive][outgoing]
static const u8 *const sClassComments[2][2] =
{
    // Class names run up to 19 characters ("WEATHER AND TERRAIN"), so {STR_VAR_2} gets a short line.
    {COMPOUND_STRING("{STR_VAR_1} slides a notebook over.\p“I took extra notes on\n{STR_VAR_2}.\pYou can borrow them if you want.”"),
     COMPOUND_STRING("{STR_VAR_1} stretches in their seat.\p“{STR_VAR_2} was a lot.\nWant to form a study group?”")},
    {COMPOUND_STRING("{STR_VAR_1} closes their notebook.\p“{STR_VAR_2}?\nI knew most of that. Did you?”"),
     COMPOUND_STRING("{STR_VAR_1} jumps out of their seat.\p“I'm trying {STR_VAR_2}\nout on the next TRAINER. Race you!”")},
};

static const u8 *const sClassNames[EARNEST_CLASS_COUNT] =
{
    COMPOUND_STRING("TYPE MATCHUPS"),
    COMPOUND_STRING("STATUS CONDITIONS"),
    COMPOUND_STRING("ABILITIES"),
    COMPOUND_STRING("POKéMON STATS"),
    COMPOUND_STRING("WEATHER AND TERRAIN"),
    COMPOUND_STRING("HELD ITEMS"),
    COMPOUND_STRING("PRIORITY AND SPEED"),
    COMPOUND_STRING("DOUBLE BATTLES"),
};

// Easy Chat words the students understand. Unlisted words get a neutral reaction.
#define TONE_HONEST 0xFE
static const struct { u16 word; u8 tone; } sWordTones[] =
{
    {EC_WORD_PARTY, CAMPUS_TONE_OUTGOING}, {EC_WORD_TALK, CAMPUS_TONE_OUTGOING}, {EC_WORD_CHAT, CAMPUS_TONE_OUTGOING},
    {EC_WORD_FRIEND, CAMPUS_TONE_OUTGOING}, {EC_WORD_DANCE, CAMPUS_TONE_OUTGOING}, {EC_WORD_FUNNY, CAMPUS_TONE_OUTGOING},
    {EC_WORD_HAPPY, CAMPUS_TONE_OUTGOING},
    {EC_WORD_ALONE, CAMPUS_TONE_RESERVED}, {EC_WORD_LONESOME, CAMPUS_TONE_RESERVED}, {EC_WORD_LISTEN, CAMPUS_TONE_RESERVED},
    {EC_WORD_SLEEP, CAMPUS_TONE_RESERVED}, {EC_WORD_NAP, CAMPUS_TONE_RESERVED}, {EC_WORD_HOME, CAMPUS_TONE_RESERVED},
    {EC_WORD_INSIDE, CAMPUS_TONE_RESERVED}, {EC_WORD_SECRET, CAMPUS_TONE_RESERVED},
    {EC_WORD_THINK, CAMPUS_TONE_LOGICAL}, {EC_WORD_THINKS, CAMPUS_TONE_LOGICAL}, {EC_WORD_SMART, CAMPUS_TONE_LOGICAL},
    {EC_WORD_GENIUS, CAMPUS_TONE_LOGICAL}, {EC_WORD_STUDY, CAMPUS_TONE_LOGICAL}, {EC_WORD_LEARN, CAMPUS_TONE_LOGICAL},
    {EC_WORD_CLASS, CAMPUS_TONE_LOGICAL}, {EC_WORD_SCHOOL, CAMPUS_TONE_LOGICAL}, {EC_WORD_BOOK, CAMPUS_TONE_LOGICAL},
    {EC_WORD_SKILL, CAMPUS_TONE_LOGICAL}, {EC_WORD_NEWS, CAMPUS_TONE_LOGICAL},
    {EC_WORD_DREAM, CAMPUS_TONE_IMAGINATIVE}, {EC_WORD_MUSIC, CAMPUS_TONE_IMAGINATIVE}, {EC_WORD_SONG, CAMPUS_TONE_IMAGINATIVE},
    {EC_WORD_MYSTERY, CAMPUS_TONE_IMAGINATIVE}, {EC_WORD_BEAUTIFUL, CAMPUS_TONE_IMAGINATIVE}, {EC_WORD_PRETTY, CAMPUS_TONE_IMAGINATIVE},
    {EC_WORD_CUTE, CAMPUS_TONE_IMAGINATIVE}, {EC_WORD_FASHION, CAMPUS_TONE_IMAGINATIVE}, {EC_WORD_COOL, CAMPUS_TONE_IMAGINATIVE},
    {EC_WORD_NEW, CAMPUS_TONE_IMAGINATIVE}, {EC_WORD_CAMERA, CAMPUS_TONE_IMAGINATIVE},
    {EC_WORD_ADVENTURE, CAMPUS_TONE_SPONTANEOUS}, {EC_WORD_TRAVEL, CAMPUS_TONE_SPONTANEOUS}, {EC_WORD_EXCITING, CAMPUS_TONE_SPONTANEOUS},
    {EC_WORD_WILD, CAMPUS_TONE_SPONTANEOUS}, {EC_WORD_SURPRISE, CAMPUS_TONE_SPONTANEOUS}, {EC_WORD_ENJOY, CAMPUS_TONE_SPONTANEOUS},
    {EC_WORD_GAME, CAMPUS_TONE_SPONTANEOUS}, {EC_WORD_HOBBY, CAMPUS_TONE_SPONTANEOUS}, {EC_WORD_NATURE, CAMPUS_TONE_SPONTANEOUS},
    {EC_WORD_OUTSIDE, CAMPUS_TONE_SPONTANEOUS},
    {EC_WORD_RULE, CAMPUS_TONE_PLANNED}, {EC_WORD_WORK, CAMPUS_TONE_PLANNED}, {EC_WORD_SERIOUS, CAMPUS_TONE_PLANNED},
    {EC_WORD_BUSY, CAMPUS_TONE_PLANNED}, {EC_WORD_OLD, CAMPUS_TONE_PLANNED}, {EC_WORD_STRATEGY, CAMPUS_TONE_PLANNED},
    {EC_WORD_TOGETHER, CAMPUS_TONE_COOPERATIVE}, {EC_WORD_KIND, CAMPUS_TONE_COOPERATIVE}, {EC_WORD_NICE, CAMPUS_TONE_COOPERATIVE},
    {EC_WORD_TRUST, CAMPUS_TONE_COOPERATIVE}, {EC_WORD_COUNT_ON, CAMPUS_TONE_COOPERATIVE}, {EC_WORD_FAMILY, CAMPUS_TONE_COOPERATIVE},
    {EC_WORD_WIN, CAMPUS_TONE_COMPETITIVE}, {EC_WORD_WINS, CAMPUS_TONE_COMPETITIVE}, {EC_WORD_WINNER, CAMPUS_TONE_COMPETITIVE},
    {EC_WORD_VICTORY, CAMPUS_TONE_COMPETITIVE}, {EC_WORD_BEAT, CAMPUS_TONE_COMPETITIVE}, {EC_WORD_FIGHT, CAMPUS_TONE_COMPETITIVE},
    {EC_WORD_BATTLE, CAMPUS_TONE_COMPETITIVE}, {EC_WORD_RIVAL, CAMPUS_TONE_COMPETITIVE}, {EC_WORD_CHALLENGE, CAMPUS_TONE_COMPETITIVE},
    {EC_WORD_POWER, CAMPUS_TONE_COMPETITIVE}, {EC_WORD_STRONG, CAMPUS_TONE_COMPETITIVE}, {EC_WORD_TOUGH, CAMPUS_TONE_COMPETITIVE},
    {EC_WORD_SPORTS, CAMPUS_TONE_COMPETITIVE},
    {EC_WORD_SAD, TONE_HONEST}, {EC_WORD_ANGRY, TONE_HONEST}, {EC_WORD_SCARY, TONE_HONEST}, {EC_WORD_BORING, TONE_HONEST},
};

// ---------------------------------------------------------------------------
// Save data helpers
// ---------------------------------------------------------------------------

static inline u16 GetId(u8 s)       { return VarGet(sIdVars[s]); }
static inline u8 GetPersonality(u8 s) { return ID_PERSONALITY(GetId(s)); }
static inline u8 GetAffinity(u8 s)  { return VarGet(sBondVars[s]) & 0xFF; }
static inline u8 GetTrust(u8 s)     { return VarGet(sBondVars[s]) >> 8; }
static inline u8 GetRomance(u8 s)   { return HEART_ROMANCE(VarGet(sHeartVars[s])); }
static inline u8 GetStatus(u8 s)    { return HEART_STATUS(VarGet(sHeartVars[s])); }
static inline u8 GetEvents(u8 s)    { return HEART_EVENTS(VarGet(sHeartVars[s])); }

static u8 Clamp(s32 value)
{
    if (value < 0)
        return 0;
    if (value > STAT_MAX)
        return STAT_MAX;
    return value;
}

static void SetBond(u8 s, u8 affinity, u8 trust)
{
    VarSet(sBondVars[s], affinity | (trust << 8));
}

static void SetHeart(u8 s, u8 romance, u8 status, u8 events)
{
    VarSet(sHeartVars[s], (romance & 0x7F) | ((status & 3) << 7) | ((events & 0xF) << 9));
}

static void AddBond(u8 s, s32 affinity, s32 trust)
{
    SetBond(s, Clamp(GetAffinity(s) + affinity), Clamp(GetTrust(s) + trust));
}

static bool8 IsRomanceEligible(u8 s)
{
    u16 id = GetId(s);
    if (ID_LIKES_BOTH(id))
        return TRUE;
    return ID_IS_GIRL(id) != (gSaveBlock2Ptr->playerGender == FEMALE);
}

static void AddRomance(u8 s, s32 amount)
{
    if (!IsRomanceEligible(s))
        return;
    SetHeart(s, Clamp(GetRomance(s) + amount), GetStatus(s), GetEvents(s));
}

static bool8 PersonalityAgrees(u8 s, u8 tone)
{
    u8 axis = tone >> 1;
    return ((GetPersonality(s) >> axis) & 1) == (tone & 1);
}

static s8 GetPlayerStyle(u8 axis)
{
    s8 nibble = (VarGet(VAR_CAMPUS_PLAYER_STYLE) >> (axis * 4)) & 0xF;
    return nibble >= 8 ? nibble - 16 : nibble;
}

static void NudgePlayerStyle(u8 tone)
{
    u8 axis = tone >> 1;
    s8 value = GetPlayerStyle(axis) + ((tone & 1) ? 1 : -1);
    u16 style = VarGet(VAR_CAMPUS_PLAYER_STYLE);

    if (value > 7)
        value = 7;
    if (value < -7)
        value = -7;
    style &= ~(0xF << (axis * 4));
    style |= (value & 0xF) << (axis * 4);
    VarSet(VAR_CAMPUS_PLAYER_STYLE, style);
}

// How many of the player's established tendencies line up with this student's personality.
static u8 CountAgreement(u8 s)
{
    u8 axis, count = 0;
    for (axis = 0; axis < CAMPUS_AXIS_COUNT; axis++)
    {
        s8 style = GetPlayerStyle(axis);
        if (style != 0 && PersonalityAgrees(s, (axis << 1) | (style > 0)))
            count++;
    }
    return count;
}

static u8 GetBadgeCount(void)
{
    u8 i, count = 0;
    for (i = 0; i < NUM_BADGES; i++)
    {
        if (FlagGet(FLAG_BADGE01_GET + i))
            count++;
    }
    return count;
}

static u8 GetTalkCount(u8 s)
{
    return FlagGet(sTalkAFlags[s]) | (FlagGet(sTalkBFlags[s]) << 1);
}

static void SetTalkCount(u8 s, u8 count)
{
    if (count & 1)
        FlagSet(sTalkAFlags[s]);
    else
        FlagClear(sTalkAFlags[s]);
    if (count & 2)
        FlagSet(sTalkBFlags[s]);
    else
        FlagClear(sTalkBFlags[s]);
}

static void BufferStudentName(u8 s)
{
    StringCopy(gStringVar1, sStudentNames[s][ID_IS_GIRL(GetId(s))]);
}

static void AppendParagraph(const u8 *text)
{
    if (gCampusLifeText[0] != EOS)
        StringAppend(gCampusLifeText, COMPOUND_STRING("\p"));
    StringAppend(gCampusLifeText, text);
}

// Narration (status changes, event bonds) is kept apart from the student's lines so the script can show it
// in a box of its own, without their name box. CampusLife_TakeNarration hands it to the script.
static void AppendNarration(const u8 *text)
{
    if (sCampusLifeNarration[0] != EOS)
        StringAppend(sCampusLifeNarration, COMPOUND_STRING("\p"));
    StringAppend(sCampusLifeNarration, text);
}

// Raises status when the thresholds are met and appends the announcement.
static void UpdateStatus(u8 s)
{
    u8 status = GetStatus(s);
    u8 newStatus = status;

    if (status == CAMPUS_STATUS_ACQUAINTANCE && GetAffinity(s) >= FRIEND_AFFINITY)
        newStatus = CAMPUS_STATUS_FRIEND;
    if (newStatus == CAMPUS_STATUS_FRIEND && GetAffinity(s) >= CLOSE_AFFINITY
     && GetTrust(s) >= CLOSE_TRUST && (GetEvents(s) & 1))
        newStatus = CAMPUS_STATUS_CLOSE_FRIEND;

    if (newStatus != status)
    {
        SetHeart(s, GetRomance(s), newStatus, GetEvents(s));
        AppendNarration(sStatusUp[newStatus]);
    }
}

// Special event tier (1-4) that is ready to play, or 0. One every two badges.
static u8 GetReadyEventTier(u8 s)
{
    u8 events = GetEvents(s);
    u8 tier;

    for (tier = 0; tier < 4 && (events & (1 << tier)); tier++)
        ;
    if (tier >= 4 || GetBadgeCount() < (tier + 1) * 2)
        return 0;
    if (GetStatus(s) < (tier == 0 ? CAMPUS_STATUS_FRIEND : CAMPUS_STATUS_CLOSE_FRIEND))
        return 0;
    return tier + 1;
}

// When of day each special event can play. Events only play at the student's track building.
#define EVENT_TIME_ANY      0
#define EVENT_TIME_DAYLIGHT 1 // morning or day
#define EVENT_TIME_DARK     2 // evening or night

static const u8 sEventTimes[CAMPUS_STUDENT_COUNT][4] =
{
    [CAMPUS_STUDENT_RESEARCHER] = {EVENT_TIME_DAYLIGHT, EVENT_TIME_ANY, EVENT_TIME_ANY, EVENT_TIME_ANY}, // 1: WINGULL over the garden
    [CAMPUS_STUDENT_JOURNALIST] = {EVENT_TIME_ANY, EVENT_TIME_ANY, EVENT_TIME_ANY, EVENT_TIME_ANY},
    [CAMPUS_STUDENT_NURSE]      = {EVENT_TIME_DARK, EVENT_TIME_ANY, EVENT_TIME_ANY, EVENT_TIME_ANY},     // 1: alone on the night shift
    [CAMPUS_STUDENT_BATTLER]    = {EVENT_TIME_ANY, EVENT_TIME_ANY, EVENT_TIME_ANY, EVENT_TIME_ANY},
};

static bool8 IsDark(void)
{
    enum TimeOfDay time = GetTimeOfDay();
    return time == TIME_EVENING || time == TIME_NIGHT;
}

static bool8 IsEventTimeNow(u8 s, u8 tier)
{
    switch (sEventTimes[s][tier - 1])
    {
    case EVENT_TIME_DAYLIGHT:
        return !IsDark();
    case EVENT_TIME_DARK:
        return IsDark();
    default:
        return TRUE;
    }
}

// Ready tier that hasn't been held back by today's event (one special event per student per day), or 0.
static u8 GetTodaysEventTier(u8 s)
{
    if (FlagGet(sEventFlags[s]))
        return 0;
    return GetReadyEventTier(s);
}

static bool8 IsCampusTourDone(void)
{
    return (VarGet(VAR_CAMPUS_STATE) & STATE_TOUR_DONE) != 0;
}

// Rolls the four students once per save and seeds the botanical garden.
static void InitCampusLife(void)
{
    u8 s, bothStudent;
    static const u8 sGardenBerries[] = {BERRY_ID_ORAN, BERRY_ID_PECHA, BERRY_ID_CHERI, BERRY_ID_RAWST,
                                        BERRY_ID_CHESTO, BERRY_ID_ASPEAR, BERRY_ID_PERSIM, BERRY_ID_LEPPA};

    if (VarGet(VAR_CAMPUS_STATE) & STATE_SETUP_DONE)
        return;

    bothStudent = Random() % CAMPUS_STUDENT_COUNT;
    for (s = 0; s < CAMPUS_STUDENT_COUNT; s++)
    {
        u16 id = Random() % CAMPUS_PERSONALITY_COUNT;
        id |= (Random() & 1) << 4;
        id |= (s == bothStudent) << 5;
        id |= (Random() & 3) << 6;
        id |= (Random() & 7) << 8;
        id |= (Random() & 7) << 11;
        VarSet(sIdVars[s], id);
        SetBond(s, 0, 0);
        SetHeart(s, 0, CAMPUS_STATUS_ACQUAINTANCE, 0);
        VarSet(sGiftVars[s], ITEM_NONE);
    }
    VarSet(VAR_CAMPUS_PLAYER_STYLE, 0);

    for (s = 0; s < ARRAY_COUNT(sGardenBerries); s++)
        PlantBerryTree(BERRY_TREE_EARNEST_STATE_GARDEN_1 + s, sGardenBerries[s], BERRY_STAGE_BERRIES, FALSE);

    VarSet(VAR_CAMPUS_STATE, VarGet(VAR_CAMPUS_STATE) | STATE_SETUP_DONE);
}

// A roll that stays the same all day for one student, so nobody flickers between buildings while the
// player walks in and out. `salt` gives independent rolls for different parts of the day. Call after
// GetTimeOfDay(), which refreshes gLocalTime.
static u32 DailyRoll(u8 s, u8 salt)
{
    u32 x = ((u32)gLocalTime.days + 1) * 2654435761u;

    x ^= (u32)(s * 4 + salt + 1) * 40503u;
    x ^= x >> 16;
    x *= 0x7FEB352D;
    x ^= x >> 15;
    return x;
}

// Chance out of 256 that a student drops by the student center on a given day / evening.
#define UNION_BREAK_HOURS           3
#define UNION_DAY_CHANCE_OUTGOING   128 // 50%
#define UNION_DAY_CHANCE_RESERVED   64  // 25%
#define UNION_EVENING_CHANCE_SOCIAL 128 // 50%, outgoing or spontaneous
#define UNION_EVENING_CHANCE_HOMEBODY 51 // 20%

// Some days a student takes a few hours' break at the student center; the hours are rolled too.
static bool8 IsOnUnionBreak(u8 s, bool8 outgoing)
{
    u32 roll = DailyRoll(s, 0);
    u8 start;

    if ((roll & 0xFF) >= (outgoing ? UNION_DAY_CHANCE_OUTGOING : UNION_DAY_CHANCE_RESERVED))
        return FALSE;
    start = DAY_HOUR_BEGIN + (roll >> 8) % (DAY_HOUR_END - DAY_HOUR_BEGIN - UNION_BREAK_HOURS + 1);
    return gLocalTime.hours >= start && gLocalTime.hours < start + UNION_BREAK_HOURS;
}

// Where a student is right now: their track building through the morning and day, home in the dorm at
// night. Some days they take a break at the student center, and some evenings they stay out there.
static u8 GetStudentLocation(u8 s)
{
    u8 personality = GetPersonality(s);
    bool8 outgoing = personality & 1;
    bool8 spontaneous = (personality >> 2) & 1;
    u8 tier = GetTodaysEventTier(s);

    // Picks up a shift for an event that needs them at their building after dark (the Nurse's night shift).
    if (tier != 0 && sEventTimes[s][tier - 1] == EVENT_TIME_DARK && IsDark())
        return CAMPUS_LOC_CAREER;

    switch (GetTimeOfDay())
    {
    case TIME_MORNING:
        return CAMPUS_LOC_CAREER;
    case TIME_DAY:
        return IsOnUnionBreak(s, outgoing) ? CAMPUS_LOC_UNION : CAMPUS_LOC_CAREER;
    case TIME_EVENING:
        if ((DailyRoll(s, 1) & 0xFF) < ((outgoing || spontaneous) ? UNION_EVENING_CHANCE_SOCIAL : UNION_EVENING_CHANCE_HOMEBODY))
            return CAMPUS_LOC_UNION;
        return CAMPUS_LOC_DORM;
    default:
        return CAMPUS_LOC_DORM;
    }
}

// ---------------------------------------------------------------------------
// Specials
// ---------------------------------------------------------------------------

u16 CampusLife_GetStudentGfx(u8 student)
{
    InitCampusLife();
    return sStudentGfx[student][ID_IS_GIRL(GetId(student))];
}

// VAR_0x8004 = CAMPUS_LOC_*, VAR_0x8005 = student for CAMPUS_LOC_CAREER.
// Sets VAR_OBJ_GFX_ID_0..3 and hides students who are elsewhere (FLAG_TEMP_1C..1F).
void CampusLife_SetupMapStudents(void)
{
    u8 s;
    u8 loc = gSpecialVar_0x8004;

    InitCampusLife();
    sStudentMapLoc = loc;
    for (s = 0; s < CAMPUS_STUDENT_COUNT; s++)
    {
        bool8 present = IsCampusTourDone() && loc != CAMPUS_LOC_NONE && GetStudentLocation(s) == loc;

        if (loc == CAMPUS_LOC_CAREER && s != gSpecialVar_0x8005)
            present = FALSE;
        VarSet(VAR_OBJ_GFX_ID_0 + s, sStudentGfx[s][ID_IS_GIRL(GetId(s))]);
        if (present)
            FlagClear(FLAG_TEMP_1C + s);
        else
            FlagSet(FLAG_TEMP_1C + s);
    }
}

void CampusLife_IsTourDone(void)
{
    gSpecialVar_Result = IsCampusTourDone();
}

void CampusLife_FinishTour(void)
{
    VarSet(VAR_CAMPUS_STATE, VarGet(VAR_CAMPUS_STATE) | STATE_TOUR_DONE);
}

void CampusLife_BufferName(void)
{
    BufferStudentName(gSpecialVar_0x8004);
}

// PAIGE greets the player the first time they walk onto campus.
void CampusLife_IsPaigeMet(void)
{
    gSpecialVar_Result = (VarGet(VAR_CAMPUS_STATE) & (STATE_MET_PAIGE | STATE_TOUR_DONE)) != 0;
}

void CampusLife_SetPaigeMet(void)
{
    VarSet(VAR_CAMPUS_STATE, VarGet(VAR_CAMPUS_STATE) | STATE_MET_PAIGE);
}

// Shows the student's name (VAR_0x8004) in a namebox on the next messages, until closemessage.
void CampusLife_SetSpeaker(void)
{
    u8 s = gSpecialVar_0x8004;

    InitCampusLife();
    gSpeakerName = sStudentNames[s][ID_IS_GIRL(GetId(s))];
}

// Tour meetings in front of each track building: a welcome that explains their track, a line in
// which they name their personality type ({STR_VAR_2} = "a SCHOLAR" / "an IDEALIST"), and a send-off.
// The RESEARCHER bursts out of the SCIENCE CENTER into the player; the others are standing outside.
static const u8 *const sTourWelcomes[CAMPUS_STUDENT_COUNT] =
{
    [CAMPUS_STUDENT_RESEARCHER] = COMPOUND_STRING("Oof! Sorry! Welcome to campus,\nnewcomer. I'm {STR_VAR_1}, and I study\lhow POKéMON evolve in that lab."),
    [CAMPUS_STUDENT_JOURNALIST] = COMPOUND_STRING("Hey, welcome to campus, newcomer!\nI'm {STR_VAR_1}, and I cover campus\lnews for the student paper."),
    [CAMPUS_STUDENT_NURSE]      = COMPOUND_STRING("Welcome to campus, newcomer! I'm\n{STR_VAR_1}, and I'm training to heal\lPOKéMON at the HEALTH CENTER."),
    [CAMPUS_STUDENT_BATTLER]    = COMPOUND_STRING("Welcome to campus, newcomer. I'm\n{STR_VAR_1}, a BATTLER. I train in\lthere for a spot on varsity."),
};

static const u8 *const sTourPersonalityLines[CAMPUS_STUDENT_COUNT] =
{
    [CAMPUS_STUDENT_RESEARCHER] = COMPOUND_STRING("I tackle every experiment like\n{STR_VAR_2}."),
    [CAMPUS_STUDENT_JOURNALIST] = COMPOUND_STRING("I chase every story the way\n{STR_VAR_2} would."),
    [CAMPUS_STUDENT_NURSE]      = COMPOUND_STRING("I care for every patient like\n{STR_VAR_2}."),
    [CAMPUS_STUDENT_BATTLER]    = COMPOUND_STRING("I like to look at situations in\nbattle as {STR_VAR_2}."),
};

static const u8 *const sTourSendOffs[CAMPUS_STUDENT_COUNT] =
{
    [CAMPUS_STUDENT_RESEARCHER] = COMPOUND_STRING("Anyway, these samples won't wait.\nEnjoy the rest of the tour!"),
    [CAMPUS_STUDENT_JOURNALIST] = COMPOUND_STRING("I'll let you two get back to it.\nLook for me in tomorrow's paper!"),
    [CAMPUS_STUDENT_NURSE]      = COMPOUND_STRING("I won't keep you from the tour.\nBring your team by anytime!"),
    [CAMPUS_STUDENT_BATTLER]    = COMPOUND_STRING("Don't let me hold up the tour.\nCome spar with me sometime!"),
};

// "a TRADITIONALIST", "an IDEALIST", ... into gStringVar2.
static void BufferPersonalityWithArticle(u8 s)
{
    const u8 *name = sPersonalities[GetPersonality(s)].name;

    switch (name[0])
    {
    case CHAR_A:
    case CHAR_E:
    case CHAR_I:
    case CHAR_O:
    case CHAR_U:
        StringCopy(gStringVar2, COMPOUND_STRING("an "));
        break;
    default:
        StringCopy(gStringVar2, COMPOUND_STRING("a "));
        break;
    }
    StringAppend(gStringVar2, name);
}

// The student's side of their tour meeting (VAR_0x8004). Leaves their name in STR_VAR_1 for PAIGE.
void CampusLife_IntroLine(void)
{
    u8 s = gSpecialVar_0x8004;

    InitCampusLife();
    BufferStudentName(s);
    BufferPersonalityWithArticle(s);
    gCampusLifeText[0] = EOS;
    AppendParagraph(sTourWelcomes[s]);
    AppendParagraph(sTourPersonalityLines[s]);
    AppendParagraph(sTourSendOffs[s]);
}

// What they're up to where the player finds them, said on the first chat of the day.
#define CAMPUS_LOC_CLASS 0xFF // Internal: seated in the lecture hall after a class

static const u8 *const sLocationLines[CAMPUS_STUDENT_COUNT][4] =
{
    [CAMPUS_STUDENT_RESEARCHER] =
    {
        COMPOUND_STRING("I've been staring at the same\nsample since breakfast. Save me."),
        COMPOUND_STRING("I'm on a break. My cultures need a\nfew hours to settle anyway."),
        COMPOUND_STRING("Ignore the stacks of papers.\nThose are notes. Mostly."),
        COMPOUND_STRING("ROWE talks fast. I got maybe half\nof that down."),
    },
    [CAMPUS_STUDENT_JOURNALIST] =
    {
        COMPOUND_STRING("Deadline's tonight. I can spare a\nminute, though. Maybe two."),
        COMPOUND_STRING("Best gossip on campus happens right\nhere. Strictly for research."),
        COMPOUND_STRING("Pardon the newspapers everywhere.\nI'm archiving. Sort of."),
        COMPOUND_STRING("I took notes on the lecture AND on\nthe people asleep in it."),
    },
    [CAMPUS_STUDENT_NURSE] =
    {
        COMPOUND_STRING("It's quiet on the ward right now.\nKnock on wood."),
        COMPOUND_STRING("My shift's on break. The café's\ncocoa is my one weakness."),
        COMPOUND_STRING("Sorry, I'm still in my scrubs.\nLong day."),
        COMPOUND_STRING("I could listen to ROWE all day.\nI might need to, for the exam."),
    },
    [CAMPUS_STUDENT_BATTLER] =
    {
        COMPOUND_STRING("Just finished drills. My arms\nfeel like jelly."),
        COMPOUND_STRING("Rest day. COACH BRIGGS's orders.\nI hate rest days."),
        COMPOUND_STRING("I was just icing my shoulder.\nCome in, it's fine."),
        COMPOUND_STRING("Sitting still that long is harder\nthan any practice."),
    },
};

static const u8 *GetLocationLine(u8 s)
{
    switch (sStudentMapLoc)
    {
    case CAMPUS_LOC_CAREER:
        return sLocationLines[s][0];
    case CAMPUS_LOC_UNION:
        return sLocationLines[s][1];
    case CAMPUS_LOC_DORM:
        return sLocationLines[s][2];
    case CAMPUS_LOC_CLASS:
        return sLocationLines[s][3];
    default:
        return NULL;
    }
}

// Said when a special event is ready but the player found them somewhere else (or at the wrong hour).
static const u8 *const sEventHints[CAMPUS_STUDENT_COUNT] =
{
    [CAMPUS_STUDENT_RESEARCHER] = COMPOUND_STRING("Come by the SCIENCE CENTER when\nyou get a chance. I want to show\lyou something."),
    [CAMPUS_STUDENT_JOURNALIST] = COMPOUND_STRING("Swing by the MEDIA CENTER later?\nI need your take on something."),
    [CAMPUS_STUDENT_NURSE]      = COMPOUND_STRING("Come find me at the HEALTH CENTER\nlater. I could use a hand."),
    [CAMPUS_STUDENT_BATTLER]    = COMPOUND_STRING("Meet me at the GYMNASIUM later.\nThere's something on my mind."),
};

// Hints for events that only play at certain hours (see sEventTimes).
static const u8 sText_ResearcherDaylightHint[] = _("Come by the SCIENCE CENTER in the\ndaytime. There's something outside\lI want you to see.");
static const u8 sText_NurseNightHint[] = _("Come find me at the HEALTH CENTER\ntonight. I'm the only one on shift,\land I could use a hand.");

static const u8 *GetEventHint(u8 s, u8 tier)
{
    switch (sEventTimes[s][tier - 1])
    {
    case EVENT_TIME_DAYLIGHT:
        return sText_ResearcherDaylightHint;
    case EVENT_TIME_DARK:
        return sText_NurseNightHint;
    default:
        return sEventHints[s];
    }
}

// VAR_RESULT = special event tier to play now (0 = none). Composes the greeting otherwise.
// Events play only at the student's track building, at the right time of day, once per day.
void CampusLife_Greet(void)
{
    u8 s = gSpecialVar_0x8004;
    u8 tier = GetTodaysEventTier(s);
    const u8 *where;

    BufferStudentName(s);
    gCampusLifeText[0] = EOS;
    sCampusLifeNarration[0] = EOS;
    gSpecialVar_Result = 0;
    if (tier != 0 && sStudentMapLoc == CAMPUS_LOC_CAREER && IsEventTimeNow(s, tier))
    {
        gSpecialVar_Result = tier;
        return;
    }
    AppendParagraph(sStatusGreetings[GetStatus(s)]);
    if (GetTalkCount(s) == 0)
    {
        where = GetLocationLine(s);
        if (where != NULL)
            AppendParagraph(where);
        AppendParagraph(sPersonalities[GetPersonality(s)].greeting);
    }
    if (tier != 0)
        AppendParagraph(GetEventHint(s, tier));
}

// Moves any pending narration (status changes, event bonds) into gStringVar4 for `msgbox gStringVar4` and
// drops the name box so it reads as narration. VAR_RESULT = TRUE if there was any.
void CampusLife_TakeNarration(void)
{
    gSpecialVar_Result = (sCampusLifeNarration[0] != EOS);
    if (!gSpecialVar_Result)
        return;
    StringCopy(gStringVar4, sCampusLifeNarration);
    sCampusLifeNarration[0] = EOS;
    gSpeakerName = NULL;
}

// VAR_RESULT: 0 = none, 1 = "Hang out" (close friends), 2 = "Date" (romance unlocked)
void CampusLife_GetHangoutType(void)
{
    u8 s = gSpecialVar_0x8004;

    if (IsRomanceEligible(s) && GetStatus(s) >= CAMPUS_STATUS_FRIEND && GetRomance(s) >= DATE_MIN_ROMANCE)
        gSpecialVar_Result = 2;
    else if (GetStatus(s) >= CAMPUS_STATUS_CLOSE_FRIEND)
        gSpecialVar_Result = 1;
    else
        gSpecialVar_Result = 0;
}

static void AppendRecognition(u8 s)
{
    u8 axis;
    for (axis = 0; axis < CAMPUS_AXIS_COUNT; axis++)
    {
        s8 style = GetPlayerStyle(axis);
        if (style >= 4 || style <= -4)
        {
            u8 tone = (axis << 1) | (style > 0);
            AppendParagraph(sRecognize[axis][style > 0]);
            AppendParagraph(PersonalityAgrees(s, tone) ? sText_RecognizeAgree : sText_RecognizeRespect);
            return;
        }
    }
}

// VAR_RESULT = CAMPUS_TALK_*. Talking too often in one day wears on them.
void CampusLife_Talk(void)
{
    u8 s = gSpecialVar_0x8004;
    u16 id = GetId(s);
    u8 talks = GetTalkCount(s);
    u8 status = GetStatus(s);
    u8 topic;

    BufferStudentName(s);
    gCampusLifeText[0] = EOS;
    if (talks >= 3)
    {
        AddBond(s, -1, 0);
        AppendParagraph(sText_Tired);
        gSpecialVar_Result = CAMPUS_TALK_TIRED;
        return;
    }
    SetTalkCount(s, talks + 1);
    if (talks == 2)
    {
        // Third talk of the day: still fine, but no bonus.
        AppendParagraph(COMPOUND_STRING("You again? Ha. Okay, one more\nminute."));
    }

    topic = Random() % (status >= CAMPUS_STATUS_FRIEND ? 7 : 5);
    gSpecialVar_Result = CAMPUS_TALK_NORMAL;
    switch (topic)
    {
    case 0:
    case 1:
        AppendParagraph(sWordQuestions[Random() % ARRAY_COUNT(sWordQuestions)]);
        gSpecialVar_Result = CAMPUS_TALK_WORD_PROMPT;
        return;
    case 2:
        AppendParagraph(sCareerWhy[s]);
        StringCopy(gStringVar2, sAmbitions[s][ID_AMBITION(id)]);
        AppendParagraph(sText_AmbitionIntro);
        break;
    case 3:
        AppendParagraph(sText_GiftHintIntro);
        AppendParagraph(sPersonalities[GetPersonality(s)].giftHint);
        break;
    case 4:
    {
        u8 axis = Random() % CAMPUS_AXIS_COUNT;
        AppendParagraph(sPeoplePrefs[axis][(GetPersonality(s) >> axis) & 1]);
        AppendRecognition(s);
        break;
    }
    case 5:
        StringCopy(gStringVar2, sInterests[ID_INTEREST(id)]);
        AppendParagraph(sText_InterestIntro);
        AppendParagraph(sText_QuirkIntro);
        AppendParagraph(sQuirks[ID_QUIRK(id)]);
        break;
    default:
        StringCopy(gStringVar2, sAmbitions[s][ID_AMBITION(id)]);
        AppendParagraph(sText_AmbitionIntro);
        if (status >= CAMPUS_STATUS_CLOSE_FRIEND)
            AppendParagraph(sStruggles[s]);
        else
            AppendRecognition(s);
        break;
    }

    AddBond(s, talks < 2 ? 1 + (CountAgreement(s) >= 2) : 0, status >= CAMPUS_STATUS_FRIEND);
    if (status >= CAMPUS_STATUS_CLOSE_FRIEND)
        AddRomance(s, 1);
    UpdateStatus(s);
}

// Opens the one-word "Interview" Easy Chat screen. Use after `fadescreen FADE_TO_BLACK`, then `waitstate`.
void CampusLife_OpenWordPicker(void)
{
    sCampusWord = EC_EMPTY_WORD;
    DoEasyChatScreen(EASY_CHAT_TYPE_GABBY_AND_TY, &sCampusWord, CB2_ReturnToFieldContinueScript, EASY_CHAT_PERSON_DISPLAY_NONE);
}

static u8 GetWordTone(u16 word)
{
    u32 i;
    for (i = 0; i < ARRAY_COUNT(sWordTones); i++)
    {
        if (sWordTones[i].word == word)
            return sWordTones[i].tone;
    }
    return CAMPUS_TONE_NONE;
}

void CampusLife_ReactToWord(void)
{
    u8 s = gSpecialVar_0x8004;
    u8 tone;

    BufferStudentName(s);
    gCampusLifeText[0] = EOS;
    if (sCampusWord == EC_EMPTY_WORD)
    {
        AppendParagraph(sText_WordSkipped);
        return;
    }

    CopyEasyChatWord(gStringVar2, sCampusWord);
    tone = GetWordTone(sCampusWord);
    if (tone == TONE_HONEST)
    {
        AppendParagraph(sText_WordHonest);
        AddBond(s, 0, 2);
    }
    else if (tone == CAMPUS_TONE_NONE)
    {
        AppendParagraph(sText_WordNeutral);
        AddBond(s, 1, 0);
    }
    else
    {
        NudgePlayerStyle(tone);
        if (PersonalityAgrees(s, tone))
        {
            AppendParagraph(sToneAgree[tone]);
            AddBond(s, 3, 1);
            if (GetStatus(s) >= CAMPUS_STATUS_FRIEND)
                AddRomance(s, 2);
        }
        else
        {
            // Liking someone's answer and respecting their honesty are different things.
            AppendParagraph(sToneDisagree[tone]);
            AddBond(s, 0, 1);
        }
    }
    UpdateStatus(s);
}

// VAR_0x8005 = tone of the word picked in the last word picker (CAMPUS_TONE_NONE if none), word in STR_VAR_2.
void CampusLife_GetWordTone(void)
{
    u8 tone = (sCampusWord == EC_EMPTY_WORD) ? CAMPUS_TONE_NONE : GetWordTone(sCampusWord);

    if (sCampusWord != EC_EMPTY_WORD)
        CopyEasyChatWord(gStringVar2, sCampusWord);
    gSpecialVar_0x8005 = (tone == TONE_HONEST) ? CAMPUS_TONE_NONE : tone;
}

// VAR_RESULT = TRUE if a gift can be given today. Composes the prompt or the refusal.
void CampusLife_CheckGiftToday(void)
{
    u8 s = gSpecialVar_0x8004;

    BufferStudentName(s);
    gCampusLifeText[0] = EOS;
    gSpecialVar_Result = !FlagGet(sGiftFlags[s]);
    AppendParagraph(gSpecialVar_Result ? sText_GiftWhat : sText_GiftAlreadyToday);
}

// Opens the bag. The chosen item comes back in VAR_0x8005 (ITEM_NONE if cancelled).
void CampusLife_OpenGiftBag(void)
{
    ApprenticeOpenBagMenu();
}

static bool8 ItemInList(const u16 *list, u16 item)
{
    for (; *list != ITEM_NONE; list++)
    {
        if (*list == item)
            return TRUE;
    }
    return FALSE;
}

// 0 = disliked, 1 = neutral, 2 = liked, 3 = loved
static u8 GetGiftLevel(u8 s, u16 item)
{
    u8 personality = GetPersonality(s);
    if (ItemInList(sPersonalities[personality].loves, item))
        return 3;
    if (ItemInList(sCareerLikes[s], item))
        return 2;
    if (ItemInList(sPersonalities[personality ^ 0xF].loves, item))
        return 0;
    return 1;
}

// VAR_0x8005 = item. Takes it, reacts, and returns VAR_RESULT = item given back (ITEM_NONE if the bag is full).
void CampusLife_ReceiveGift(void)
{
    static const s8 sAffinityByLevel[] = {-1, 0, 2, 3};
    u8 s = gSpecialVar_0x8004;
    u16 item = gSpecialVar_0x8005;
    u8 level;
    bool8 repeat;
    u16 giveBack;

    BufferStudentName(s);
    gCampusLifeText[0] = EOS;
    gSpecialVar_Result = ITEM_NONE;
    if (item == ITEM_NONE || !RemoveBagItem(item, 1))
        return;

    FlagSet(sGiftFlags[s]);
    level = GetGiftLevel(s, item);
    repeat = (VarGet(sGiftVars[s]) == item);
    VarSet(sGiftVars[s], item);
    if (repeat && level > 1)
        level--;

    CopyItemName(item, gStringVar2);
    AppendParagraph(sGiftReactions[level][GetPersonality(s) & 1]);
    if (repeat)
        StringAppend(gCampusLifeText, sText_GiftRepeat);

    AddBond(s, sAffinityByLevel[level], level == 3);
    if (GetStatus(s) >= CAMPUS_STATUS_FRIEND && level >= 2)
        AddRomance(s, level - 1);
    UpdateStatus(s);

    // A gift they didn't like gets something ordinary from their track back, a bit awkwardly.
    giveBack = (level == 0) ? sDislikedReturnGifts[s] : sReturnGifts[s][GetStatus(s)];
    if (CheckBagHasSpace(giveBack, 1))
    {
        StringAppend(gCampusLifeText, (level == 0) ? sDislikedReturnLines[s] : sText_GiftReturn);
        gSpecialVar_Result = giveBack;
    }
}

// VAR_RESULT = TRUE if they can hang out today.
void CampusLife_HangoutIntro(void)
{
    u8 s = gSpecialVar_0x8004;

    BufferStudentName(s);
    gCampusLifeText[0] = EOS;
    CampusLife_GetHangoutType();
    if (gSpecialVar_Result == 0 || FlagGet(sDateFlags[s]))
    {
        AppendParagraph(sText_HangoutAlready);
        gSpecialVar_Result = FALSE;
        return;
    }
    AppendParagraph(gSpecialVar_Result == 2 ? sText_DateAsk : sText_HangAsk);
    gSpecialVar_Result = TRUE;
}

// Narration for their preferred activity.
void CampusLife_HangoutScene(void)
{
    u8 s = gSpecialVar_0x8004;

    BufferStudentName(s);
    gCampusLifeText[0] = EOS;
    FlagSet(sDateFlags[s]);
    if (IsDark())
        AppendParagraph(sHangoutsNight[GetPersonality(s)]);
    else
        AppendParagraph(sPersonalities[GetPersonality(s)].hangout);
}

// VAR_0x8005 = tone of the player's choice during the hangout.
void CampusLife_HangoutChoice(void)
{
    u8 s = gSpecialVar_0x8004;
    u8 tone = gSpecialVar_0x8005;
    bool8 romantic, agree;

    BufferStudentName(s);
    gCampusLifeText[0] = EOS;
    CampusLife_GetHangoutType();
    romantic = (gSpecialVar_Result == 2);
    agree = PersonalityAgrees(s, tone);
    NudgePlayerStyle(tone);
    AppendParagraph(sHangoutReactions[romantic][agree]);

    AddBond(s, agree ? 3 : 1, agree ? 4 : 2);
    if (romantic)
    {
        AddRomance(s, agree ? 7 : 3);
        if (GetStatus(s) == CAMPUS_STATUS_CLOSE_FRIEND && GetRomance(s) >= CONFESS_ROMANCE && GetTrust(s) >= CONFESS_TRUST)
        {
            StringAppend(gCampusLifeText, sText_Confession);
            SetHeart(s, GetRomance(s), CAMPUS_STATUS_ROMANTIC, GetEvents(s));
            AppendNarration(sStatusUp[CAMPUS_STATUS_ROMANTIC]);
            return;
        }
    }
    UpdateStatus(s);
}

void CampusLife_Feelings(void)
{
    u8 s = gSpecialVar_0x8004;
    u8 status = GetStatus(s);

    BufferStudentName(s);
    gCampusLifeText[0] = EOS;
    AppendParagraph(sFeelingsStatus[status]);
    if (status >= CAMPUS_STATUS_FRIEND)
    {
        StringCopy(gStringVar2, sPersonalities[GetPersonality(s)].name);
        StringAppend(gCampusLifeText, sText_FeelingsPersonality);
    }
    if (GetTrust(s) < CLOSE_TRUST && status >= CAMPUS_STATUS_FRIEND)
        StringAppend(gCampusLifeText, sText_FeelingsLowTrust);
    else if (status == CAMPUS_STATUS_FRIEND && !(GetEvents(s) & 1))
        StringAppend(gCampusLifeText, sText_FeelingsNeedEvent);
    if (status < CAMPUS_STATUS_ROMANTIC && IsRomanceEligible(s) && GetRomance(s) >= DATE_MIN_ROMANCE)
        StringAppend(gCampusLifeText, sText_FeelingsCrush);
    AppendRecognition(s);
}

// VAR_0x8005 = tone of the player's answer in a special event. Marks the ready tier as seen.
void CampusLife_CompleteEvent(void)
{
    u8 s = gSpecialVar_0x8004;
    u8 tone = gSpecialVar_0x8005;
    u8 tier = GetReadyEventTier(s);
    bool8 agree = (tone != CAMPUS_TONE_NONE) && PersonalityAgrees(s, tone);

    BufferStudentName(s);
    gCampusLifeText[0] = EOS;
    sLastEventTier = tier;
    if (tier == 0)
        return;
    FlagSet(sEventFlags[s]);
    if (tone != CAMPUS_TONE_NONE)
        NudgePlayerStyle(tone);
    // Their reaction to your answer comes first; the script shows their closing line after it.
    AppendParagraph(agree ? sText_EventAgree : sText_EventDisagree);
    AppendNarration(sText_EventBond);
    SetHeart(s, GetRomance(s), GetStatus(s), GetEvents(s) | (1 << (tier - 1)));
    AddBond(s, agree ? 15 : 10, agree ? 15 : 10);
    if (GetStatus(s) >= CAMPUS_STATUS_FRIEND)
        AddRomance(s, 8);
    UpdateStatus(s);
}

// Extra words at the end of a final (tier 4) event when you're together. Composed after the closing line.
static const u8 *const sFinalEventRomance[CAMPUS_STUDENT_COUNT] =
{
    [CAMPUS_STUDENT_RESEARCHER] = COMPOUND_STRING("…And after we graduate? Wherever\nthe fieldwork takes me, I want you\lthere too."),
    [CAMPUS_STUDENT_JOURNALIST] = COMPOUND_STRING("Off the record? You're the best\nstory I ever stumbled into.\pI'm not letting it end at\ngraduation."),
    [CAMPUS_STUDENT_NURSE]      = COMPOUND_STRING("And {PLAYER}? Placement or not,\nyou're stuck with me. Okay?"),
    [CAMPUS_STUDENT_BATTLER]    = COMPOUND_STRING("Win or lose, I want you to be the\nfirst person I see after. Every\ltime. Got it?"),
};

// After CampusLife_CompleteEvent. VAR_RESULT = TRUE if the student has more to say (the romance line).
void CampusLife_EventAfterword(void)
{
    u8 s = gSpecialVar_0x8004;

    gCampusLifeText[0] = EOS;
    gSpecialVar_Result = (sLastEventTier == 4 && GetStatus(s) == CAMPUS_STATUS_ROMANTIC);
    if (gSpecialVar_Result)
        AppendParagraph(sFinalEventRomance[s]);
    sLastEventTier = 0;
}

// VAR_0x8004 = class just finished. VAR_RESULT = TRUE if a student comes over; stores them in VAR_0x8007.
void CampusLife_ClassDiscussion(void)
{
    u16 state = VarGet(VAR_CAMPUS_STATE);
    u8 s = (state >> STATE_DISCUSS_SHIFT) & 3;
    u8 personality;

    gSpecialVar_Result = FALSE;
    sCampusLifeNarration[0] = EOS;
    if (!IsCampusTourDone())
        return;
    InitCampusLife();
    VarSet(VAR_CAMPUS_STATE, (state & ~(3 << STATE_DISCUSS_SHIFT)) | (((s + 1) & 3) << STATE_DISCUSS_SHIFT));
    gSpecialVar_0x8007 = s;
    personality = GetPersonality(s);
    BufferStudentName(s);
    StringCopy(gStringVar2, sClassNames[gSpecialVar_0x8004 % EARNEST_CLASS_COUNT]);
    gCampusLifeText[0] = EOS;
    AppendParagraph(sClassComments[(personality >> 3) & 1][personality & 1]);
    gSpecialVar_Result = TRUE;
}

// VAR_RESULT = the student who will talk to the player after the next class (CAMPUS_STUDENT_COUNT if none yet).
void CampusLife_PeekClassDiscussion(void)
{
    if (!IsCampusTourDone())
        gSpecialVar_Result = CAMPUS_STUDENT_COUNT;
    else
        gSpecialVar_Result = (VarGet(VAR_CAMPUS_STATE) >> STATE_DISCUSS_SHIFT) & 3;
}

// Lecture hall back row (y = 10). The student who talks to the player after class takes the far-left
// seat; the other three fill the remaining seats, clear of the player's path down column 2.
#define CLASS_ROW_Y         10
#define CLASS_TALKER_SEAT_X 1
static const u8 sClassSeatsX[CAMPUS_STUDENT_COUNT - 1] = {3, 8, 10};

// All four students attend every lecture once the tour is done.
// VAR_0x8005 = local id of student 0's lecture hall object (students 1-3 follow in order).
// Moves each object to its seat and clears its hide flag; the script then calls addobject.
void CampusLife_SeatClassmates(void)
{
    u8 s, talker;
    u16 baseLocalId = gSpecialVar_0x8005;

    if (!IsCampusTourDone())
        return;
    talker = (VarGet(VAR_CAMPUS_STATE) >> STATE_DISCUSS_SHIFT) & 3;
    for (s = 0; s < CAMPUS_STUDENT_COUNT; s++)
    {
        u8 x = (s == talker) ? CLASS_TALKER_SEAT_X : sClassSeatsX[s - (s > talker)];
        SetObjEventTemplateCoords(baseLocalId + s, x, CLASS_ROW_Y);
        FlagClear(FLAG_TEMP_1C + s);
    }
    sStudentMapLoc = CAMPUS_LOC_CLASS;
}

// VAR_0x8005 = local id of student 0's lecture hall object, VAR_0x8008 = column to look toward.
// Each seated student turns east or west to face that column.
void CampusLife_ClassmatesLookToward(void)
{
    u8 s, objectEventId;
    u16 baseLocalId = gSpecialVar_0x8005;
    s16 targetX = gSpecialVar_0x8008;

    for (s = 0; s < CAMPUS_STUDENT_COUNT; s++)
    {
        s16 x;
        if (TryGetObjectEventIdByLocalIdAndMap(baseLocalId + s, gSaveBlock1Ptr->location.mapNum,
                                               gSaveBlock1Ptr->location.mapGroup, &objectEventId))
            continue;
        x = gObjectEvents[objectEventId].currentCoords.x - MAP_OFFSET;
        if (x < targetX)
            ObjectEventTurn(&gObjectEvents[objectEventId], DIR_EAST);
        else if (x > targetX)
            ObjectEventTurn(&gObjectEvents[objectEventId], DIR_WEST);
    }
}

// VAR_0x8005 = tone of the player's reply. The student is in VAR_0x8007.
void CampusLife_ClassResponse(void)
{
    u8 s = gSpecialVar_0x8007;
    u8 tone = gSpecialVar_0x8005;
    bool8 agree = PersonalityAgrees(s, tone);

    BufferStudentName(s);
    gCampusLifeText[0] = EOS;
    NudgePlayerStyle(tone);
    AppendParagraph(agree ? sToneAgree[tone] : sToneDisagree[tone]);
    AddBond(s, agree ? 2 : 0, 1);
    UpdateStatus(s);
}

void EarnestClasses_GetBadgeCount(void)
{
    gSpecialVar_Result = GetBadgeCount();
}

// VAR_0x8004 = class (0-7) or exam (EARNEST_EXAM_*)
void EarnestClasses_IsPassed(void)
{
    gSpecialVar_Result = (VarGet(VAR_EARNEST_CLASSES) >> gSpecialVar_0x8004) & 1;
}

void EarnestClasses_MarkPassed(void)
{
    VarSet(VAR_EARNEST_CLASSES, VarGet(VAR_EARNEST_CLASSES) | (1 << gSpecialVar_0x8004));
}

// VAR_0x8004 = EARNEST_EXAM_*. VAR_RESULT = TRUE once its classes are all passed (midterm: 1-4, final: 1-8).
void EarnestClasses_IsExamReady(void)
{
    u16 needed = (gSpecialVar_0x8004 == EARNEST_EXAM_MIDTERM) ? 0x0F : 0xFF;
    gSpecialVar_Result = (VarGet(VAR_EARNEST_CLASSES) & needed) == needed;
}
