EarnestStateCampus_Gymnasium_ARHU_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, EarnestStateCampus_Gymnasium_ARHU_OnTransition_CampusLife
	map_script MAP_SCRIPT_ON_FRAME_TABLE, EarnestStateCampus_Gymnasium_ARHU_OnFrame
	.byte 0

@ Campus Life students who hang out here (see data/scripts/campus_life.inc)
EarnestStateCampus_Gymnasium_ARHU_OnTransition_CampusLife:
	setvar VAR_0x8004, CAMPUS_LOC_CAREER
	setvar VAR_0x8005, CAMPUS_STUDENT_BATTLER
	special CampusLife_SetupMapStudents
	setflag FLAG_TEMP_11
	call_if_eq VAR_EARNEST_STATE_SCENE, EARNEST_SCENE_GYM_GAUNTLET, EarnestStateCampus_Gymnasium_ARHU_EventScript_TeamHoldPositions
	end

@ The varsity team wanders the court, but holds its bench spots when the gauntlet starts.
@ The crowd (announcer, stands, sidelines: FLAG_TEMP_11) only spawns for the gauntlet, which re-enters the
@ room through a fade; the campus student steps out to keep the room under the 16-object limit.
EarnestStateCampus_Gymnasium_ARHU_EventScript_TeamHoldPositions::
	clearflag FLAG_TEMP_11
	setflag FLAG_TEMP_1F
	setobjectmovementtype LOCALID_ESU_GYM_TASHA, MOVEMENT_TYPE_FACE_DOWN
	setobjectmovementtype LOCALID_ESU_GYM_DARIUS, MOVEMENT_TYPE_FACE_DOWN
	setobjectmovementtype LOCALID_ESU_GYM_MALIK, MOVEMENT_TYPE_FACE_DOWN
	setobjectmovementtype LOCALID_ESU_GYM_SIMONE, MOVEMENT_TYPE_FACE_DOWN
	return

EarnestStateCampus_Gymnasium_ARHU_EventScript_CampusStudent3::
	setvar VAR_0x8004, CAMPUS_STUDENT_BATTLER
	goto CampusLife_EventScript_Student
	end

EarnestStateCampus_Gymnasium_ARHU_OnFrame:
	map_script_2 VAR_EARNEST_STATE_SCENE, EARNEST_SCENE_GYM_GAUNTLET, EarnestStateCampus_Gymnasium_ARHU_EventScript_RunGauntlet
	.2byte 0

@ Coach Briggs starts the gauntlet by re-entering the room with the player on the left podium (5,6).
@ The announcer, stands (FAN_1..6) and sidelines (SIDELINE_1..2) cheer after every win.
EarnestStateCampus_Gymnasium_ARHU_EventScript_Coach::
	lock
	faceplayer
	goto_if_set FLAG_EARNEST_GAUNTLET_CLEARED, EarnestStateCampus_Gymnasium_ARHU_EventScript_CoachRematch
	msgbox EarnestStateCampus_Gymnasium_ARHU_Text_CoachIntro, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, EarnestStateCampus_Gymnasium_ARHU_EventScript_CoachDeclined
	goto EarnestStateCampus_Gymnasium_ARHU_EventScript_StartGauntlet
	end

EarnestStateCampus_Gymnasium_ARHU_EventScript_CoachRematch::
	msgbox EarnestStateCampus_Gymnasium_ARHU_Text_CoachRematch, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, EarnestStateCampus_Gymnasium_ARHU_EventScript_CoachDeclined
	goto EarnestStateCampus_Gymnasium_ARHU_EventScript_StartGauntlet
	end

EarnestStateCampus_Gymnasium_ARHU_EventScript_StartGauntlet::
	msgbox EarnestStateCampus_Gymnasium_ARHU_Text_CoachTakeYourMark, MSGBOX_DEFAULT
	closemessage
	setvar VAR_EARNEST_STATE_SCENE, EARNEST_SCENE_GYM_GAUNTLET
	warpsilent MAP_EARNEST_STATE_CAMPUS_GYMNASIUM_ARHU, 5, 6
	waitstate
	release
	end

EarnestStateCampus_Gymnasium_ARHU_EventScript_CoachDeclined::
	msgbox EarnestStateCampus_Gymnasium_ARHU_Text_CoachDeclined, MSGBOX_DEFAULT
	release
	end

