EarnestStateCampus_ARHU_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, EarnestStateCampus_ARHU_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, EarnestStateCampus_ARHU_OnFrame
	.byte 0

@ Students only appear on the quad during the tour introduction (FLAG_TEMP_1C..1F stay set otherwise).
EarnestStateCampus_ARHU_OnTransition:
	setvar VAR_0x8004, CAMPUS_LOC_NONE
	special CampusLife_SetupMapStudents
	end

EarnestStateCampus_ARHU_OnFrame:
	map_script_2 VAR_EARNEST_STATE_SCENE, EARNEST_SCENE_CAMPUS_TOUR, EarnestStateCampus_ARHU_EventScript_Tour
	.2byte 0

@ The tour re-enters the map with the player at (38,23), just below PAIGE, then pans the camera.
EarnestStateCampus_ARHU_EventScript_TourGuide::
	lock
	faceplayer
	special CampusLife_IsTourDone
	goto_if_eq VAR_RESULT, TRUE, EarnestStateCampus_ARHU_EventScript_TourGuideAgain
	msgbox EarnestStateCampus_ARHU_Text_TourGuide, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, EarnestStateCampus_ARHU_EventScript_TourDeclined
	goto EarnestStateCampus_ARHU_EventScript_StartTour
	end

EarnestStateCampus_ARHU_EventScript_TourGuideAgain::
	msgbox EarnestStateCampus_ARHU_Text_TourSchedule, MSGBOX_DEFAULT
	msgbox EarnestStateCampus_ARHU_Text_TourAgain, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, EarnestStateCampus_ARHU_EventScript_TourDeclined
	goto EarnestStateCampus_ARHU_EventScript_StartTour
	end

EarnestStateCampus_ARHU_EventScript_StartTour::
	msgbox EarnestStateCampus_ARHU_Text_FollowMe, MSGBOX_DEFAULT
	closemessage
	setvar VAR_EARNEST_STATE_SCENE, EARNEST_SCENE_CAMPUS_TOUR
	warpsilent MAP_EARNEST_STATE_CAMPUS_ARHU, 38, 23
	waitstate
	release
	end

EarnestStateCampus_ARHU_EventScript_TourDeclined::
	msgbox EarnestStateCampus_ARHU_Text_TourDeclined, MSGBOX_DEFAULT
	release
	end

EarnestStateCampus_ARHU_EventScript_Tour::
	lockall
	setvar VAR_EARNEST_STATE_SCENE, EARNEST_SCENE_NONE
	turnobject LOCALID_PLAYER, DIR_NORTH
	msgbox EarnestStateCampus_ARHU_Text_TourStart, MSGBOX_DEFAULT
	closemessage
	special SpawnCameraObject
	applymovement LOCALID_CAMERA, EarnestStateCampus_ARHU_Movement_ToHealthCenter
	waitmovement 0
	msgbox EarnestStateCampus_ARHU_Text_TourHealthCenter, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_CAMERA, EarnestStateCampus_ARHU_Movement_ToGymnasium
	waitmovement 0
	msgbox EarnestStateCampus_ARHU_Text_TourGymnasium, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_CAMERA, EarnestStateCampus_ARHU_Movement_ToMuseum
	waitmovement 0
	msgbox EarnestStateCampus_ARHU_Text_TourMuseum, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_CAMERA, EarnestStateCampus_ARHU_Movement_ToDorm
	waitmovement 0
	msgbox EarnestStateCampus_ARHU_Text_TourDorm, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_CAMERA, EarnestStateCampus_ARHU_Movement_ToLibrary
	waitmovement 0
	msgbox EarnestStateCampus_ARHU_Text_TourLibrary, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_CAMERA, EarnestStateCampus_ARHU_Movement_ToScienceTower
	waitmovement 0
	msgbox EarnestStateCampus_ARHU_Text_TourScienceTower, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_CAMERA, EarnestStateCampus_ARHU_Movement_ToLectureHall
	waitmovement 0
	msgbox EarnestStateCampus_ARHU_Text_TourLectureHall, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_CAMERA, EarnestStateCampus_ARHU_Movement_ToNewsomHall
	waitmovement 0
	msgbox EarnestStateCampus_ARHU_Text_TourNewsomHall, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_CAMERA, EarnestStateCampus_ARHU_Movement_ToMediaCenter
	waitmovement 0
	msgbox EarnestStateCampus_ARHU_Text_TourMediaCenter, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_CAMERA, EarnestStateCampus_ARHU_Movement_ToBattleGrounds
	waitmovement 0
	msgbox EarnestStateCampus_ARHU_Text_TourBattleGrounds, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_CAMERA, EarnestStateCampus_ARHU_Movement_ToCampusStore
	waitmovement 0
	msgbox EarnestStateCampus_ARHU_Text_TourCampusStore, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_CAMERA, EarnestStateCampus_ARHU_Movement_ToGarden
	waitmovement 0
	msgbox EarnestStateCampus_ARHU_Text_TourGarden, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_CAMERA, EarnestStateCampus_ARHU_Movement_BackToPlayer
	waitmovement 0
	special RemoveCameraObject
	special CampusLife_IsTourDone
	goto_if_eq VAR_RESULT, TRUE, EarnestStateCampus_ARHU_EventScript_TourEnd
	call EarnestStateCampus_ARHU_EventScript_MeetStudents
