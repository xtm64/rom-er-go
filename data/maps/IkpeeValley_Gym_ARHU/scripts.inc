IkpeeValley_Gym_ARHU_MapScripts::
	.byte 0

@ Apothecary Triage (Orange-Islands-style gym trial).
@ Four patients, each hit by one of VICTORIA's status moves. Choose the right remedy for each.
@ A wrong choice makes that station's ranger battle the player. Treat all four and the aide steps aside.
IkpeeValley_Gym_ARHU_EventScript_NotYet::
	lockall
	applymovement LOCALID_IKPEE_GYM_GUIDE, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox IkpeeValley_Gym_ARHU_Text_NotYet, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, Common_Movement_WalkDown
	waitmovement 0
	releaseall
	end

IkpeeValley_Gym_ARHU_EventScript_ChooseRemedy::
	dynmultipush IkpeeValley_Gym_ARHU_Text_RemedyRawst, 0
	dynmultipush IkpeeValley_Gym_ARHU_Text_RemedyPecha, 1
	dynmultipush IkpeeValley_Gym_ARHU_Text_RemedyCheri, 2
	dynmultipush IkpeeValley_Gym_ARHU_Text_RemedyUnwind, 3
	dynmultipush IkpeeValley_Gym_ARHU_Text_RemedyChesto, 4
	dynmultistack 0, 0, TRUE, 5, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	return

IkpeeValley_Gym_ARHU_EventScript_Treated::
	playse SE_SUCCESS
	waitse
	msgbox IkpeeValley_Gym_ARHU_Text_Treated, MSGBOX_DEFAULT
	goto_if_unset FLAG_IKPEE_TRIAGE_BURN, IkpeeValley_Gym_ARHU_EventScript_Release
	goto_if_unset FLAG_IKPEE_TRIAGE_POISON, IkpeeValley_Gym_ARHU_EventScript_Release
	goto_if_unset FLAG_IKPEE_TRIAGE_PARALYSIS, IkpeeValley_Gym_ARHU_EventScript_Release
	goto_if_unset FLAG_IKPEE_TRIAGE_BOUND, IkpeeValley_Gym_ARHU_EventScript_Release
	goto_if_set FLAG_IKPEE_TRIAGE_DONE, IkpeeValley_Gym_ARHU_EventScript_Release
	msgbox IkpeeValley_Gym_ARHU_Text_AllStable, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_IKPEE_GYM_AIDE
	setflag FLAG_IKPEE_TRIAGE_DONE
	fadescreen FADE_FROM_BLACK
	msgbox IkpeeValley_Gym_ARHU_Text_AideMoved, MSGBOX_DEFAULT
	goto IkpeeValley_Gym_ARHU_EventScript_Release

IkpeeValley_Gym_ARHU_EventScript_Release::
	release
	end

IkpeeValley_Gym_ARHU_EventScript_AlreadyTreated::
	msgbox IkpeeValley_Gym_ARHU_Text_AlreadyTreated, MSGBOX_DEFAULT
	release
	end

IkpeeValley_Gym_ARHU_EventScript_PatientBurn::
	lock
	goto_if_set FLAG_IKPEE_TRIAGE_BURN, IkpeeValley_Gym_ARHU_EventScript_AlreadyTreated
	playmoncry SPECIES_ZIGZAGOON, CRY_MODE_WEAK
	waitmoncry
	msgbox IkpeeValley_Gym_ARHU_Text_SymptomsBurn, MSGBOX_DEFAULT
	message IkpeeValley_Gym_ARHU_Text_WhichRemedy
	waitmessage
	call IkpeeValley_Gym_ARHU_EventScript_ChooseRemedy
	goto_if_eq VAR_RESULT, 0, IkpeeValley_Gym_ARHU_EventScript_CureBurn
	msgbox IkpeeValley_Gym_ARHU_Text_WrongRemedy, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_IKPEE_GYM_ROWAN, Common_Movement_ExclamationMark
	waitmovement 0
	goto_if_defeated TRAINER_IKPEE_GYM_ROWAN, IkpeeValley_Gym_ARHU_EventScript_TryAgain
	msgbox IkpeeValley_Gym_ARHU_Text_RowanChallenge, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_IKPEE_GYM_ROWAN, IkpeeValley_Gym_ARHU_Text_RowanDefeat
	msgbox IkpeeValley_Gym_ARHU_Text_TryAgain, MSGBOX_DEFAULT
	release
	end