EarnestStateCampus_Gymnasium_ARHU_EventScript_RunGauntlet::
	lockall
	setvar VAR_EARNEST_STATE_SCENE, EARNEST_SCENE_NONE
	turnobject LOCALID_PLAYER, DIR_EAST
	call EarnestStateCampus_Gymnasium_ARHU_EventScript_CrowdCheer
	msgbox EarnestStateCampus_Gymnasium_ARHU_Text_AnnouncerWelcome, MSGBOX_DEFAULT
	closemessage
	call EarnestStateCampus_Gymnasium_ARHU_EventScript_CrowdCheer
	msgbox EarnestStateCampus_Gymnasium_ARHU_Text_GauntletRules, MSGBOX_DEFAULT
	closemessage
	@ Round 1: TASHA
	applymovement LOCALID_ESU_GYM_TASHA, EarnestStateCampus_Gymnasium_ARHU_Movement_TashaIn
	waitmovement 0
	msgbox EarnestStateCampus_Gymnasium_ARHU_Text_TashaIntro, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_EARNEST_STATE_TASHA, EarnestStateCampus_Gymnasium_ARHU_Text_TashaDefeat
	call EarnestStateCampus_Gymnasium_ARHU_EventScript_CrowdCheer
	msgbox EarnestStateCampus_Gymnasium_ARHU_Text_TashaNext, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_ESU_GYM_TASHA, EarnestStateCampus_Gymnasium_ARHU_Movement_TashaOut
	waitmovement 0
	@ Round 2: DARIUS
	msgbox EarnestStateCampus_Gymnasium_ARHU_Text_AnnounceRoundDarius, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_ESU_GYM_DARIUS, EarnestStateCampus_Gymnasium_ARHU_Movement_DariusIn
	waitmovement 0
	msgbox EarnestStateCampus_Gymnasium_ARHU_Text_DariusIntro, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_EARNEST_STATE_DARIUS, EarnestStateCampus_Gymnasium_ARHU_Text_DariusDefeat
	call EarnestStateCampus_Gymnasium_ARHU_EventScript_CrowdCheer
	msgbox EarnestStateCampus_Gymnasium_ARHU_Text_DariusNext, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_ESU_GYM_DARIUS, EarnestStateCampus_Gymnasium_ARHU_Movement_DariusOut
	waitmovement 0
	@ Round 3: SIMONE
	msgbox EarnestStateCampus_Gymnasium_ARHU_Text_AnnounceRoundSimone, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_ESU_GYM_SIMONE, EarnestStateCampus_Gymnasium_ARHU_Movement_SimoneIn
	waitmovement 0
	msgbox EarnestStateCampus_Gymnasium_ARHU_Text_SimoneIntro, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_EARNEST_STATE_SIMONE, EarnestStateCampus_Gymnasium_ARHU_Text_SimoneDefeat
	call EarnestStateCampus_Gymnasium_ARHU_EventScript_CrowdCheer
	msgbox EarnestStateCampus_Gymnasium_ARHU_Text_SimoneNext, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_ESU_GYM_SIMONE, EarnestStateCampus_Gymnasium_ARHU_Movement_SimoneOut
	waitmovement 0
	@ Round 4: Captain MALIK
	msgbox EarnestStateCampus_Gymnasium_ARHU_Text_AnnounceRoundMalik, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_ESU_GYM_MALIK, EarnestStateCampus_Gymnasium_ARHU_Movement_MalikIn
	waitmovement 0
	msgbox EarnestStateCampus_Gymnasium_ARHU_Text_MalikIntro, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_EARNEST_STATE_MALIK, EarnestStateCampus_Gymnasium_ARHU_Text_MalikDefeat
	call EarnestStateCampus_Gymnasium_ARHU_EventScript_CrowdCheer
	call EarnestStateCampus_Gymnasium_ARHU_EventScript_CrowdCheer
	msgbox EarnestStateCampus_Gymnasium_ARHU_Text_MalikGauntletWon, MSGBOX_DEFAULT
	goto_if_set FLAG_EARNEST_GAUNTLET_CLEARED, EarnestStateCampus_Gymnasium_ARHU_EventScript_GauntletEnd
	setflag FLAG_EARNEST_GAUNTLET_CLEARED
	goto_if_set FLAG_RECEIVED_EARNEST_STATE_MUSCLE_BAND, EarnestStateCampus_Gymnasium_ARHU_EventScript_GiveExpertBelt
	giveitem ITEM_MUSCLE_BAND
	goto_if_eq VAR_RESULT, FALSE, EarnestStateCampus_Gymnasium_ARHU_EventScript_BagFull
	setflag FLAG_RECEIVED_EARNEST_STATE_MUSCLE_BAND
	msgbox EarnestStateCampus_Gymnasium_ARHU_Text_ExplainMuscleBand, MSGBOX_DEFAULT
	goto EarnestStateCampus_Gymnasium_ARHU_EventScript_GauntletEnd
	end

