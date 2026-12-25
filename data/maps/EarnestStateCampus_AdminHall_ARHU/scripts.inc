EarnestStateCampus_AdminHall_ARHU_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, EarnestStateCampus_AdminHall_ARHU_OnTransition_CampusLife
	.byte 0

@ STUDENT CENTER (ground floor; the admin offices are upstairs on 2F).
@ Campus Life students who hang out here (see data/scripts/campus_life.inc)
EarnestStateCampus_AdminHall_ARHU_OnTransition_CampusLife:
	setvar VAR_0x8004, CAMPUS_LOC_UNION
	special CampusLife_SetupMapStudents
	end

EarnestStateCampus_AdminHall_ARHU_EventScript_CampusStudent0::
	setvar VAR_0x8004, CAMPUS_STUDENT_RESEARCHER
	goto CampusLife_EventScript_Student
	end

EarnestStateCampus_AdminHall_ARHU_EventScript_CampusStudent1::
	setvar VAR_0x8004, CAMPUS_STUDENT_JOURNALIST
	goto CampusLife_EventScript_Student
	end

EarnestStateCampus_AdminHall_ARHU_EventScript_CampusStudent2::
	setvar VAR_0x8004, CAMPUS_STUDENT_NURSE
	goto CampusLife_EventScript_Student
	end

EarnestStateCampus_AdminHall_ARHU_EventScript_CampusStudent3::
	setvar VAR_0x8004, CAMPUS_STUDENT_BATTLER
	goto CampusLife_EventScript_Student
	end

EarnestStateCampus_AdminHall_ARHU_EventScript_ActivitiesDesk::
	msgbox EarnestStateCampus_AdminHall_ARHU_Text_ActivitiesDesk, MSGBOX_NPC
	end

EarnestStateCampus_AdminHall_ARHU_EventScript_Regular::
	msgbox EarnestStateCampus_AdminHall_ARHU_Text_Regular, MSGBOX_NPC
	end

EarnestStateCampus_AdminHall_ARHU_EventScript_StudyGroup::
	msgbox EarnestStateCampus_AdminHall_ARHU_Text_StudyGroup, MSGBOX_NPC
	end

EarnestStateCampus_AdminHall_ARHU_EventScript_BulletinBoard::
	msgbox EarnestStateCampus_AdminHall_ARHU_Text_BulletinBoard, MSGBOX_SIGN
	end

EarnestStateCampus_AdminHall_ARHU_Text_ActivitiesDesk:
	.string "STUDENT ACTIVITIES! Clubs, trips,\n"
	.string "open-mic night, you name it.\p"
	.string "The admin offices are upstairs, and\n"
	.string "the café is down the east side.$"

EarnestStateCampus_AdminHall_ARHU_Text_Regular:
	.string "I have a dorm room. I just never\n"
	.string "go there. This place has snacks.$"

EarnestStateCampus_AdminHall_ARHU_Text_StudyGroup:
	.string "Study group meets here every night.\n"
	.string "Mostly we just talk about POKéMON.$"

EarnestStateCampus_AdminHall_ARHU_Text_BulletinBoard:
	.string "STUDENT CENTER BULLETIN BOARD\p"
	.string "“LOST: one ZIGZAGOON. Answers to\n"
	.string "‘Snacks.’ Probably in the quad.”\p"
	.string "“Battle Club tryouts this weekend!\n"
	.string "Meet at the BATTLE GROUNDS.”\p"
	.string "“Open mic night, Thursday.\n"
	.string "Bring your loudest POKéMON.”$"

@ ---- Café wing (east side of the student center) ----
EarnestStateCampus_AdminHall_ARHU_Cafe_EventScript_Barista::
	lock
	faceplayer
	message EarnestStateCampus_AdminHall_ARHU_Cafe_Text_BaristaWelcome
	waitmessage
	pokemart EarnestStateCampus_AdminHall_ARHU_Cafe_Pokemart_Menu
	msgbox EarnestStateCampus_AdminHall_ARHU_Cafe_Text_BaristaBye, MSGBOX_DEFAULT
	release
	end

	.align 2
EarnestStateCampus_AdminHall_ARHU_Cafe_Pokemart_Menu:
	.2byte ITEM_FRESH_WATER
	.2byte ITEM_SODA_POP
	.2byte ITEM_LEMONADE
	.2byte ITEM_MOOMOO_MILK
	pokemartlistend

EarnestStateCampus_AdminHall_ARHU_Cafe_EventScript_Cook::
	msgbox EarnestStateCampus_AdminHall_ARHU_Cafe_Text_Cook, MSGBOX_NPC
	end

EarnestStateCampus_AdminHall_ARHU_Cafe_EventScript_Patron1::
	msgbox EarnestStateCampus_AdminHall_ARHU_Cafe_Text_Patron1, MSGBOX_NPC
	end

EarnestStateCampus_AdminHall_ARHU_Cafe_EventScript_Patron2::
	msgbox EarnestStateCampus_AdminHall_ARHU_Cafe_Text_Patron2, MSGBOX_NPC
	end

EarnestStateCampus_AdminHall_ARHU_Cafe_EventScript_Patron3::
	msgbox EarnestStateCampus_AdminHall_ARHU_Cafe_Text_Patron3, MSGBOX_NPC
	end

EarnestStateCampus_AdminHall_ARHU_Cafe_Text_BaristaWelcome:
	.string "Welcome to the STUDENT CENTER café!\n"
	.string "What can I get you?$"

EarnestStateCampus_AdminHall_ARHU_Cafe_Text_BaristaBye:
	.string "Good luck on your exams!$"

EarnestStateCampus_AdminHall_ARHU_Cafe_Text_Patron1:
	.string "I've been nursing this LEMONADE for\n"
	.string "three hours. It's called studying.$"

EarnestStateCampus_AdminHall_ARHU_Cafe_Text_Patron2:
	.string "Best seat in the house. I can see\n"
	.string "everybody who walks in.$"

EarnestStateCampus_AdminHall_ARHU_Cafe_Text_Patron3:
	.string "My MOOMOO MILK, my notes, and zero\n"
	.string "plans to leave. Perfect afternoon.$"

EarnestStateCampus_AdminHall_ARHU_Cafe_Text_Cook:
	.string "The kitchen's closed till the lunch\n"
	.string "rush. Drinks are at the other end!$"