IkpeeValley_Gym_ARHU_EventScript_CureBurn::
	setflag FLAG_IKPEE_TRIAGE_BURN
	goto IkpeeValley_Gym_ARHU_EventScript_Treated

IkpeeValley_Gym_ARHU_EventScript_Rowan::
	lock
	faceplayer
	goto_if_set FLAG_IKPEE_TRIAGE_BURN, IkpeeValley_Gym_ARHU_EventScript_RowanThanks
	msgbox IkpeeValley_Gym_ARHU_Text_RowanHint, MSGBOX_DEFAULT
	release
	end

IkpeeValley_Gym_ARHU_EventScript_RowanThanks::
	msgbox IkpeeValley_Gym_ARHU_Text_RowanThanks, MSGBOX_DEFAULT
	release
	end

IkpeeValley_Gym_ARHU_EventScript_PatientPoison::
	lock
	goto_if_set FLAG_IKPEE_TRIAGE_POISON, IkpeeValley_Gym_ARHU_EventScript_AlreadyTreated
	playmoncry SPECIES_PIDGEY, CRY_MODE_WEAK
	waitmoncry
	msgbox IkpeeValley_Gym_ARHU_Text_SymptomsPoison, MSGBOX_DEFAULT
	message IkpeeValley_Gym_ARHU_Text_WhichRemedy
	waitmessage
	call IkpeeValley_Gym_ARHU_EventScript_ChooseRemedy
	goto_if_eq VAR_RESULT, 1, IkpeeValley_Gym_ARHU_EventScript_CurePoison
	msgbox IkpeeValley_Gym_ARHU_Text_WrongRemedy, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_IKPEE_GYM_SAGE, Common_Movement_ExclamationMark
	waitmovement 0
	goto_if_defeated TRAINER_IKPEE_GYM_SAGE, IkpeeValley_Gym_ARHU_EventScript_TryAgain
	msgbox IkpeeValley_Gym_ARHU_Text_SageChallenge, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_IKPEE_GYM_SAGE, IkpeeValley_Gym_ARHU_Text_SageDefeat
	msgbox IkpeeValley_Gym_ARHU_Text_TryAgain, MSGBOX_DEFAULT
	release
	end

IkpeeValley_Gym_ARHU_EventScript_CurePoison::
	setflag FLAG_IKPEE_TRIAGE_POISON
	goto IkpeeValley_Gym_ARHU_EventScript_Treated

IkpeeValley_Gym_ARHU_EventScript_Sage::
	lock
	faceplayer
	goto_if_set FLAG_IKPEE_TRIAGE_POISON, IkpeeValley_Gym_ARHU_EventScript_SageThanks
	msgbox IkpeeValley_Gym_ARHU_Text_SageHint, MSGBOX_DEFAULT
	release
	end

IkpeeValley_Gym_ARHU_EventScript_SageThanks::
	msgbox IkpeeValley_Gym_ARHU_Text_SageThanks, MSGBOX_DEFAULT
	release
	end

IkpeeValley_Gym_ARHU_EventScript_PatientParalysis::
	lock
	goto_if_set FLAG_IKPEE_TRIAGE_PARALYSIS, IkpeeValley_Gym_ARHU_EventScript_AlreadyTreated
	playmoncry SPECIES_SKITTY, CRY_MODE_WEAK
	waitmoncry
	msgbox IkpeeValley_Gym_ARHU_Text_SymptomsParalysis, MSGBOX_DEFAULT
	message IkpeeValley_Gym_ARHU_Text_WhichRemedy
	waitmessage
	call IkpeeValley_Gym_ARHU_EventScript_ChooseRemedy
	goto_if_eq VAR_RESULT, 2, IkpeeValley_Gym_ARHU_EventScript_CureParalysis
	msgbox IkpeeValley_Gym_ARHU_Text_WrongRemedy, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_IKPEE_GYM_ELLIS, Common_Movement_ExclamationMark
	waitmovement 0
	goto_if_defeated TRAINER_IKPEE_GYM_ELLIS, IkpeeValley_Gym_ARHU_EventScript_TryAgain
	msgbox IkpeeValley_Gym_ARHU_Text_EllisChallenge, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_IKPEE_GYM_ELLIS, IkpeeValley_Gym_ARHU_Text_EllisDefeat
	msgbox IkpeeValley_Gym_ARHU_Text_TryAgain, MSGBOX_DEFAULT
	release
	end