EarnestStateCampus_ARHU_EventScript_TourEnd::
	msgbox EarnestStateCampus_ARHU_Text_TourSchedule, MSGBOX_DEFAULT
	msgbox EarnestStateCampus_ARHU_Text_TourGoodbye, MSGBOX_DEFAULT
	releaseall
	end

@ First tour only: the four Campus Life students introduce themselves, then head off to class.
EarnestStateCampus_ARHU_EventScript_MeetStudents::
	msgbox EarnestStateCampus_ARHU_Text_HereComeStudents, MSGBOX_DEFAULT
	closemessage
	clearflag FLAG_TEMP_1C
	clearflag FLAG_TEMP_1D
	clearflag FLAG_TEMP_1E
	clearflag FLAG_TEMP_1F
	addobject LOCALID_ESU_TOUR_STUDENT_0
	addobject LOCALID_ESU_TOUR_STUDENT_1
	addobject LOCALID_ESU_TOUR_STUDENT_2
	addobject LOCALID_ESU_TOUR_STUDENT_3
	turnobject LOCALID_PLAYER, DIR_SOUTH
	setvar VAR_0x8004, CAMPUS_STUDENT_RESEARCHER
	special CampusLife_IntroLine
	msgbox gCampusLifeText, MSGBOX_DEFAULT
	setvar VAR_0x8004, CAMPUS_STUDENT_JOURNALIST
	special CampusLife_IntroLine
	msgbox gCampusLifeText, MSGBOX_DEFAULT
	setvar VAR_0x8004, CAMPUS_STUDENT_NURSE
	special CampusLife_IntroLine
	msgbox gCampusLifeText, MSGBOX_DEFAULT
	setvar VAR_0x8004, CAMPUS_STUDENT_BATTLER
	special CampusLife_IntroLine
	msgbox gCampusLifeText, MSGBOX_DEFAULT
	msgbox EarnestStateCampus_ARHU_Text_StudentsLeave, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_ESU_TOUR_STUDENT_0, EarnestStateCampus_ARHU_Movement_StudentLeave
	applymovement LOCALID_ESU_TOUR_STUDENT_1, EarnestStateCampus_ARHU_Movement_StudentLeave
	applymovement LOCALID_ESU_TOUR_STUDENT_2, EarnestStateCampus_ARHU_Movement_StudentLeave
	applymovement LOCALID_ESU_TOUR_STUDENT_3, EarnestStateCampus_ARHU_Movement_StudentLeave
	waitmovement 0
	removeobject LOCALID_ESU_TOUR_STUDENT_0
	removeobject LOCALID_ESU_TOUR_STUDENT_1
	removeobject LOCALID_ESU_TOUR_STUDENT_2
	removeobject LOCALID_ESU_TOUR_STUDENT_3
	setflag FLAG_TEMP_1C
	setflag FLAG_TEMP_1D
	setflag FLAG_TEMP_1E
	setflag FLAG_TEMP_1F
	special CampusLife_FinishTour
	turnobject LOCALID_PLAYER, DIR_NORTH
	return

