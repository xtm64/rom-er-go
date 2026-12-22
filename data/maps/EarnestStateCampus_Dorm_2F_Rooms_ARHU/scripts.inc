EarnestStateCampus_Dorm_2F_Rooms_ARHU_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, EarnestStateCampus_Dorm_2F_Rooms_ARHU_OnTransition
	.byte 0

@ The four Campus Life students live in rooms 201-204 and are home in the evening or at night.
EarnestStateCampus_Dorm_2F_Rooms_ARHU_OnTransition:
	setvar VAR_0x8004, CAMPUS_LOC_DORM
	special CampusLife_SetupMapStudents
	end

EarnestStateCampus_Dorm_2F_Rooms_ARHU_EventScript_Student0::
	setvar VAR_0x8004, CAMPUS_STUDENT_RESEARCHER
	goto CampusLife_EventScript_Student
	end

EarnestStateCampus_Dorm_2F_Rooms_ARHU_EventScript_Student1::
	setvar VAR_0x8004, CAMPUS_STUDENT_JOURNALIST
	goto CampusLife_EventScript_Student
	end

EarnestStateCampus_Dorm_2F_Rooms_ARHU_EventScript_Student2::
	setvar VAR_0x8004, CAMPUS_STUDENT_NURSE
	goto CampusLife_EventScript_Student
	end

EarnestStateCampus_Dorm_2F_Rooms_ARHU_EventScript_Student3::
	setvar VAR_0x8004, CAMPUS_STUDENT_BATTLER
	goto CampusLife_EventScript_Student
	end

EarnestStateCampus_Dorm_2F_Rooms_ARHU_EventScript_Roommate::
	msgbox EarnestStateCampus_Dorm_2F_Rooms_ARHU_Text_Roommate, MSGBOX_NPC
	end

EarnestStateCampus_Dorm_2F_Rooms_ARHU_EventScript_Skitty::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_SKITTY, CRY_MODE_NORMAL
	msgbox EarnestStateCampus_Dorm_2F_Rooms_ARHU_Text_Skitty, MSGBOX_DEFAULT
	waitmoncry
	release
	end

EarnestStateCampus_Dorm_2F_Rooms_ARHU_EventScript_Neighbor::
	msgbox EarnestStateCampus_Dorm_2F_Rooms_ARHU_Text_Neighbor, MSGBOX_NPC
	end

EarnestStateCampus_Dorm_2F_Rooms_ARHU_EventScript_AllNighter::
	msgbox EarnestStateCampus_Dorm_2F_Rooms_ARHU_Text_AllNighter, MSGBOX_NPC
	end

EarnestStateCampus_Dorm_2F_Rooms_ARHU_EventScript_StudyBuddy::
	msgbox EarnestStateCampus_Dorm_2F_Rooms_ARHU_Text_StudyBuddy, MSGBOX_NPC
	end

EarnestStateCampus_Dorm_2F_Rooms_ARHU_EventScript_MusicMajor::
	msgbox EarnestStateCampus_Dorm_2F_Rooms_ARHU_Text_MusicMajor, MSGBOX_NPC
	end

EarnestStateCampus_Dorm_2F_Rooms_ARHU_EventScript_DormZigzagoon::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_ZIGZAGOON, CRY_MODE_NORMAL
	msgbox EarnestStateCampus_Dorm_2F_Rooms_ARHU_Text_DormZigzagoon, MSGBOX_DEFAULT
	waitmoncry
	release
	end

EarnestStateCampus_Dorm_2F_Rooms_ARHU_EventScript_Bed::
	lockall
	msgbox EarnestStateCampus_Dorm_2F_Rooms_ARHU_Text_TakeANap, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, EarnestStateCampus_Dorm_2F_Rooms_ARHU_EventScript_NoNap
	closemessage
	call Common_EventScript_OutOfCenterPartyHeal
	msgbox EarnestStateCampus_Dorm_2F_Rooms_ARHU_Text_FeelRefreshed, MSGBOX_DEFAULT
	releaseall
	end

EarnestStateCampus_Dorm_2F_Rooms_ARHU_EventScript_NoNap::
	releaseall
	end

EarnestStateCampus_Dorm_2F_Rooms_ARHU_Text_Roommate:
	.string "Oh, hey! That's my roommate's\n"
	.string "SKITTY.\p"
	.string "It chases its own tail in circles\n"
	.string "until it gets dizzy.\p"
	.string "Honestly? Kinda relatable during\n"
	.string "finals week.$"

EarnestStateCampus_Dorm_2F_Rooms_ARHU_Text_Skitty:
	.string "SKITTY: Mew!\p"
	.string "It's chasing its tail around and\n"
	.string "around… It looks dizzy.$"

EarnestStateCampus_Dorm_2F_Rooms_ARHU_Text_Neighbor:
	.string "My roommate snores like a SNORLAX,\n"
	.string "so I've been sleeping in the\l"
	.string "LIBRARY.\p"
	.string "If you're worn out, you can take a\n"
	.string "nap in the spare bed.\p"
	.string "We won't tell the RA.$"

EarnestStateCampus_Dorm_2F_Rooms_ARHU_Text_AllNighter:
	.string "Three energy drinks, two essays,\n"
	.string "one SLAKOTH on my lap.\p"
	.string "The SLAKOTH is winning.$"

EarnestStateCampus_Dorm_2F_Rooms_ARHU_Text_StudyBuddy:
	.string "We're cramming for PROFESSOR\n"
	.string "ROWE's class.\p"
	.string "He lets anyone sit in at the\n"
	.string "LECTURE HALL, you know. Even\l"
	.string "visitors.$"

EarnestStateCampus_Dorm_2F_Rooms_ARHU_Text_MusicMajor:
	.string "I'm writing a song for the\n"
	.string "Collegiate Cup.\p"
	.string "My ZIGZAGOON keeps stealing my\n"
	.string "picks, though. Little thief.$"

EarnestStateCampus_Dorm_2F_Rooms_ARHU_Text_DormZigzagoon:
	.string "ZIGZAGOON: Guguu!\p"
	.string "There's a guitar pick in its\n"
	.string "mouth.$"

EarnestStateCampus_Dorm_2F_Rooms_ARHU_Text_TakeANap:
	.string "A neatly made spare bed.\n"
	.string "Take a quick nap?$"

EarnestStateCampus_Dorm_2F_Rooms_ARHU_Text_FeelRefreshed:
	.string "{PLAYER} and the POKéMON feel\n"
	.string "refreshed!$"