IkpeeValley_Gym_ARHU_EventScript_CureParalysis::
	setflag FLAG_IKPEE_TRIAGE_PARALYSIS
	goto IkpeeValley_Gym_ARHU_EventScript_Treated

IkpeeValley_Gym_ARHU_EventScript_Ellis::
	lock
	faceplayer
	goto_if_set FLAG_IKPEE_TRIAGE_PARALYSIS, IkpeeValley_Gym_ARHU_EventScript_EllisThanks
	msgbox IkpeeValley_Gym_ARHU_Text_EllisHint, MSGBOX_DEFAULT
	release
	end

IkpeeValley_Gym_ARHU_EventScript_EllisThanks::
	msgbox IkpeeValley_Gym_ARHU_Text_EllisThanks, MSGBOX_DEFAULT
	release
	end

IkpeeValley_Gym_ARHU_EventScript_PatientBound::
	lock
	goto_if_set FLAG_IKPEE_TRIAGE_BOUND, IkpeeValley_Gym_ARHU_EventScript_AlreadyTreated
	playmoncry SPECIES_BUNEARY, CRY_MODE_WEAK
	waitmoncry
	msgbox IkpeeValley_Gym_ARHU_Text_SymptomsBound, MSGBOX_DEFAULT
	message IkpeeValley_Gym_ARHU_Text_WhichRemedy
	waitmessage
	call IkpeeValley_Gym_ARHU_EventScript_ChooseRemedy
	goto_if_eq VAR_RESULT, 3, IkpeeValley_Gym_ARHU_EventScript_CureBound
	msgbox IkpeeValley_Gym_ARHU_Text_WrongRemedy, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_IKPEE_GYM_JUNIPER, Common_Movement_ExclamationMark
	waitmovement 0
	goto_if_defeated TRAINER_IKPEE_GYM_JUNIPER, IkpeeValley_Gym_ARHU_EventScript_TryAgain
	msgbox IkpeeValley_Gym_ARHU_Text_JuniperChallenge, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_IKPEE_GYM_JUNIPER, IkpeeValley_Gym_ARHU_Text_JuniperDefeat
	msgbox IkpeeValley_Gym_ARHU_Text_TryAgain, MSGBOX_DEFAULT
	release
	end

IkpeeValley_Gym_ARHU_EventScript_CureBound::
	setflag FLAG_IKPEE_TRIAGE_BOUND
	goto IkpeeValley_Gym_ARHU_EventScript_Treated

IkpeeValley_Gym_ARHU_EventScript_Juniper::
	lock
	faceplayer
	goto_if_set FLAG_IKPEE_TRIAGE_BOUND, IkpeeValley_Gym_ARHU_EventScript_JuniperThanks
	msgbox IkpeeValley_Gym_ARHU_Text_JuniperHint, MSGBOX_DEFAULT
	release
	end

IkpeeValley_Gym_ARHU_EventScript_JuniperThanks::
	msgbox IkpeeValley_Gym_ARHU_Text_JuniperThanks, MSGBOX_DEFAULT
	release
	end

IkpeeValley_Gym_ARHU_EventScript_TryAgain::
	msgbox IkpeeValley_Gym_ARHU_Text_TryAgain, MSGBOX_DEFAULT
	release
	end

IkpeeValley_Gym_ARHU_EventScript_Aide::
	msgbox IkpeeValley_Gym_ARHU_Text_Aide, MSGBOX_NPC
	end

IkpeeValley_Gym_ARHU_EventScript_Guide::
	lock
	faceplayer
	goto_if_set FLAG_BADGE02_GET, IkpeeValley_Gym_ARHU_EventScript_GuidePostVictory
	msgbox IkpeeValley_Gym_ARHU_Text_GuideAdvice, MSGBOX_DEFAULT
	release
	end