@ Saves that beat MALIK before the gauntlet existed already own the MUSCLE BAND.
EarnestStateCampus_Gymnasium_ARHU_EventScript_GiveExpertBelt::
	giveitem ITEM_EXPERT_BELT
	goto_if_eq VAR_RESULT, FALSE, EarnestStateCampus_Gymnasium_ARHU_EventScript_BagFull
	msgbox EarnestStateCampus_Gymnasium_ARHU_Text_ExplainExpertBelt, MSGBOX_DEFAULT
	goto EarnestStateCampus_Gymnasium_ARHU_EventScript_GauntletEnd
	end

EarnestStateCampus_Gymnasium_ARHU_EventScript_BagFull::
	msgbox gText_TooBadBagIsFull, MSGBOX_DEFAULT
	clearflag FLAG_EARNEST_GAUNTLET_CLEARED
	goto EarnestStateCampus_Gymnasium_ARHU_EventScript_GauntletEnd
	end

@ Win or bag-full, the crowd files out: fade out, reload the room without them.
EarnestStateCampus_Gymnasium_ARHU_EventScript_GauntletEnd::
	closemessage
	applymovement LOCALID_ESU_GYM_MALIK, EarnestStateCampus_Gymnasium_ARHU_Movement_MalikOut
	waitmovement 0
	call EarnestStateCampus_Gymnasium_ARHU_EventScript_CrowdCheer
	msgbox EarnestStateCampus_Gymnasium_ARHU_Text_AnnouncerSignOff, MSGBOX_DEFAULT
	closemessage
	warpsilent MAP_EARNEST_STATE_CAMPUS_GYMNASIUM_ARHU, 5, 7
	waitstate
	releaseall
	end

EarnestStateCampus_Gymnasium_ARHU_EventScript_Tasha::
	lock
	faceplayer
	goto_if_unset FLAG_EARNEST_GAUNTLET_CLEARED, EarnestStateCampus_Gymnasium_ARHU_EventScript_AskCoach
	msgbox EarnestStateCampus_Gymnasium_ARHU_Text_TashaPostBattle, MSGBOX_DEFAULT
	goto EarnestStateCampus_Gymnasium_ARHU_EventScript_FaceCourt
	end

EarnestStateCampus_Gymnasium_ARHU_EventScript_Darius::
	lock
	faceplayer
	goto_if_unset FLAG_EARNEST_GAUNTLET_CLEARED, EarnestStateCampus_Gymnasium_ARHU_EventScript_AskCoach
	msgbox EarnestStateCampus_Gymnasium_ARHU_Text_DariusPostBattle, MSGBOX_DEFAULT
	goto EarnestStateCampus_Gymnasium_ARHU_EventScript_FaceCourt
	end

EarnestStateCampus_Gymnasium_ARHU_EventScript_Simone::
	lock
	faceplayer
	goto_if_unset FLAG_EARNEST_GAUNTLET_CLEARED, EarnestStateCampus_Gymnasium_ARHU_EventScript_AskCoach
	msgbox EarnestStateCampus_Gymnasium_ARHU_Text_SimonePostBattle, MSGBOX_DEFAULT
	goto EarnestStateCampus_Gymnasium_ARHU_EventScript_FaceCourt
	end

EarnestStateCampus_Gymnasium_ARHU_EventScript_Malik::
	lock
	faceplayer
	goto_if_unset FLAG_EARNEST_GAUNTLET_CLEARED, EarnestStateCampus_Gymnasium_ARHU_EventScript_MalikTrashTalk
	msgbox EarnestStateCampus_Gymnasium_ARHU_Text_MalikAfter, MSGBOX_DEFAULT
	goto EarnestStateCampus_Gymnasium_ARHU_EventScript_FaceCourt
	end

