EarnestStateCampus_LectureHall_ARHU_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, EarnestStateCampus_LectureHall_ARHU_OnTransition
	.byte 0

@ Lectures: the player is walked to the front seat (3,6), the room dims while the class fills in
@ (FLAG_TEMP_12..15), and PROFESSOR ROWE lectures from the aisle (7,7) with everyone turned toward him.
@ All four Campus Life students sit in the back row (FLAG_TEMP_1C..1F, one per student). Afterwards the
@ player is walked to (2,10), beside the student who wants to talk at (1,10).
EarnestStateCampus_LectureHall_ARHU_OnTransition:
	setvar VAR_0x8004, CAMPUS_LOC_NONE
	special CampusLife_SetupMapStudents
	setflag FLAG_TEMP_12
	setflag FLAG_TEMP_13
	setflag FLAG_TEMP_14
	setflag FLAG_TEMP_15
	end

EarnestStateCampus_LectureHall_ARHU_EventScript_ClassStart::
	getplayerxy VAR_TEMP_2, VAR_TEMP_3
	call_if_eq VAR_TEMP_2, 4, EarnestStateCampus_LectureHall_ARHU_EventScript_WalkToSeatFromLeft
	call_if_ne VAR_TEMP_2, 4, EarnestStateCampus_LectureHall_ARHU_EventScript_WalkToSeatFromRight
	fadescreen FADE_TO_BLACK
	clearflag FLAG_TEMP_12
	clearflag FLAG_TEMP_13
	clearflag FLAG_TEMP_14
	clearflag FLAG_TEMP_15
	addobject LOCALID_ESU_LECTURE_CLASS_1
	addobject LOCALID_ESU_LECTURE_CLASS_2
	addobject LOCALID_ESU_LECTURE_CLASS_3
	addobject LOCALID_ESU_LECTURE_CLASS_4
	removeobject LOCALID_ESU_LECTURE_CAMPUS_0
	removeobject LOCALID_ESU_LECTURE_CAMPUS_1
	removeobject LOCALID_ESU_LECTURE_CAMPUS_2
	removeobject LOCALID_ESU_LECTURE_CAMPUS_3
	special CampusLife_PeekClassDiscussion
	call_if_ne VAR_RESULT, CAMPUS_STUDENT_COUNT, EarnestStateCampus_LectureHall_ARHU_EventScript_SeatCampusStudents
	playse SE_DING_DONG
	waitse
	delay 30
	fadescreen FADE_FROM_BLACK
	applymovement LOCALID_ESU_LECTURE_PROFESSOR, EarnestStateCampus_LectureHall_ARHU_Movement_ProfessorToAisle
	waitmovement 0
	call EarnestStateCampus_LectureHall_ARHU_EventScript_EveryoneWatchProfessor
	msgbox EarnestStateCampus_LectureHall_ARHU_Text_GatherRound, MSGBOX_DEFAULT
	return

EarnestStateCampus_LectureHall_ARHU_EventScript_WalkToSeatFromLeft::
	applymovement LOCALID_PLAYER, EarnestStateCampus_LectureHall_ARHU_Movement_SeatFromLeft
	waitmovement 0
	return

EarnestStateCampus_LectureHall_ARHU_EventScript_WalkToSeatFromRight::
	applymovement LOCALID_PLAYER, EarnestStateCampus_LectureHall_ARHU_Movement_SeatFromRight
	waitmovement 0
	return

@ All four Campus Life students attend. The one who talks after class sits at (1,10); the others take
@ (3,10), (8,10) and (10,10). CampusLife_SeatClassmates moves the objects and clears their flags.
EarnestStateCampus_LectureHall_ARHU_EventScript_SeatCampusStudents::
	setvar VAR_0x8005, LOCALID_ESU_LECTURE_CAMPUS_0
	special CampusLife_SeatClassmates
	addobject LOCALID_ESU_LECTURE_CAMPUS_0
	addobject LOCALID_ESU_LECTURE_CAMPUS_1
	addobject LOCALID_ESU_LECTURE_CAMPUS_2
	addobject LOCALID_ESU_LECTURE_CAMPUS_3
	return

@ VAR_0x8008 = column the seated Campus Life students turn to look at.
EarnestStateCampus_LectureHall_ARHU_EventScript_CampusStudentsLookToward::
	setvar VAR_0x8005, LOCALID_ESU_LECTURE_CAMPUS_0
	special CampusLife_ClassmatesLookToward
	return