EarnestStateCampus_ARHU_EventScript_TourStudent::
	msgbox EarnestStateCampus_ARHU_Text_TourStudent, MSGBOX_NPC
	end

EarnestStateCampus_ARHU_EventScript_BattleGroundsSign::
	msgbox EarnestStateCampus_ARHU_Text_BattleGroundsSign, MSGBOX_SIGN
	end

EarnestStateCampus_ARHU_EventScript_BattlerLeft::
	msgbox EarnestStateCampus_ARHU_Text_BattlerLeft, MSGBOX_NPC
	end

EarnestStateCampus_ARHU_EventScript_BattlerRight::
	msgbox EarnestStateCampus_ARHU_Text_BattlerRight, MSGBOX_NPC
	end

EarnestStateCampus_ARHU_EventScript_Referee::
	msgbox EarnestStateCampus_ARHU_Text_Referee, MSGBOX_NPC
	end

EarnestStateCampus_ARHU_EventScript_Spectator::
	msgbox EarnestStateCampus_ARHU_Text_Spectator, MSGBOX_NPC
	end

EarnestStateCampus_ARHU_EventScript_SmokeBreak::
	msgbox EarnestStateCampus_ARHU_Text_SmokeBreak, MSGBOX_NPC
	end

@ Camera route from (38,23): PC (31,27), gym (29,38), museum (18,38), dorm (6,37), library (9,29),
@ science tower (18,33), lecture hall (19,21), Newsom Hall (12,15), media center (30,22),
@ battle grounds (34,10), mart (38,19), garden (38,31), then back to (38,23).
EarnestStateCampus_ARHU_Movement_ToHealthCenter:
	.rept 7
	walk_fast_left
	.endr
	.rept 4
	walk_fast_down
	.endr
	step_end

EarnestStateCampus_ARHU_Movement_ToGymnasium:
	.rept 11
	walk_fast_down
	.endr
	.rept 2
	walk_fast_left
	.endr
	step_end

EarnestStateCampus_ARHU_Movement_ToMuseum:
	.rept 11
	walk_fast_left
	.endr
	step_end

EarnestStateCampus_ARHU_Movement_ToDorm:
	.rept 12
	walk_fast_left
	.endr
	walk_fast_up
	step_end

EarnestStateCampus_ARHU_Movement_ToLibrary:
	.rept 8
	walk_fast_up
	.endr
	.rept 3
	walk_fast_right
	.endr
	step_end

EarnestStateCampus_ARHU_Movement_ToScienceTower:
	.rept 9
	walk_fast_right
	.endr
	.rept 4
	walk_fast_down
	.endr
	step_end

EarnestStateCampus_ARHU_Movement_ToLectureHall:
	.rept 12
	walk_fast_up
	.endr
	walk_fast_right
	step_end

EarnestStateCampus_ARHU_Movement_ToNewsomHall:
	.rept 6
	walk_fast_up
	.endr
	.rept 7
	walk_fast_left
	.endr
	step_end

EarnestStateCampus_ARHU_Movement_ToMediaCenter:
	.rept 18
	walk_fast_right
	.endr
	.rept 7
	walk_fast_down
	.endr
	step_end

EarnestStateCampus_ARHU_Movement_ToBattleGrounds:
	.rept 4
	walk_fast_right
	.endr
	.rept 12
	walk_fast_up
	.endr
	step_end

EarnestStateCampus_ARHU_Movement_ToCampusStore:
	.rept 4
	walk_fast_right
	.endr
	.rept 9
	walk_fast_down
	.endr
	step_end

EarnestStateCampus_ARHU_Movement_ToGarden:
	.rept 12
	walk_fast_down
	.endr
	step_end

EarnestStateCampus_ARHU_Movement_BackToPlayer:
	.rept 8
	walk_fast_up
	.endr
	step_end

EarnestStateCampus_ARHU_Movement_StudentLeave:
	walk_down
	walk_down
	walk_down
	walk_down
	step_end

EarnestStateCampus_ARHU_Text_FollowMe:
	.string "Wonderful! Stick with me, and\n"
	.string "keep your eyes peeled!$"