EarnestStateCampus_Gymnasium_ARHU_EventScript_MalikTrashTalk::
	msgbox EarnestStateCampus_Gymnasium_ARHU_Text_MalikTrashTalk, MSGBOX_DEFAULT
	goto EarnestStateCampus_Gymnasium_ARHU_EventScript_FaceCourt
	end

EarnestStateCampus_Gymnasium_ARHU_EventScript_AskCoach::
	msgbox EarnestStateCampus_Gymnasium_ARHU_Text_AskCoach, MSGBOX_DEFAULT
	goto EarnestStateCampus_Gymnasium_ARHU_EventScript_FaceCourt
	end

EarnestStateCampus_Gymnasium_ARHU_EventScript_FaceCourt::
	closemessage
	applymovement VAR_LAST_TALKED, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

EarnestStateCampus_Gymnasium_ARHU_EventScript_TrophyStatue::
	msgbox EarnestStateCampus_Gymnasium_ARHU_Text_TrophyStatue, MSGBOX_SIGN
	end

EarnestStateCampus_Gymnasium_ARHU_EventScript_UnofficialNotice::
	msgbox EarnestStateCampus_Gymnasium_ARHU_Text_UnofficialNotice, MSGBOX_SIGN
	end

EarnestStateCampus_Gymnasium_ARHU_EventScript_CrowdCheer::
	playse SE_APPLAUSE
	applymovement LOCALID_ESU_GYM_FAN_1, EarnestStateCampus_Gymnasium_ARHU_Movement_Cheer
	applymovement LOCALID_ESU_GYM_FAN_2, EarnestStateCampus_Gymnasium_ARHU_Movement_Cheer
	applymovement LOCALID_ESU_GYM_FAN_3, EarnestStateCampus_Gymnasium_ARHU_Movement_Cheer
	applymovement LOCALID_ESU_GYM_FAN_4, EarnestStateCampus_Gymnasium_ARHU_Movement_Cheer
	applymovement LOCALID_ESU_GYM_FAN_5, EarnestStateCampus_Gymnasium_ARHU_Movement_Cheer
	applymovement LOCALID_ESU_GYM_FAN_6, EarnestStateCampus_Gymnasium_ARHU_Movement_Cheer
	applymovement LOCALID_ESU_GYM_SIDELINE_1, EarnestStateCampus_Gymnasium_ARHU_Movement_Cheer
	applymovement LOCALID_ESU_GYM_SIDELINE_2, EarnestStateCampus_Gymnasium_ARHU_Movement_Cheer
	waitmovement 0
	return

EarnestStateCampus_Gymnasium_ARHU_Movement_Cheer:
	jump_in_place_down
	jump_in_place_down
	step_end

@ The team waits on the bench at (17,4) (17,5) (17,7) (17,8). Each challenger steps up to the right
@ podium at (12,6), facing the player on the left podium at (5,6).
EarnestStateCampus_Gymnasium_ARHU_Movement_TashaIn:
	walk_left
	walk_down
	walk_down
	.rept 4
	walk_left
	.endr
	face_left
	step_end

EarnestStateCampus_Gymnasium_ARHU_Movement_TashaOut:
	.rept 4
	walk_right
	.endr
	walk_up
	walk_up
	walk_right
	face_left
	step_end

EarnestStateCampus_Gymnasium_ARHU_Movement_DariusIn:
	walk_left
	walk_down
	.rept 4
	walk_left
	.endr
	face_left
	step_end

EarnestStateCampus_Gymnasium_ARHU_Movement_DariusOut:
	.rept 4
	walk_right
	.endr
	walk_up
	walk_right
	face_left
	step_end

EarnestStateCampus_Gymnasium_ARHU_Movement_SimoneIn:
	walk_left
	walk_up
	.rept 4
	walk_left
	.endr
	face_left
	step_end

EarnestStateCampus_Gymnasium_ARHU_Movement_SimoneOut:
	.rept 4
	walk_right
	.endr
	walk_down
	walk_right
	face_left
	step_end

