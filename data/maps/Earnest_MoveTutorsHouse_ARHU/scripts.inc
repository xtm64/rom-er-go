@ A retired contest coach. She reminds POKéMON of forgotten moves (one HEART SCALE each)
@ and teaches crowd-pleasing moves for ¥3000 each, as often as the player likes.
Earnest_MoveTutorsHouse_ARHU_MapScripts::
	.byte 0

Earnest_MoveTutorsHouse_ARHU_EventScript_Coach::
	lockall
	applymovement LOCALID_EARNEST_TUTOR_COACH, Common_Movement_FacePlayer
	waitmovement 0
	msgbox Earnest_MoveTutorsHouse_ARHU_Text_Welcome, MSGBOX_DEFAULT
	dynmultipush Earnest_MoveTutorsHouse_ARHU_Text_MenuRemind, 0
	dynmultipush Earnest_MoveTutorsHouse_ARHU_Text_MenuTutor, 1
	dynmultipush Earnest_MoveTutorsHouse_ARHU_Text_MenuCancel, 2
	dynmultistack 0, 0, FALSE, 3, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	switch VAR_RESULT
	case 0, Earnest_MoveTutorsHouse_ARHU_EventScript_Remind
	case 1, Earnest_MoveTutorsHouse_ARHU_EventScript_Tutor
	goto Earnest_MoveTutorsHouse_ARHU_EventScript_Goodbye
	end

Earnest_MoveTutorsHouse_ARHU_EventScript_Goodbye::
	msgbox Earnest_MoveTutorsHouse_ARHU_Text_Goodbye, MSGBOX_DEFAULT
	releaseall
	end