IkpeeValley_Gym_ARHU_EventScript_GuidePostVictory::
	msgbox IkpeeValley_Gym_ARHU_Text_GuidePostVictory, MSGBOX_DEFAULT
	release
	end

IkpeeValley_Gym_ARHU_EventScript_GymStatue::
	lockall
	goto_if_set FLAG_BADGE02_GET, IkpeeValley_Gym_ARHU_EventScript_GymStatueCertified
	msgbox IkpeeValley_Gym_ARHU_Text_GymStatue, MSGBOX_DEFAULT
	releaseall
	end

IkpeeValley_Gym_ARHU_EventScript_GymStatueCertified::
	msgbox IkpeeValley_Gym_ARHU_Text_GymStatueCertified, MSGBOX_DEFAULT
	releaseall
	end

IkpeeValley_Gym_ARHU_EventScript_Victoria::
	trainerbattle_single TRAINER_IKPEE_GYM_VICTORIA, IkpeeValley_Gym_ARHU_Text_VictoriaIntro, IkpeeValley_Gym_ARHU_Text_VictoriaDefeat, IkpeeValley_Gym_ARHU_EventScript_VictoriaDefeated, NO_MUSIC
	goto_if_unset FLAG_RECEIVED_HM_CUT, IkpeeValley_Gym_ARHU_EventScript_GivePrizes
	goto_if_unset FLAG_RECEIVED_IKPEE_GYM_TM, IkpeeValley_Gym_ARHU_EventScript_GivePrizes
	msgbox IkpeeValley_Gym_ARHU_Text_VictoriaPostBattle, MSGBOX_DEFAULT
	release
	end

IkpeeValley_Gym_ARHU_EventScript_VictoriaDefeated::
	goto_if_set FLAG_BADGE02_GET, IkpeeValley_Gym_ARHU_EventScript_GivePrizes
	message IkpeeValley_Gym_ARHU_Text_ReceivedBadge
	waitmessage
	call Common_EventScript_PlayGymBadgeFanfare
	msgbox IkpeeValley_Gym_ARHU_Text_BadgeInfo, MSGBOX_DEFAULT
	setflag FLAG_BADGE02_GET
	goto IkpeeValley_Gym_ARHU_EventScript_GivePrizes
	end

IkpeeValley_Gym_ARHU_EventScript_GivePrizes::
	call_if_unset FLAG_RECEIVED_HM_CUT, IkpeeValley_Gym_ARHU_EventScript_GiveCut
	call_if_unset FLAG_RECEIVED_IKPEE_GYM_TM, IkpeeValley_Gym_ARHU_EventScript_GiveTM
	release
	end

IkpeeValley_Gym_ARHU_EventScript_GiveCut::
	giveitem ITEM_HM01
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_HM_CUT
	msgbox IkpeeValley_Gym_ARHU_Text_ExplainCut, MSGBOX_DEFAULT
	return

IkpeeValley_Gym_ARHU_EventScript_GiveTM::
	msgbox IkpeeValley_Gym_ARHU_Text_GiveTM, MSGBOX_DEFAULT
	giveitem ITEM_TM19
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_IKPEE_GYM_TM
	msgbox IkpeeValley_Gym_ARHU_Text_ExplainTM, MSGBOX_DEFAULT
	return

IkpeeValley_Gym_ARHU_Text_RemedyRawst:
	.string "RAWST BERRY$"

IkpeeValley_Gym_ARHU_Text_RemedyPecha:
	.string "PECHA BERRY$"

IkpeeValley_Gym_ARHU_Text_RemedyCheri:
	.string "CHERI BERRY$"

IkpeeValley_Gym_ARHU_Text_RemedyUnwind:
	.string "UNWIND THE VINES$"

IkpeeValley_Gym_ARHU_Text_RemedyChesto:
	.string "CHESTO BERRY$"

IkpeeValley_Gym_ARHU_Text_SymptomsBurn:
	.string "ZIGZAGOON's fur is singed along one\n"
	.string "side. It flinches every time it tries\l"
	.string "to swing a paw.\p"
	.string "There's a faint smell of smoke.$"