@ The professor walks down the aisle to (7,7); the whole room turns to follow him.
EarnestStateCampus_LectureHall_ARHU_EventScript_EveryoneWatchProfessor::
	turnobject LOCALID_PLAYER, DIR_EAST
	turnobject LOCALID_ESU_LECTURE_CLASS_1, DIR_EAST
	turnobject LOCALID_ESU_LECTURE_CLASS_2, DIR_WEST
	turnobject LOCALID_ESU_LECTURE_CLASS_3, DIR_EAST
	turnobject LOCALID_ESU_LECTURE_CLASS_4, DIR_WEST
	turnobject LOCALID_ESU_LECTURE_ABILITY, DIR_EAST
	turnobject LOCALID_ESU_LECTURE_STAB, DIR_WEST
	turnobject LOCALID_ESU_LECTURE_LINK_CABLE, DIR_WEST
	turnobject LOCALID_ESU_LECTURE_QUINN, DIR_WEST
	setvar VAR_0x8008, 7
	call EarnestStateCampus_LectureHall_ARHU_EventScript_CampusStudentsLookToward
	return

EarnestStateCampus_LectureHall_ARHU_EventScript_ClassOver::
	applymovement LOCALID_ESU_LECTURE_PROFESSOR, EarnestStateCampus_LectureHall_ARHU_Movement_ProfessorToLectern
	waitmovement 0
	turnobject LOCALID_PLAYER, DIR_NORTH
	turnobject LOCALID_ESU_LECTURE_CLASS_1, DIR_NORTH
	turnobject LOCALID_ESU_LECTURE_CLASS_2, DIR_NORTH
	turnobject LOCALID_ESU_LECTURE_CLASS_3, DIR_NORTH
	turnobject LOCALID_ESU_LECTURE_CLASS_4, DIR_NORTH
	turnobject LOCALID_ESU_LECTURE_ABILITY, DIR_NORTH
	turnobject LOCALID_ESU_LECTURE_STAB, DIR_NORTH
	turnobject LOCALID_ESU_LECTURE_LINK_CABLE, DIR_EAST
	turnobject LOCALID_ESU_LECTURE_QUINN, DIR_WEST
	turnobject LOCALID_ESU_LECTURE_CAMPUS_0, DIR_NORTH
	turnobject LOCALID_ESU_LECTURE_CAMPUS_1, DIR_NORTH
	turnobject LOCALID_ESU_LECTURE_CAMPUS_2, DIR_NORTH
	turnobject LOCALID_ESU_LECTURE_CAMPUS_3, DIR_NORTH
	msgbox EarnestStateCampus_LectureHall_ARHU_Text_ClassDismissed, MSGBOX_DEFAULT
	closemessage
	return

@ After a new class: the Campus Life student in the back row waves the player over.
EarnestStateCampus_LectureHall_ARHU_EventScript_WalkToClassmate::
	special CampusLife_PeekClassDiscussion
	goto_if_eq VAR_RESULT, CAMPUS_STUDENT_COUNT, EarnestStateCampus_LectureHall_ARHU_EventScript_WalkToClassmateEnd
	copyvar VAR_0x8008, VAR_0x8004
	copyvar VAR_0x8004, VAR_RESULT
	special CampusLife_SetSpeaker
	copyvar VAR_0x8004, VAR_0x8008
	msgbox EarnestStateCampus_LectureHall_ARHU_Text_PsstOverHere, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, EarnestStateCampus_LectureHall_ARHU_Movement_ToClassmate
	waitmovement 0
	setvar VAR_0x8008, 2
	call EarnestStateCampus_LectureHall_ARHU_EventScript_CampusStudentsLookToward
EarnestStateCampus_LectureHall_ARHU_EventScript_WalkToClassmateEnd::
	return

EarnestStateCampus_LectureHall_ARHU_EventScript_ClassStudent1::
	msgbox EarnestStateCampus_LectureHall_ARHU_Text_ClassStudent1, MSGBOX_NPC
	end

EarnestStateCampus_LectureHall_ARHU_EventScript_ClassStudent2::
	msgbox EarnestStateCampus_LectureHall_ARHU_Text_ClassStudent2, MSGBOX_NPC
	end

EarnestStateCampus_LectureHall_ARHU_EventScript_ClassStudent3::
	msgbox EarnestStateCampus_LectureHall_ARHU_Text_ClassStudent3, MSGBOX_NPC
	end

EarnestStateCampus_LectureHall_ARHU_EventScript_ClassStudent4::
	msgbox EarnestStateCampus_LectureHall_ARHU_Text_ClassStudent4, MSGBOX_NPC
	end