EarnestStateCampus_ARHU_Text_TourDeclined:
	.string "No problem! I'm always right here\n"
	.string "by the entrance if you change your\l"
	.string "mind.$"

EarnestStateCampus_ARHU_Text_TourAgain:
	.string "Want me to show you around again?$"

EarnestStateCampus_ARHU_Text_TourStart:
	.string "PAIGE: Okay! Let's start the grand\n"
	.string "tour of EARNEST STATE!$"

EarnestStateCampus_ARHU_Text_TourHealthCenter:
	.string "That's the LACKEY-LEE HEALTH\n"
	.string "CENTER. It's our campus POKéMON\l"
	.string "CENTER, free for everyone.\p"
	.string "Students on the NURSE track train\n"
	.string "there on their shifts.$"

EarnestStateCampus_ARHU_Text_TourGymnasium:
	.string "WALKER GYMNASIUM! It's NOT an\n"
	.string "official POKéMON LEAGUE GYM.\p"
	.string "The Varsity Battle Team practices\n"
	.string "there. Beat their four-battle\l"
	.string "gauntlet and you'll earn some\l"
	.string "serious bragging rights.\p"
	.string "BATTLER track students train there\n"
	.string "too.$"

EarnestStateCampus_ARHU_Text_TourMuseum:
	.string "The ROBESON CULTURAL MUSEUM.\p"
	.string "Every time you win a GYM badge,\n"
	.string "a new exhibit goes up. Come back\l"
	.string "and see!$"

EarnestStateCampus_ARHU_Text_TourDorm:
	.string "JOHNS HALL, the dorms. Students\n"
	.string "live upstairs.\p"
	.string "There's a spare bed if you ever\n"
	.string "need a nap. Just don't tell the RA!$"

EarnestStateCampus_ARHU_Text_TourLibrary:
	.string "The HALLIE Q. BROWN LIBRARY.\n"
	.string "A hundred years of field notes!$"

EarnestStateCampus_ARHU_Text_TourScienceTower:
	.string "McLIN SCIENCE TOWER, home of the\n"
	.string "RESEARCHER track.$"

EarnestStateCampus_ARHU_Text_TourLectureHall:
	.string "WESLEY HALL. PROFESSOR ROWE teaches\n"
	.string "BATTLE THEORY there.\p"
	.string "Anyone can sit in! A new class opens\n"
	.string "for every badge you earn, and there's\l"
	.string "a MIDTERM and a FINAL.\p"
	.string "You can retake any class later, too.\n"
	.string "Great for brushing up!$"

EarnestStateCampus_ARHU_Text_TourNewsomHall:
	.string "NEWSOM HALL. Admin offices, and the\n"
	.string "STUDENT UNION.\p"
	.string "Everybody hangs out there in the\n"
	.string "afternoon and evening.$"

EarnestStateCampus_ARHU_Text_TourMediaCenter:
	.string "The MASS COMMUNICATIONS CENTER,\n"
	.string "home of KEST 88.1 campus radio and\l"
	.string "the JOURNALIST track.$"

EarnestStateCampus_ARHU_Text_TourBattleGrounds:
	.string "The BATTLE GROUNDS! When students\n"
	.string "disagree, they settle it here.\l"
	.string "The POKéMON way.$"

EarnestStateCampus_ARHU_Text_TourCampusStore:
	.string "The business students run the\n"
	.string "CAMPUS STORE. It's a real POKé MART!$"

EarnestStateCampus_ARHU_Text_TourGarden:
	.string "And the SEED TO BLOOM BOTANICAL\n"
	.string "GARDEN! Our horticulture students\l"
	.string "grow BERRIES there.\p"
	.string "Feel free to pick some. They grow\n"
	.string "back!$"

EarnestStateCampus_ARHU_Text_HereComeStudents:
	.string "PAIGE: Oh, perfect timing! Some of\n"
	.string "my favorite students are coming.\p"
	.string "Hey, everyone! Come say hi to our\n"
	.string "visitor!$"

EarnestStateCampus_ARHU_Text_StudentsLeave:
	.string "PAIGE: They're all in different\n"
	.string "programs, but they're inseparable.\p"
	.string "Go find them sometime! They'd love\n"
	.string "the company.$"