@ ---- Move Reminder (same rules as Emerald's Fallarbor relearner) ----
Earnest_MoveTutorsHouse_ARHU_EventScript_Remind::
	checkitem ITEM_HEART_SCALE
	goto_if_eq VAR_RESULT, FALSE, Earnest_MoveTutorsHouse_ARHU_EventScript_NoHeartScale
	msgbox Earnest_MoveTutorsHouse_ARHU_Text_HeartScaleTeach, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Earnest_MoveTutorsHouse_ARHU_EventScript_Goodbye
Earnest_MoveTutorsHouse_ARHU_EventScript_RemindChooseMon::
	msgbox Earnest_MoveTutorsHouse_ARHU_Text_RemindWhichMon, MSGBOX_DEFAULT
	setmoverelearnerstate MOVE_RELEARNER_LEVEL_UP_MOVES
	chooseboxmon SELECT_PC_MON_MOVE_RELEARNER
	waitstate
	goto_if_eq VAR_0x8004, PARTY_NOTHING_CHOSEN, Earnest_MoveTutorsHouse_ARHU_EventScript_Goodbye
	special IsSelectedMonEgg
	goto_if_eq VAR_RESULT, TRUE, Earnest_MoveTutorsHouse_ARHU_EventScript_RemindEgg
	special Special_HasMoveToRelearn
	goto_if_eq VAR_RESULT, FALSE, Earnest_MoveTutorsHouse_ARHU_EventScript_RemindNothing
	msgbox Earnest_MoveTutorsHouse_ARHU_Text_RemindWhichMove, MSGBOX_DEFAULT
	special TeachMoveRelearnerMove
	goto_if_eq VAR_RESULT, FALSE, Earnest_MoveTutorsHouse_ARHU_EventScript_RemindChooseMon
	removeitem ITEM_HEART_SCALE
	msgbox Earnest_MoveTutorsHouse_ARHU_Text_RemindDone, MSGBOX_DEFAULT
	releaseall
	end

Earnest_MoveTutorsHouse_ARHU_EventScript_NoHeartScale::
	msgbox Earnest_MoveTutorsHouse_ARHU_Text_NoHeartScale, MSGBOX_DEFAULT
	releaseall
	end

Earnest_MoveTutorsHouse_ARHU_EventScript_RemindEgg::
	msgbox Earnest_MoveTutorsHouse_ARHU_Text_RemindEgg, MSGBOX_DEFAULT
	goto Earnest_MoveTutorsHouse_ARHU_EventScript_RemindChooseMon
	end

Earnest_MoveTutorsHouse_ARHU_EventScript_RemindNothing::
	msgbox Earnest_MoveTutorsHouse_ARHU_Text_RemindNothing, MSGBOX_DEFAULT
	goto Earnest_MoveTutorsHouse_ARHU_EventScript_RemindChooseMon
	end

@ ---- Tutor: ¥3000 a lesson ----
Earnest_MoveTutorsHouse_ARHU_EventScript_Tutor::
	msgbox Earnest_MoveTutorsHouse_ARHU_Text_WhichMove, MSGBOX_DEFAULT
	dynmultipush Earnest_MoveTutorsHouse_ARHU_Text_MoveDazzlingGleam, 0
	dynmultipush Earnest_MoveTutorsHouse_ARHU_Text_MoveEncore, 1
	dynmultipush Earnest_MoveTutorsHouse_ARHU_Text_MoveHelpingHand, 2
	dynmultipush Earnest_MoveTutorsHouse_ARHU_Text_MenuCancel, 9
	dynmultistack 0, 0, FALSE, 4, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	goto_if_eq VAR_RESULT, 0, Earnest_MoveTutorsHouse_ARHU_EventScript_TeachDazzlingGleam
	goto_if_eq VAR_RESULT, 1, Earnest_MoveTutorsHouse_ARHU_EventScript_TeachEncore
	goto_if_eq VAR_RESULT, 2, Earnest_MoveTutorsHouse_ARHU_EventScript_TeachHelpingHand
	goto Earnest_MoveTutorsHouse_ARHU_EventScript_Goodbye
	end

Earnest_MoveTutorsHouse_ARHU_EventScript_TeachDazzlingGleam::
	setvar VAR_0x8005, MOVE_DAZZLING_GLEAM
	goto Earnest_MoveTutorsHouse_ARHU_EventScript_TeachMove
	end

Earnest_MoveTutorsHouse_ARHU_EventScript_TeachEncore::
	setvar VAR_0x8005, MOVE_ENCORE
	goto Earnest_MoveTutorsHouse_ARHU_EventScript_TeachMove
	end

Earnest_MoveTutorsHouse_ARHU_EventScript_TeachHelpingHand::
	setvar VAR_0x8005, MOVE_HELPING_HAND
	goto Earnest_MoveTutorsHouse_ARHU_EventScript_TeachMove
	end

Earnest_MoveTutorsHouse_ARHU_EventScript_TeachMove::
	copyvar VAR_0x8008, VAR_0x8005
	checkmoney 3000
	goto_if_eq VAR_RESULT, FALSE, Earnest_MoveTutorsHouse_ARHU_EventScript_NoMoney
	msgbox Earnest_MoveTutorsHouse_ARHU_Text_TutorWhichMon, MSGBOX_DEFAULT
	copyvar VAR_0x8005, VAR_0x8008
	call MoveTutor_EventScript_OpenBox
	goto_if_eq VAR_RESULT, FALSE, Earnest_MoveTutorsHouse_ARHU_EventScript_Goodbye
	removemoney 3000
	playse SE_SHOP
	msgbox Earnest_MoveTutorsHouse_ARHU_Text_TutorDone, MSGBOX_DEFAULT
	releaseall
	end

Earnest_MoveTutorsHouse_ARHU_EventScript_NoMoney::
	msgbox Earnest_MoveTutorsHouse_ARHU_Text_NoMoney, MSGBOX_DEFAULT
	releaseall
	end

Earnest_MoveTutorsHouse_ARHU_EventScript_Student::
	msgbox Earnest_MoveTutorsHouse_ARHU_Text_Student, MSGBOX_NPC
	end

Earnest_MoveTutorsHouse_ARHU_Text_Welcome:
	.string "I coached contest performers for\n"
	.string "thirty years. I still can't sit still.\p"
	.string "A POKéMON never truly forgets a\n"
	.string "move. It only needs reminding.$"

Earnest_MoveTutorsHouse_ARHU_Text_MenuRemind:
	.string "REMIND A MOVE$"

Earnest_MoveTutorsHouse_ARHU_Text_MenuTutor:
	.string "LEARN A MOVE$"

Earnest_MoveTutorsHouse_ARHU_Text_MenuCancel:
	.string "CANCEL$"

Earnest_MoveTutorsHouse_ARHU_Text_Goodbye:
	.string "Chin up, shoulders back.\n"
	.string "Come see me anytime.$"

Earnest_MoveTutorsHouse_ARHU_Text_HeartScaleTeach:
	.string "Ah, a HEART SCALE! For one of those,\n"
	.string "I'll help your POKéMON remember.\p"
	.string "Shall we begin?$"

Earnest_MoveTutorsHouse_ARHU_Text_NoHeartScale:
	.string "Bring me a HEART SCALE, dear, and\n"
	.string "I'll help your POKéMON remember\l"
	.string "a move it's forgotten.$"

Earnest_MoveTutorsHouse_ARHU_Text_RemindWhichMon:
	.string "Which POKéMON needs reminding?$"

Earnest_MoveTutorsHouse_ARHU_Text_RemindWhichMove:
	.string "Which move should it remember?$"

Earnest_MoveTutorsHouse_ARHU_Text_RemindDone:
	.string "Beautiful! Just like the old days.$"

Earnest_MoveTutorsHouse_ARHU_Text_RemindEgg:
	.string "An EGG? It hasn't learned anything\n"
	.string "to forget yet!$"

Earnest_MoveTutorsHouse_ARHU_Text_RemindNothing:
	.string "This one remembers everything it\n"
	.string "knows. Nothing to remind it of.$"

Earnest_MoveTutorsHouse_ARHU_Text_WhichMove:
	.string "These are the moves that win over\n"
	.string "a crowd. ¥3000 a lesson.$"

Earnest_MoveTutorsHouse_ARHU_Text_TutorWhichMon:
	.string "Which POKéMON is my pupil today?$"

Earnest_MoveTutorsHouse_ARHU_Text_TutorDone:
	.string "Bravo! The judges would weep.$"

Earnest_MoveTutorsHouse_ARHU_Text_NoMoney:
	.string "Lessons are ¥3000, dear.\n"
	.string "Come back when you can.$"

Earnest_MoveTutorsHouse_ARHU_Text_Student:
	.string "She coached three MASTER RANK\n"
	.string "champions. I'm on my fourth week of\l"
	.string "learning how to bow.$"

Earnest_MoveTutorsHouse_ARHU_Text_MoveDazzlingGleam:
	.string "DAZZLING GLEAM$"

Earnest_MoveTutorsHouse_ARHU_Text_MoveEncore:
	.string "ENCORE$"

Earnest_MoveTutorsHouse_ARHU_Text_MoveHelpingHand:
	.string "HELPING HAND$"