IkpeeValley_Gym_ARHU_Text_SymptomsPoison:
	.string "PIDGEY is shivering. There's a purple\n"
	.string "tinge under its feathers.\p"
	.string "It winces with every breath.$"

IkpeeValley_Gym_ARHU_Text_SymptomsParalysis:
	.string "SKITTY tries to stand, then locks up\n"
	.string "mid-step, twitching.\p"
	.string "Yellow pollen is stuck in its fur.$"

IkpeeValley_Gym_ARHU_Text_SymptomsBound:
	.string "BUNEARY is wrapped in thick blue\n"
	.string "vines. They squeeze tighter every\l"
	.string "time it struggles.$"

IkpeeValley_Gym_ARHU_Text_RowanHint:
	.string "ROWAN: That one's from a WILL-O-WISP.\n"
	.string "The burn halves its strength.\p"
	.string "If you know the cure, treat it.$"

IkpeeValley_Gym_ARHU_Text_RowanChallenge:
	.string "ROWAN: Wrong call! A burn spreads if\n"
	.string "you wait. Let me show you how much\lit hurts!$"

IkpeeValley_Gym_ARHU_Text_RowanDefeat:
	.string "That's how it feels from the\n"
	.string "other side.$"

IkpeeValley_Gym_ARHU_Text_RowanThanks:
	.string "It's resting easy now.\n"
	.string "Good hands, Trainer.$"

IkpeeValley_Gym_ARHU_Text_SageHint:
	.string "SAGE: Poison works slowly. Every step\n"
	.string "costs it a little more.\p"
	.string "If you know the cure, treat it.$"

IkpeeValley_Gym_ARHU_Text_SageChallenge:
	.string "SAGE: That won't touch poison! Feel\n"
	.string "it for yourself, then try again!$"

IkpeeValley_Gym_ARHU_Text_SageDefeat:
	.string "Poison's patient. You have to be\n"
	.string "faster.$"

IkpeeValley_Gym_ARHU_Text_SageThanks:
	.string "It's resting easy now.\n"
	.string "Good hands, Trainer.$"

IkpeeValley_Gym_ARHU_Text_EllisHint:
	.string "ELLIS: STUN SPORE. Its nerves are\n"
	.string "all tangled up.\p"
	.string "If you know the cure, treat it.$"

IkpeeValley_Gym_ARHU_Text_EllisChallenge:
	.string "ELLIS: Paralysis doesn't care about\n"
	.string "that! Battle me while you think it\lover!$"

IkpeeValley_Gym_ARHU_Text_EllisDefeat:
	.string "Lovely. Now treat the poor thing.$"

IkpeeValley_Gym_ARHU_Text_EllisThanks:
	.string "It's resting easy now.\n"
	.string "Good hands, Trainer.$"

IkpeeValley_Gym_ARHU_Text_JuniperHint:
	.string "JUNIPER: Bound by TANGELA's vines.\n"
	.string "Pulling makes it worse.\p"
	.string "If you know the cure, treat it.$"

IkpeeValley_Gym_ARHU_Text_JuniperChallenge:
	.string "JUNIPER: You can't feed a berry to a\n"
	.string "vine! Let's go!$"

IkpeeValley_Gym_ARHU_Text_JuniperDefeat:
	.string "Gently. Always gently.$"

IkpeeValley_Gym_ARHU_Text_JuniperThanks:
	.string "It's resting easy now.\n"
	.string "Good hands, Trainer.$"

IkpeeValley_Gym_ARHU_Text_WhichRemedy:
	.string "Which remedy will you use?$"

IkpeeValley_Gym_ARHU_Text_WrongRemedy:
	.string "...It didn't help.\n"
	.string "The POKéMON whimpers.$"

IkpeeValley_Gym_ARHU_Text_TryAgain:
	.string "Take a breath. Look at the symptoms\n"
	.string "again, then try another remedy.$"

IkpeeValley_Gym_ARHU_Text_Treated:
	.string "The POKéMON relaxes.\n"
	.string "Its breathing slows and evens out.$"

IkpeeValley_Gym_ARHU_Text_AlreadyTreated:
	.string "It's sleeping peacefully.$"