EarnestStateCampus_ARHU_Text_TourSchedule:
	.string "PAIGE: Tip! Students keep a\n"
	.string "schedule.\p"
	.string "Mornings, they're in their\n"
	.string "department buildings.\p"
	.string "Afternoons and evenings, a lot of\n"
	.string "them hang out at the STUDENT UNION\l"
	.string "in NEWSOM HALL.\p"
	.string "At night, they're back in the dorms.$"

EarnestStateCampus_ARHU_Text_TourGoodbye:
	.string "That's the tour! Welcome to\n"
	.string "EARNEST STATE, {PLAYER}!$"

EarnestStateCampus_ARHU_Text_TourStudent:
	.string "Nice to meet you!$"

EarnestStateCampus_ARHU_Text_BattleGroundsSign:
	.string "EARNEST STATE BATTLE GROUNDS\n"
	.string "Settle it on the field!$"

EarnestStateCampus_ARHU_Text_BattlerLeft:
	.string "This is a grudge match! He said\n"
	.string "my MARILL looks like a dumpling.\p"
	.string "…It does. But he can't SAY that!$"

EarnestStateCampus_ARHU_Text_BattlerRight:
	.string "We're arguing about whether WATER\n"
	.string "or GRASS is the best starter type.\p"
	.string "Loser buys dinner at the union.$"

EarnestStateCampus_ARHU_Text_Referee:
	.string "I'm refereeing for the Battle Club.\p"
	.string "Rule one on the BATTLE GROUNDS:\n"
	.string "shake hands when it's over.\p"
	.string "Rule two: no SELFDESTRUCT near the\n"
	.string "flower beds. Ever again.$"

EarnestStateCampus_ARHU_Text_Spectator:
	.string "I come out here between classes to\n"
	.string "watch. It's better than TV!$"

EarnestStateCampus_ARHU_Text_SmokeBreak:
	.string "Cough, cough… Don't look at me\n"
	.string "like that. It's a smoke break.\p"
	.string "Finals week does things to a\n"
	.string "person.\p"
	.string "Duuude. Did you know you can get\n"
	.string "crazy smoke out of a WEEZING?\p"
	.string "If the HEALTH CENTER asks, you\n"
	.string "never saw me back here.$"



EarnestStateCampus_ARHU_EventScript_Zigzagoon::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_ZIGZAGOON, CRY_MODE_NORMAL
	msgbox EarnestStateCampus_ARHU_Text_Zigzagoon, MSGBOX_DEFAULT
	waitmoncry
	release
	end

EarnestStateCampus_ARHU_EventScript_FountainStudent::
	msgbox EarnestStateCampus_ARHU_Text_FountainStudent, MSGBOX_NPC
	end

EarnestStateCampus_ARHU_EventScript_Jogger::
	msgbox EarnestStateCampus_ARHU_Text_Jogger, MSGBOX_NPC
	end

EarnestStateCampus_ARHU_EventScript_StudyingStudent::
	msgbox EarnestStateCampus_ARHU_Text_StudyingStudent, MSGBOX_NPC
	end

EarnestStateCampus_ARHU_EventScript_Botanist::
	msgbox EarnestStateCampus_ARHU_Text_Botanist, MSGBOX_NPC
	end

EarnestStateCampus_ARHU_EventScript_ProfessorEmeritus::
	msgbox EarnestStateCampus_ARHU_Text_ProfessorEmeritus, MSGBOX_NPC
	end

EarnestStateCampus_ARHU_EventScript_HexManiac::
	msgbox EarnestStateCampus_ARHU_Text_HexManiac, MSGBOX_NPC
	end

EarnestStateCampus_ARHU_EventScript_AdminHallSign::
	msgbox EarnestStateCampus_ARHU_Text_AdminHallSign, MSGBOX_SIGN
	end

EarnestStateCampus_ARHU_EventScript_LectureHallSign::
	msgbox EarnestStateCampus_ARHU_Text_LectureHallSign, MSGBOX_SIGN
	end

EarnestStateCampus_ARHU_EventScript_MediaCenterSign::
	msgbox EarnestStateCampus_ARHU_Text_MediaCenterSign, MSGBOX_SIGN
	end