EarnestStateCampus_Gymnasium_ARHU_Movement_MalikIn:
	walk_left
	walk_up
	walk_up
	.rept 4
	walk_left
	.endr
	face_left
	step_end

EarnestStateCampus_Gymnasium_ARHU_Movement_MalikOut:
	.rept 4
	walk_right
	.endr
	walk_down
	walk_down
	walk_right
	face_left
	step_end

EarnestStateCampus_Gymnasium_ARHU_Text_CoachIntro:
	.string "I'm COACH BRIGGS. Welcome to\n"
	.string "the GYMNASIUM!\p"
	.string "This is where the Varsity Battle\n"
	.string "Team practices. And they practice\l"
	.string "on visitors.\p"
	.string "Our gauntlet: four battles, back to\n"
	.string "back. No healing between rounds.\p"
	.string "Want to run the gauntlet?$"

EarnestStateCampus_Gymnasium_ARHU_Text_CoachRematch:
	.string "Back for more? The squad's been\n"
	.string "itching for a rematch since you\l"
	.string "embarrassed them.\p"
	.string "Run the gauntlet again?$"

EarnestStateCampus_Gymnasium_ARHU_Text_CoachTakeYourMark:
	.string "That's the spirit! Take your mark\n"
	.string "on the court!$"

EarnestStateCampus_Gymnasium_ARHU_Text_CoachDeclined:
	.string "Smart. Heal up at the HEALTH CENTER\n"
	.string "and come back when you're ready.\p"
	.string "And stay hydrated! FRESH WATER from\n"
	.string "the CAMPUS STORE works wonders.$"

EarnestStateCampus_Gymnasium_ARHU_Text_GauntletRules:
	.string "COACH BRIGGS: Gauntlet rules!\p"
	.string "Four battles, back to back. No\n"
	.string "healing between rounds.\p"
	.string "Items are fair game. Lose once, and\n"
	.string "you start over from the top.\p"
	.string "TASHA! You're up!$"

EarnestStateCampus_Gymnasium_ARHU_Text_TashaIntro:
	.string "TASHA: Aww, look! A walk-on!\p"
	.string "Varsity tryouts are CLOSED, sweetie.\n"
	.string "…Unless you can beat me!$"

EarnestStateCampus_Gymnasium_ARHU_Text_TashaDefeat:
	.string "Okay, okay!\n"
	.string "You've got the moves!$"

EarnestStateCampus_Gymnasium_ARHU_Text_TashaNext:
	.string "TASHA: Don't get comfy. DARIUS\n"
	.string "doesn't go easy on anybody.$"

EarnestStateCampus_Gymnasium_ARHU_Text_DariusIntro:
	.string "DARIUS: Hoo-ah! Captain's orders:\n"
	.string "nobody passes without a sparring\l"
	.string "match!$"

EarnestStateCampus_Gymnasium_ARHU_Text_DariusDefeat:
	.string "Ugh! My form was sloppy!$"

EarnestStateCampus_Gymnasium_ARHU_Text_DariusNext:
	.string "DARIUS: Respect. But SIMONE reads\n"
	.string "battles like a textbook.$"

EarnestStateCampus_Gymnasium_ARHU_Text_SimoneIntro:
	.string "SIMONE: You're still standing?\n"
	.string "Cute.\p"
	.string "I've already counted how many turns\n"
	.string "this takes. Spoiler: not many.$"

EarnestStateCampus_Gymnasium_ARHU_Text_SimoneDefeat:
	.string "…I counted wrong.$"

EarnestStateCampus_Gymnasium_ARHU_Text_SimoneNext:
	.string "SIMONE: Fine. Go ahead.\n"
	.string "The captain's waiting.$"

EarnestStateCampus_Gymnasium_ARHU_Text_MalikIntro:
	.string "MALIK: Three of my starters, down.\p"
	.string "I'm MALIK, captain of the EARNEST\n"
	.string "STATE Varsity Battle Team.\p"
	.string "We've won the Collegiate Cup three\n"
	.string "years running.\p"
	.string "You're not breaking that streak\n"
	.string "in MY gym. Full power!$"

EarnestStateCampus_Gymnasium_ARHU_Text_MalikDefeat:
	.string "…Hah! First loss in this gym all\n"
	.string "season.$"