IkpeeValley_Gym_ARHU_Text_AllStable:
	.string "AIDE: All four patients are stable!\n"
	.string "VICTORIA will see you now!$"

IkpeeValley_Gym_ARHU_Text_AideMoved:
	.string "The aide stepped aside.\n"
	.string "The path to VICTORIA is open.$"

IkpeeValley_Gym_ARHU_Text_Aide:
	.string "AIDE: Sorry, no one sees VICTORIA\n"
	.string "until every patient in the clinic is\l"
	.string "stable.\p"
	.string "Look at each one closely. The\n"
	.string "symptoms tell you everything.$"

IkpeeValley_Gym_ARHU_Text_NotYet:
	.string "Oh! VICTORIA isn't here right now.\p"
	.string "She's at the RANGER LODGE talking to\n"
	.string "the crowd about the closed trail.\p"
	.string "Go hear her out first!$"

IkpeeValley_Gym_ARHU_Text_GuideAdvice:
	.string "Yo, challenger! Welcome to the\n"
	.string "APOTHECARY!\p"
	.string "This GYM is a clinic. Every patient\n"
	.string "was hit by a move VICTORIA's team\l"
	.string "uses on you.\p"
	.string "Learn the cures here, and you'll know\n"
	.string "what to pack for her.\p"
	.string "VICTORIA doesn't hit hard. She makes\n"
	.string "you bleed out slow. Burn, poison,\l"
	.string "paralysis, binding.\p"
	.string "Bring heals, and switch out of a bad\n"
	.string "spot before it gets worse!$"

IkpeeValley_Gym_ARHU_Text_GuidePostVictory:
	.string "You outlasted the stall!\n"
	.string "That's a real ranger's patience!$"

IkpeeValley_Gym_ARHU_Text_GymStatue:
	.string "IKPEE VALLEY POKéMON GYM$"

IkpeeValley_Gym_ARHU_Text_GymStatueCertified:
	.string "IKPEE VALLEY POKéMON GYM\p"
	.string "VICTORIA'S CERTIFIED TRAINERS:\n"
	.string "{PLAYER}$"

IkpeeValley_Gym_ARHU_Text_VictoriaIntro:
	.string "So you got past my clinic.\p"
	.string "Then you've seen what I do. I don't\n"
	.string "knock POKéMON out. I wear them down.\p"
	.string "Up on that mountain, nothing will\n"
	.string "fight you fair. Neither will I.\p"
	.string "I'm VICTORIA. Let's see how you\n"
	.string "care for your team when it hurts.$"

IkpeeValley_Gym_ARHU_Text_VictoriaDefeat:
	.string "...You kept them standing.\p"
	.string "That's what I needed to see.$"

IkpeeValley_Gym_ARHU_Text_ReceivedBadge:
	.string "{PLAYER} received the BRAMBLE BADGE\n"
	.string "from VICTORIA.$"

IkpeeValley_Gym_ARHU_Text_BadgeInfo:
	.string "The BRAMBLE BADGE means I trust you\n"
	.string "on the mountain. The rangers at the\l"
	.string "gate will let you through.\p"
	.string "It also lets you use CUT outside of\n"
	.string "battle. The forest trails are thick\l"
	.string "with overgrowth. Take this.$"

IkpeeValley_Gym_ARHU_Text_ExplainCut:
	.string "That HM is CUT. Clear a path, but\n"
	.string "only what's in your way. The forest\l"
	.string "grows back. Let it.$"

IkpeeValley_Gym_ARHU_Text_GiveTM:
	.string "And this is from my garden, so to\n"
	.string "speak.$"

IkpeeValley_Gym_ARHU_Text_ExplainTM:
	.string "TM19 is GIGA DRAIN. It hurts the foe\n"
	.string "and heals the user.\p"
	.string "Patience pays, {PLAYER}.$"

IkpeeValley_Gym_ARHU_Text_VictoriaPostBattle:
	.string "Talk to CAPTAIN CHIDI at the lodge\n"
	.string "before you climb. He'll brief you.\p"
	.string "And if you see MIRA or WESTIN up\n"
	.string "there... Please. Look out for them.$"