EarnestStateCampus_ARHU_EventScript_CampusStoreSign::
	msgbox EarnestStateCampus_ARHU_Text_CampusStoreSign, MSGBOX_SIGN
	end

EarnestStateCampus_ARHU_EventScript_LibrarySign::
	msgbox EarnestStateCampus_ARHU_Text_LibrarySign, MSGBOX_SIGN
	end

EarnestStateCampus_ARHU_EventScript_HealthCenterSign::
	msgbox EarnestStateCampus_ARHU_Text_HealthCenterSign, MSGBOX_SIGN
	end

EarnestStateCampus_ARHU_EventScript_ScienceTowerSign::
	msgbox EarnestStateCampus_ARHU_Text_ScienceTowerSign, MSGBOX_SIGN
	end

EarnestStateCampus_ARHU_EventScript_DormSign::
	msgbox EarnestStateCampus_ARHU_Text_DormSign, MSGBOX_SIGN
	end

EarnestStateCampus_ARHU_EventScript_MuseumSign::
	msgbox EarnestStateCampus_ARHU_Text_MuseumSign, MSGBOX_SIGN
	end

EarnestStateCampus_ARHU_EventScript_GymnasiumSign::
	msgbox EarnestStateCampus_ARHU_Text_GymnasiumSign, MSGBOX_SIGN
	end

EarnestStateCampus_ARHU_EventScript_FountainPlaque::
	msgbox EarnestStateCampus_ARHU_Text_FountainPlaque, MSGBOX_SIGN
	end

EarnestStateCampus_ARHU_EventScript_SteamPlantSign::
	msgbox EarnestStateCampus_ARHU_Text_SteamPlantSign, MSGBOX_SIGN
	end

EarnestStateCampus_ARHU_EventScript_GardenSign::
	msgbox EarnestStateCampus_ARHU_Text_GardenSign, MSGBOX_SIGN
	end

EarnestStateCampus_ARHU_Text_TourGuide:
	.string "Welcome to EARNEST STATE UNIVERSITY!\n"
	.string "I'm PAIGE, a student ambassador.\p"
	.string "Founded in 1887, we're the oldest\n"
	.string "POK?MON college in the region.\p"
	.string "First time on campus? Want the\n"
	.string "grand tour?$"

EarnestStateCampus_ARHU_Text_Zigzagoon:
	.string "ZIGZAGOON: Guguu!\p"
	.string "It's the unofficial campus mascot.\n"
	.string "It zigzags across the quad sniffing\l"
	.string "out anything the students dropped.$"

EarnestStateCampus_ARHU_Text_FountainStudent:
	.string "They say if you toss a coin in the\n"
	.string "fountain before finals, JIRACHI\l"
	.string "wakes up and grants you an A.\p"
	.string "Then again, JIRACHI only wakes for\n"
	.string "one week every thousand years…\p"
	.string "My odds aren't great.$"

EarnestStateCampus_ARHU_Text_Jogger:
	.string "Half the SAFARI class jogs this\n"
	.string "campus now. Forty-three partners,\l"
	.string "and all of them need conditioning.\p"
	.string "The SAFARI will test your stamina\n"
	.string "as much as your POKéMON's.$"

EarnestStateCampus_ARHU_Text_StudyingStudent:
	.string "Shh… Cramming for my Type Theory\n"
	.string "midterm.\p"
	.string "FIRE beats GRASS, GRASS beats\n"
	.string "WATER, WATER beats FIRE…\p"
	.string "And DRAGON beats… DRAGON?\p"
	.string "Wait, that's right! DRAGON moves\n"
	.string "are super effective on DRAGONS!$"

EarnestStateCampus_ARHU_Text_Botanist:
	.string "Welcome to the SEED TO BLOOM\n"
	.string "BOTANICAL GARDEN.\p"
	.string "Our horticulture students grow\n"
	.string "BERRIES and rare herbs here.\p"
	.string "Did you know ODDISH bury their\n"
	.string "faces in the soil during the day?\p"
	.string "At night they wander around,\n"
	.string "scattering seeds everywhere.\p"
	.string "Look closely between the flower\n"
	.string "beds. You never know what's grown.$"