EarnestStateCampus_LectureHall_ARHU_EventScript_CampusStudent0::
	setvar VAR_0x8004, CAMPUS_STUDENT_RESEARCHER
	goto CampusLife_EventScript_Student
	end

EarnestStateCampus_LectureHall_ARHU_EventScript_CampusStudent1::
	setvar VAR_0x8004, CAMPUS_STUDENT_JOURNALIST
	goto CampusLife_EventScript_Student
	end

EarnestStateCampus_LectureHall_ARHU_EventScript_CampusStudent2::
	setvar VAR_0x8004, CAMPUS_STUDENT_NURSE
	goto CampusLife_EventScript_Student
	end

EarnestStateCampus_LectureHall_ARHU_EventScript_CampusStudent3::
	setvar VAR_0x8004, CAMPUS_STUDENT_BATTLER
	goto CampusLife_EventScript_Student
	end

@ From beside the lectern, (4,3) or (6,3), to the front seat (3,6).
EarnestStateCampus_LectureHall_ARHU_Movement_SeatFromLeft:
	walk_down
	walk_down
	walk_down
	walk_left
	face_up
	step_end

EarnestStateCampus_LectureHall_ARHU_Movement_SeatFromRight:
	walk_right
	walk_down
	walk_down
	walk_down
	.rept 4
	walk_left
	.endr
	face_up
	step_end

EarnestStateCampus_LectureHall_ARHU_Movement_ProfessorToAisle:
	walk_slow_right
	walk_slow_right
	.rept 4
	walk_slow_down
	.endr
	face_left
	step_end

EarnestStateCampus_LectureHall_ARHU_Movement_ProfessorToLectern:
	.rept 4
	walk_up
	.endr
	walk_left
	walk_left
	face_down
	step_end

@ From the front seat (3,6) down the column-2 aisle to (2,10), beside the student at (1,10).
@ (3,10) holds another classmate now, so the old route along row 10 is blocked.
EarnestStateCampus_LectureHall_ARHU_Movement_ToClassmate:
	walk_left
	.rept 4
	walk_down
	.endr
	face_left
	step_end

EarnestStateCampus_LectureHall_ARHU_Text_GatherRound:
	.string "PROFESSOR ROWE: Eyes up, everyone.\n"
	.string "Pencils down.\p"
	.string "Anyone can memorize a chart. Today,\n"
	.string "I want you to understand it.$"

EarnestStateCampus_LectureHall_ARHU_Text_ClassDismissed:
	.string "PROFESSOR ROWE: That's all for today.\n"
	.string "Class dismissed!$"

EarnestStateCampus_LectureHall_ARHU_Text_PsstOverHere:
	.string "Psst! {PLAYER}!\n"
	.string "Over here!$"

EarnestStateCampus_LectureHall_ARHU_Text_ClassStudent1:
	.string "I sit up front so I can't fall\n"
	.string "asleep. It doesn't always work.$"

EarnestStateCampus_LectureHall_ARHU_Text_ClassStudent2:
	.string "PROFESSOR ROWE stood on his desk\n"
	.string "once to make a point about FLYING\l"
	.string "types. Best lecture ever.$"

EarnestStateCampus_LectureHall_ARHU_Text_ClassStudent3:
	.string "I've got three pages of notes and\n"
	.string "two of them are doodles.$"

EarnestStateCampus_LectureHall_ARHU_Text_ClassStudent4:
	.string "This is the only class where people\n"
	.string "actually argue about the reading.$"

EarnestStateCampus_LectureHall_ARHU_EventScript_Professor::
	goto EarnestClasses_EventScript_Professor
	end

EarnestStateCampus_LectureHall_ARHU_EventScript_Quinn::
	lock
	faceplayer
	goto_if_defeated TRAINER_EARNEST_STATE_QUINN, EarnestStateCampus_LectureHall_ARHU_EventScript_QuinnAfter
	msgbox EarnestStateCampus_LectureHall_ARHU_Text_QuinnChallenge, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, EarnestStateCampus_LectureHall_ARHU_EventScript_QuinnDeclined
	msgbox EarnestStateCampus_LectureHall_ARHU_Text_QuinnIntro, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_EARNEST_STATE_QUINN, EarnestStateCampus_LectureHall_ARHU_Text_QuinnDefeat
	goto EarnestStateCampus_LectureHall_ARHU_EventScript_QuinnAfter
	end