EarnestStateCampus_Gymnasium_ARHU_Text_MalikGauntletWon:
	.string "MALIK: You ran the whole gauntlet.\n"
	.string "Nobody does that.\p"
	.string "You'd make one heck of a walk-on.\n"
	.string "Here. Every member of the team earns\l"
	.string "one of these. So did you.$"

EarnestStateCampus_Gymnasium_ARHU_Text_ExplainMuscleBand:
	.string "A MUSCLE BAND powers up physical\n"
	.string "moves.\p"
	.string "Put it on a POKéMON that hits hard,\n"
	.string "and watch it hit harder!$"

EarnestStateCampus_Gymnasium_ARHU_Text_ExplainExpertBelt:
	.string "You already have a MUSCLE BAND, so\n"
	.string "take the captain's EXPERT BELT.\p"
	.string "It powers up super-effective hits.\n"
	.string "Know your type matchups!$"

EarnestStateCampus_Gymnasium_ARHU_Text_TashaPostBattle:
	.string "MEDITITE trains its mind through\n"
	.string "meditation.\p"
	.string "It eats just one BERRY a day.\n"
	.string "Eating less is part of its training!$"

EarnestStateCampus_Gymnasium_ARHU_Text_DariusPostBattle:
	.string "MACHOP works out by hefting a\n"
	.string "GRAVELER like a barbell.\p"
	.string "I tried it once. Only once.$"

EarnestStateCampus_Gymnasium_ARHU_Text_SimonePostBattle:
	.string "SWABLU's cotton wings let it ride\n"
	.string "updrafts all day.\p"
	.string "I timed my RALTS to sense your next\n"
	.string "move. Didn't help. Rude.$"

EarnestStateCampus_Gymnasium_ARHU_Text_MalikTrashTalk:
	.string "MALIK: Visitors don't just walk up\n"
	.string "to the captain.\p"
	.string "Talk to COACH BRIGGS. If you survive\n"
	.string "my squad, then we'll talk.$"

EarnestStateCampus_Gymnasium_ARHU_Text_MalikAfter:
	.string "RIOLU can see emotions like joy\n"
	.string "and anger as waves.\p"
	.string "It knew you'd win before I did.$"

EarnestStateCampus_Gymnasium_ARHU_Text_AskCoach:
	.string "Hey, no free sparring. Talk to\n"
	.string "COACH BRIGGS if you want the\l"
	.string "gauntlet.$"

EarnestStateCampus_Gymnasium_ARHU_Text_TrophyStatue:
	.string "EARNEST STATE VARSITY BATTLE TEAM\n"
	.string "Collegiate Cup Champions\p"
	.string "Captain: MALIK$"

EarnestStateCampus_Gymnasium_ARHU_Text_UnofficialNotice:
	.string "VARSITY PRACTICE SCHEDULE\p"
	.string "Mornings: conditioning.\n"
	.string "Afternoons: sparring.\p"
	.string "Visitors welcome. Ask COACH BRIGGS\n"
	.string "about the gauntlet!$"

EarnestStateCampus_Gymnasium_ARHU_Text_AnnouncerWelcome:
	.string "ANNOUNCER: Ladies and gentlemen,\n"
	.string "welcome to the GYMNASIUM!\p"
	.string "Today, a challenger takes on the\n"
	.string "EARNEST STATE VARSITY BATTLE TEAM!\p"
	.string "Four battles! No healing! Let's hear\n"
	.string "it for {PLAYER}!$"

EarnestStateCampus_Gymnasium_ARHU_Text_AnnounceRoundDarius:
	.string "ANNOUNCER: One down! Next up, the\n"
	.string "powerhouse of the squad… DARIUS!$"

EarnestStateCampus_Gymnasium_ARHU_Text_AnnounceRoundSimone:
	.string "ANNOUNCER: Two down! Stepping up,\n"
	.string "the team's top strategist… SIMONE!$"

EarnestStateCampus_Gymnasium_ARHU_Text_AnnounceRoundMalik:
	.string "ANNOUNCER: Three down! The crowd is\n"
	.string "on its feet! And here he is…\p"
	.string "Three-time Collegiate Cup champion,\n"
	.string "team captain… MALIK!$"

EarnestStateCampus_Gymnasium_ARHU_Text_AnnouncerSignOff:
	.string "ANNOUNCER: That's the gauntlet,\n"
	.string "folks! Drive home safe!$"