EarnestStateCampus_ARHU_Text_ProfessorEmeritus:
	.string "I taught at EARNEST STATE for\n"
	.string "forty years.\p"
	.string "Back then, there were no POKéDEXES.\n"
	.string "We sketched every POKéMON by hand\l"
	.string "in our field journals.\p"
	.string "The LIBRARY still has my old notes.\n"
	.string "Give them a read, young one.$"

EarnestStateCampus_ARHU_Text_HexManiac:
	.string "That brick building is the old\n"
	.string "STEAM PLANT…\p"
	.string "Students say a DUSKULL drifts\n"
	.string "through its walls at night.\p"
	.string "DUSKULL can pass through any wall,\n"
	.string "no matter how thick…\p"
	.string "And once it picks a target, it\n"
	.string "follows them until dawn.\p"
	.string "Hehehe… Sweet dreams.$"

EarnestStateCampus_ARHU_Text_AdminHallSign:
	.string "NEWSOM HALL\n"
	.string "Admin Offices - STUDENT UNION$"

EarnestStateCampus_ARHU_Text_LectureHallSign:
	.string "WESLEY ARTS & SCIENCE HALL\n"
	.string "Now in session: BATTLE THEORY 201$"

EarnestStateCampus_ARHU_Text_MediaCenterSign:
	.string "MASS COMMUNICATIONS CENTER\n"
	.string "Home of KEST 88.1 Campus Radio$"

EarnestStateCampus_ARHU_Text_CampusStoreSign:
	.string "SMITH COLLEGE OF BUSINESS\n"
	.string "Student-run CAMPUS STORE (POK? MART)$"

EarnestStateCampus_ARHU_Text_LibrarySign:
	.string "HALLIE Q. BROWN MEMORIAL LIBRARY\n"
	.string "Quiet, please!$"

EarnestStateCampus_ARHU_Text_HealthCenterSign:
	.string "LACKEY-LEE HEALTH CENTER\n"
	.string "Campus POK?MON CENTER$"

EarnestStateCampus_ARHU_Text_ScienceTowerSign:
	.string "McLIN SCIENCE TOWER\n"
	.string "Water Resources & Natural Sciences$"

EarnestStateCampus_ARHU_Text_DormSign:
	.string "JOHNS LIVING-LEARNING CENTER\n"
	.string "Residents and guests only$"

EarnestStateCampus_ARHU_Text_MuseumSign:
	.string "ROBESON CULTURAL MUSEUM\n"
	.string "Art, history and POKéMON legends$"

EarnestStateCampus_ARHU_Text_GymnasiumSign:
	.string "WALKER GYMNASIUM\n"
	.string "Varsity Battle Team practice gym\p"
	.string "NOT an official POK?MON LEAGUE GYM.\n"
	.string "No badges awarded.$"

EarnestStateCampus_ARHU_Text_FountainPlaque:
	.string "FOUNDERS' FOUNTAIN\n"
	.string "EARNEST STATE UNIVERSITY, est. 1887\p"
	.string "“Learn by battling.\n"
	.string "Battle by learning.”$"

EarnestStateCampus_ARHU_Text_SteamPlantSign:
	.string "CAMPUS STEAM PLANT\n"
	.string "Authorized personnel only.$"

EarnestStateCampus_ARHU_Text_GardenSign:
	.string "SEED TO BLOOM BOTANICAL GARDEN\p"
	.string "Berries grow back after picking.\n"
	.string "Please share with fellow students!$"

EarnestStateCampus_ARHU_EventScript_DirectionsSign::
	msgbox EarnestStateCampus_ARHU_Text_Directions, MSGBOX_SIGN
	end

EarnestStateCampus_ARHU_Text_Directions:
	.string "EARNEST STATE UNIVERSITY\n"
	.string "CAMPUS DIRECTORY\p"
	.string "NORTH: NEWSOM HALL, WESLEY HALL,\n"
	.string "BATTLE GROUNDS, MEDIA CENTER\p"
	.string "SOUTH: LIBRARY, SCIENCE TOWER,\n"
	.string "DORMS, MUSEUM, WALKER GYMNASIUM\p"
	.string "EAST: HEALTH CENTER, CAMPUS STORE,\n"
	.string "GARDEN, ROUTE 1 CYCLING ROAD$"