EarnestStateCampus_LectureHall_ARHU_EventScript_QuinnDeclined::
	msgbox EarnestStateCampus_LectureHall_ARHU_Text_QuinnDeclined, MSGBOX_DEFAULT
	release
	end

EarnestStateCampus_LectureHall_ARHU_EventScript_QuinnAfter::
	msgbox EarnestStateCampus_LectureHall_ARHU_Text_QuinnAfter, MSGBOX_DEFAULT
	release
	end

EarnestStateCampus_LectureHall_ARHU_EventScript_LinkCableStudent::
	msgbox EarnestStateCampus_LectureHall_ARHU_Text_LinkCableStudent, MSGBOX_NPC
	end

EarnestStateCampus_LectureHall_ARHU_EventScript_AbilityStudent::
	msgbox EarnestStateCampus_LectureHall_ARHU_Text_AbilityStudent, MSGBOX_NPC
	end

EarnestStateCampus_LectureHall_ARHU_EventScript_StabStudent::
	msgbox EarnestStateCampus_LectureHall_ARHU_Text_StabStudent, MSGBOX_NPC
	end

EarnestStateCampus_LectureHall_ARHU_EventScript_Blackboard::
	msgbox EarnestStateCampus_LectureHall_ARHU_Text_Blackboard, MSGBOX_SIGN
	end

EarnestStateCampus_LectureHall_ARHU_EventScript_Notebook::
	msgbox EarnestStateCampus_LectureHall_ARHU_Text_Notebook, MSGBOX_SIGN
	end

EarnestStateCampus_LectureHall_ARHU_Text_QuinnChallenge:
	.string "I'm QUINN, the teaching assistant.\n"
	.string "I grade the professor's quizzes.\p"
	.string "But theory only goes so far, right?\p"
	.string "Want a dual-type lesson in action?\n"
	.string "Let's battle!$"

EarnestStateCampus_LectureHall_ARHU_Text_QuinnIntro:
	.string "Class is in session!$"

EarnestStateCampus_LectureHall_ARHU_Text_QuinnDeclined:
	.string "Skipping class, huh?\n"
	.string "Come back when you're ready.$"

EarnestStateCampus_LectureHall_ARHU_Text_QuinnDefeat:
	.string "Ouch… I need to re-read\n"
	.string "my own notes!$"

EarnestStateCampus_LectureHall_ARHU_Text_QuinnAfter:
	.string "Dual types can cancel weaknesses\n"
	.string "out… or stack them!\p"
	.string "LOTAD is WATER and GRASS, so FIRE\n"
	.string "moves only hit it normally.\p"
	.string "NUMEL is FIRE and GROUND, so WATER\n"
	.string "moves hit it four times as hard!$"

EarnestStateCampus_LectureHall_ARHU_Text_LinkCableStudent:
	.string "My thesis is on trade evolution.\p"
	.string "KADABRA, MACHOKE, GRAVELER and\n"
	.string "HAUNTER all evolve when traded.\p"
	.string "My roommate won't trade with me,\n"
	.string "though. He thinks I'll keep his\l"
	.string "MACHAMP!$"

EarnestStateCampus_LectureHall_ARHU_Text_AbilityStudent:
	.string "Some abilities work outside of\n"
	.string "battle, too.\p"
	.string "If the first POKéMON in your party\n"
	.string "has INTIMIDATE, weaker wild\l"
	.string "POKéMON will avoid you!$"

EarnestStateCampus_LectureHall_ARHU_Text_StabStudent:
	.string "When a POKéMON uses a move that\n"
	.string "matches its own type, it gets a\l"
	.string "power boost.\p"
	.string "It's called STAB: Same-Type Attack\n"
	.string "Bonus. That's 1.5 times the damage!$"

EarnestStateCampus_LectureHall_ARHU_Text_Blackboard:
	.string "Today's lecture: TYPE MATCHUPS\p"
	.string "WATER beats FIRE. FIRE beats GRASS.\n"
	.string "GRASS beats WATER.\p"
	.string "STAB: a move that matches its\n"
	.string "user's type hits 1.5 times harder.$"

EarnestStateCampus_LectureHall_ARHU_Text_Notebook:
	.string "A student's notebook…\p"
	.string "“NATURES raise one stat by 10% and\n"
	.string "lower another by 10%.\p"
	.string "ADAMANT: more ATTACK, less SP. ATK.\n"
	.string "TIMID: more SPEED, less ATTACK.”\p"
	.string "SKITTY doodles fill the margins.$"
