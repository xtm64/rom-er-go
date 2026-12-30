EarnestStateCampus_ARHU_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, EarnestStateCampus_ARHU_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, EarnestStateCampus_ARHU_OnFrame
	.byte 0

@ Students are hidden on the quad (FLAG_TEMP_1C..1F); on the first tour they run into the player one by one.
@ PAIGE greets the player the first time they walk in from the CYCLING ROAD (east edge, x = 48).
EarnestStateCampus_ARHU_OnTransition:
	setvar VAR_0x8004, CAMPUS_LOC_NONE
	special CampusLife_SetupMapStudents
	special CampusLife_IsPaigeMet
	goto_if_eq VAR_RESULT, TRUE, EarnestStateCampus_ARHU_OnTransition_End
	getplayerxy VAR_TEMP_2, VAR_TEMP_3
	goto_if_ne VAR_TEMP_2, 48, EarnestStateCampus_ARHU_OnTransition_End
	setvar VAR_TEMP_1, 1
EarnestStateCampus_ARHU_OnTransition_End:
	end

EarnestStateCampus_ARHU_OnFrame:
	map_script_2 VAR_EARNEST_STATE_SCENE, EARNEST_SCENE_CAMPUS_TOUR, EarnestStateCampus_ARHU_EventScript_TourFromTalk
	map_script_2 VAR_TEMP_1, 1, EarnestStateCampus_ARHU_EventScript_PaigeGreeting
	.2byte 0

@ First visit: PAIGE spots the player at the east entrance and walks over.
EarnestStateCampus_ARHU_EventScript_PaigeGreeting::
	lockall
	setvar VAR_TEMP_1, 0
	special CampusLife_SetPaigeMet
	playse SE_PIN
	applymovement LOCALID_ESU_TOUR_GUIDE, Common_Movement_ExclamationMark
	waitmovement 0
	setspeaker EarnestStateCampus_ARHU_Text_SpeakerPaige
	msgbox EarnestStateCampus_ARHU_Text_PaigeHeyThere, MSGBOX_DEFAULT
	closemessage
	getplayerxy VAR_TEMP_2, VAR_TEMP_3
	call_if_eq VAR_TEMP_3, 20, EarnestStateCampus_ARHU_EventScript_PaigeApproach20
	call_if_eq VAR_TEMP_3, 21, EarnestStateCampus_ARHU_EventScript_PaigeApproach21
	call_if_eq VAR_TEMP_3, 22, EarnestStateCampus_ARHU_EventScript_PaigeApproach22
	call_if_eq VAR_TEMP_3, 23, EarnestStateCampus_ARHU_EventScript_PaigeApproach23
	call_if_eq VAR_TEMP_3, 24, EarnestStateCampus_ARHU_EventScript_PaigeApproach24
	call_if_eq VAR_TEMP_3, 25, EarnestStateCampus_ARHU_EventScript_PaigeApproach25
	turnobject LOCALID_PLAYER, DIR_WEST
	setspeaker EarnestStateCampus_ARHU_Text_SpeakerPaige
	msgbox EarnestStateCampus_ARHU_Text_TourGuide, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, EarnestStateCampus_ARHU_EventScript_GreetingDeclined
	msgbox EarnestStateCampus_ARHU_Text_FollowMe, MSGBOX_DEFAULT
	closemessage
	special CampusLife_IsTourDone
	copyvar VAR_TEMP_4, VAR_RESULT
	call_if_eq VAR_TEMP_3, 20, EarnestStateCampus_ARHU_EventScript_FirstStopEdge20
	call_if_eq VAR_TEMP_3, 21, EarnestStateCampus_ARHU_EventScript_FirstStopEdge21
	call_if_eq VAR_TEMP_3, 22, EarnestStateCampus_ARHU_EventScript_FirstStopEdge22
	call_if_eq VAR_TEMP_3, 23, EarnestStateCampus_ARHU_EventScript_FirstStopEdge23
	call_if_eq VAR_TEMP_3, 24, EarnestStateCampus_ARHU_EventScript_FirstStopEdge24
	call_if_eq VAR_TEMP_3, 25, EarnestStateCampus_ARHU_EventScript_FirstStopEdge25
	goto EarnestStateCampus_ARHU_EventScript_Tour
	end

EarnestStateCampus_ARHU_EventScript_GreetingDeclined::
	msgbox EarnestStateCampus_ARHU_Text_TourDeclined, MSGBOX_DEFAULT
	closemessage
	call_if_eq VAR_TEMP_3, 20, EarnestStateCampus_ARHU_EventScript_PaigeReturn20
	call_if_eq VAR_TEMP_3, 21, EarnestStateCampus_ARHU_EventScript_PaigeReturn21
	call_if_eq VAR_TEMP_3, 22, EarnestStateCampus_ARHU_EventScript_PaigeReturn22
	call_if_eq VAR_TEMP_3, 23, EarnestStateCampus_ARHU_EventScript_PaigeReturn23
	call_if_eq VAR_TEMP_3, 24, EarnestStateCampus_ARHU_EventScript_PaigeReturn24
	call_if_eq VAR_TEMP_3, 25, EarnestStateCampus_ARHU_EventScript_PaigeReturn25
	releaseall
	end

EarnestStateCampus_ARHU_EventScript_PaigeApproach20::
	applymovement LOCALID_ESU_TOUR_GUIDE, EarnestStateCampus_ARHU_Movement_PaigeApproach20
	waitmovement 0
	return

EarnestStateCampus_ARHU_EventScript_PaigeReturn20::
	applymovement LOCALID_ESU_TOUR_GUIDE, EarnestStateCampus_ARHU_Movement_PaigeReturn20
	waitmovement 0
	return

EarnestStateCampus_ARHU_EventScript_FirstStopEdge20::
	applymovement LOCALID_ESU_TOUR_GUIDE, EarnestStateCampus_ARHU_Movement_PaigeEdge20_ToCampusStore
	applymovement LOCALID_PLAYER, EarnestStateCampus_ARHU_Movement_PlayerEdge20_ToCampusStore
	waitmovement 0
	return

EarnestStateCampus_ARHU_EventScript_PaigeApproach21::
	applymovement LOCALID_ESU_TOUR_GUIDE, EarnestStateCampus_ARHU_Movement_PaigeApproach21
	waitmovement 0
	return

EarnestStateCampus_ARHU_EventScript_PaigeReturn21::
	applymovement LOCALID_ESU_TOUR_GUIDE, EarnestStateCampus_ARHU_Movement_PaigeReturn21
	waitmovement 0
	return

EarnestStateCampus_ARHU_EventScript_FirstStopEdge21::
	applymovement LOCALID_ESU_TOUR_GUIDE, EarnestStateCampus_ARHU_Movement_PaigeEdge21_ToCampusStore
	applymovement LOCALID_PLAYER, EarnestStateCampus_ARHU_Movement_PlayerEdge21_ToCampusStore
	waitmovement 0
	return

EarnestStateCampus_ARHU_EventScript_PaigeApproach22::
	applymovement LOCALID_ESU_TOUR_GUIDE, EarnestStateCampus_ARHU_Movement_PaigeApproach22
	waitmovement 0
	return

EarnestStateCampus_ARHU_EventScript_PaigeReturn22::
	applymovement LOCALID_ESU_TOUR_GUIDE, EarnestStateCampus_ARHU_Movement_PaigeReturn22
	waitmovement 0
	return

EarnestStateCampus_ARHU_EventScript_FirstStopEdge22::
	applymovement LOCALID_ESU_TOUR_GUIDE, EarnestStateCampus_ARHU_Movement_PaigeEdge22_ToCampusStore
	applymovement LOCALID_PLAYER, EarnestStateCampus_ARHU_Movement_PlayerEdge22_ToCampusStore
	waitmovement 0
	return

EarnestStateCampus_ARHU_EventScript_PaigeApproach23::
	applymovement LOCALID_ESU_TOUR_GUIDE, EarnestStateCampus_ARHU_Movement_PaigeApproach23
	waitmovement 0
	return

EarnestStateCampus_ARHU_EventScript_PaigeReturn23::
	applymovement LOCALID_ESU_TOUR_GUIDE, EarnestStateCampus_ARHU_Movement_PaigeReturn23
	waitmovement 0
	return

EarnestStateCampus_ARHU_EventScript_FirstStopEdge23::
	applymovement LOCALID_ESU_TOUR_GUIDE, EarnestStateCampus_ARHU_Movement_PaigeEdge23_ToCampusStore
	applymovement LOCALID_PLAYER, EarnestStateCampus_ARHU_Movement_PlayerEdge23_ToCampusStore
	waitmovement 0
	return

EarnestStateCampus_ARHU_EventScript_PaigeApproach24::
	applymovement LOCALID_ESU_TOUR_GUIDE, EarnestStateCampus_ARHU_Movement_PaigeApproach24
	waitmovement 0
	return

EarnestStateCampus_ARHU_EventScript_PaigeReturn24::
	applymovement LOCALID_ESU_TOUR_GUIDE, EarnestStateCampus_ARHU_Movement_PaigeReturn24
	waitmovement 0
	return

EarnestStateCampus_ARHU_EventScript_FirstStopEdge24::
	applymovement LOCALID_ESU_TOUR_GUIDE, EarnestStateCampus_ARHU_Movement_PaigeEdge24_ToCampusStore
	applymovement LOCALID_PLAYER, EarnestStateCampus_ARHU_Movement_PlayerEdge24_ToCampusStore
	waitmovement 0
	return

EarnestStateCampus_ARHU_EventScript_PaigeApproach25::
	applymovement LOCALID_ESU_TOUR_GUIDE, EarnestStateCampus_ARHU_Movement_PaigeApproach25
	waitmovement 0
	return

EarnestStateCampus_ARHU_EventScript_PaigeReturn25::
	applymovement LOCALID_ESU_TOUR_GUIDE, EarnestStateCampus_ARHU_Movement_PaigeReturn25
	waitmovement 0
	return

EarnestStateCampus_ARHU_EventScript_FirstStopEdge25::
	applymovement LOCALID_ESU_TOUR_GUIDE, EarnestStateCampus_ARHU_Movement_PaigeEdge25_ToCampusStore
	applymovement LOCALID_PLAYER, EarnestStateCampus_ARHU_Movement_PlayerEdge25_ToCampusStore
	waitmovement 0
	return

@ Talking to PAIGE at her post. The tour re-enters the map with the player at (38,23), just below her.
EarnestStateCampus_ARHU_EventScript_TourGuide::
	lock
	faceplayer
	setspeaker EarnestStateCampus_ARHU_Text_SpeakerPaige
	special CampusLife_IsTourDone
	goto_if_eq VAR_RESULT, TRUE, EarnestStateCampus_ARHU_EventScript_TourGuideAgain
	msgbox EarnestStateCampus_ARHU_Text_TourGuide, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, EarnestStateCampus_ARHU_EventScript_TourDeclined
	goto EarnestStateCampus_ARHU_EventScript_StartTour
	end

EarnestStateCampus_ARHU_EventScript_TourGuideAgain::
	msgbox EarnestStateCampus_ARHU_Text_TourAgain, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, EarnestStateCampus_ARHU_EventScript_TourDeclined
	goto EarnestStateCampus_ARHU_EventScript_StartTour
	end

EarnestStateCampus_ARHU_EventScript_StartTour::
	msgbox EarnestStateCampus_ARHU_Text_FollowMe, MSGBOX_DEFAULT
	closemessage
	special CampusLife_SetPaigeMet
	setvar VAR_EARNEST_STATE_SCENE, EARNEST_SCENE_CAMPUS_TOUR
	warpsilent MAP_EARNEST_STATE_CAMPUS_ARHU, 38, 23
	waitstate
	release
	end

EarnestStateCampus_ARHU_EventScript_TourDeclined::
	msgbox EarnestStateCampus_ARHU_Text_TourDeclined, MSGBOX_DEFAULT
	release
	end

EarnestStateCampus_ARHU_EventScript_TourFromTalk::
	lockall
	setvar VAR_EARNEST_STATE_SCENE, EARNEST_SCENE_NONE
	turnobject LOCALID_PLAYER, DIR_NORTH
	special CampusLife_IsTourDone
	copyvar VAR_TEMP_4, VAR_RESULT
	applymovement LOCALID_ESU_TOUR_GUIDE, EarnestStateCampus_ARHU_Movement_PaigeTalk_ToCampusStore
	applymovement LOCALID_PLAYER, EarnestStateCampus_ARHU_Movement_PlayerTalk_ToCampusStore
	waitmovement 0
	goto EarnestStateCampus_ARHU_EventScript_Tour
	end

@ The walking tour. PAIGE leads; the player follows one step behind (movements below are generated
@ from the map's collision). VAR_TEMP_4 = TRUE on repeat tours, which skip the student run-ins.
EarnestStateCampus_ARHU_EventScript_Tour::
	setspeaker EarnestStateCampus_ARHU_Text_SpeakerPaige
	msgbox EarnestStateCampus_ARHU_Text_TourCampusStore, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_ESU_TOUR_GUIDE, EarnestStateCampus_ARHU_Movement_PaigeToBattleGrounds
	applymovement LOCALID_PLAYER, EarnestStateCampus_ARHU_Movement_PlayerToBattleGrounds
	waitmovement 0
	setspeaker EarnestStateCampus_ARHU_Text_SpeakerPaige
	msgbox EarnestStateCampus_ARHU_Text_TourBattleGrounds, MSGBOX_DEFAULT
	closemessage
	call_if_eq VAR_TEMP_4, FALSE, EarnestStateCampus_ARHU_EventScript_PlaceJournalist
	applymovement LOCALID_ESU_TOUR_GUIDE, EarnestStateCampus_ARHU_Movement_PaigeToMediaCenter
	applymovement LOCALID_PLAYER, EarnestStateCampus_ARHU_Movement_PlayerToMediaCenter
	waitmovement 0
	setspeaker EarnestStateCampus_ARHU_Text_SpeakerPaige
	msgbox EarnestStateCampus_ARHU_Text_TourMediaCenter, MSGBOX_DEFAULT
	closemessage
	call_if_eq VAR_TEMP_4, FALSE, EarnestStateCampus_ARHU_EventScript_MeetJournalist
	setspeaker EarnestStateCampus_ARHU_Text_SpeakerPaige
	msgbox EarnestStateCampus_ARHU_Text_TourMediaCenter2, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_ESU_TOUR_GUIDE, EarnestStateCampus_ARHU_Movement_PaigeToLectureHall
	applymovement LOCALID_PLAYER, EarnestStateCampus_ARHU_Movement_PlayerToLectureHall
	waitmovement 0
	setspeaker EarnestStateCampus_ARHU_Text_SpeakerPaige
	msgbox EarnestStateCampus_ARHU_Text_TourLectureHall, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_ESU_TOUR_GUIDE, EarnestStateCampus_ARHU_Movement_PaigeToAdminBuilding
	applymovement LOCALID_PLAYER, EarnestStateCampus_ARHU_Movement_PlayerToAdminBuilding
	waitmovement 0
	setspeaker EarnestStateCampus_ARHU_Text_SpeakerPaige
	msgbox EarnestStateCampus_ARHU_Text_TourAdminBuilding, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_ESU_TOUR_GUIDE, EarnestStateCampus_ARHU_Movement_PaigeToLibrary
	applymovement LOCALID_PLAYER, EarnestStateCampus_ARHU_Movement_PlayerToLibrary
	waitmovement 0
	setspeaker EarnestStateCampus_ARHU_Text_SpeakerPaige
	msgbox EarnestStateCampus_ARHU_Text_TourLibrary, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_ESU_TOUR_GUIDE, EarnestStateCampus_ARHU_Movement_PaigeToDorms
	applymovement LOCALID_PLAYER, EarnestStateCampus_ARHU_Movement_PlayerToDorms
	waitmovement 0
	setspeaker EarnestStateCampus_ARHU_Text_SpeakerPaige
	msgbox EarnestStateCampus_ARHU_Text_TourDorms, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_ESU_TOUR_GUIDE, EarnestStateCampus_ARHU_Movement_PaigeToMuseum
	applymovement LOCALID_PLAYER, EarnestStateCampus_ARHU_Movement_PlayerToMuseum
	waitmovement 0
	setspeaker EarnestStateCampus_ARHU_Text_SpeakerPaige
	msgbox EarnestStateCampus_ARHU_Text_TourMuseum, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_ESU_TOUR_GUIDE, EarnestStateCampus_ARHU_Movement_PaigeToScienceCenter
	applymovement LOCALID_PLAYER, EarnestStateCampus_ARHU_Movement_PlayerToScienceCenter
	waitmovement 0
	setspeaker EarnestStateCampus_ARHU_Text_SpeakerPaige
	msgbox EarnestStateCampus_ARHU_Text_TourScienceCenter, MSGBOX_DEFAULT
	closemessage
	call_if_eq VAR_TEMP_4, FALSE, EarnestStateCampus_ARHU_EventScript_BumpResearcher
	call_if_eq VAR_TEMP_4, FALSE, EarnestStateCampus_ARHU_EventScript_PlaceBattler
	applymovement LOCALID_ESU_TOUR_GUIDE, EarnestStateCampus_ARHU_Movement_PaigeToGymnasium
	applymovement LOCALID_PLAYER, EarnestStateCampus_ARHU_Movement_PlayerToGymnasium
	waitmovement 0
	setspeaker EarnestStateCampus_ARHU_Text_SpeakerPaige
	msgbox EarnestStateCampus_ARHU_Text_TourGymnasium, MSGBOX_DEFAULT
	closemessage
	call_if_eq VAR_TEMP_4, FALSE, EarnestStateCampus_ARHU_EventScript_MeetBattler
	setspeaker EarnestStateCampus_ARHU_Text_SpeakerPaige
	msgbox EarnestStateCampus_ARHU_Text_TourGymnasium2, MSGBOX_DEFAULT
	closemessage
	call_if_eq VAR_TEMP_4, FALSE, EarnestStateCampus_ARHU_EventScript_PlaceNurse
	applymovement LOCALID_ESU_TOUR_GUIDE, EarnestStateCampus_ARHU_Movement_PaigeToGarden
	applymovement LOCALID_PLAYER, EarnestStateCampus_ARHU_Movement_PlayerToGarden
	waitmovement 0
	setspeaker EarnestStateCampus_ARHU_Text_SpeakerPaige
	msgbox EarnestStateCampus_ARHU_Text_TourGarden, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_ESU_TOUR_GUIDE, EarnestStateCampus_ARHU_Movement_PaigeToHealthCenter
	applymovement LOCALID_PLAYER, EarnestStateCampus_ARHU_Movement_PlayerToHealthCenter
	waitmovement 0
	setspeaker EarnestStateCampus_ARHU_Text_SpeakerPaige
	msgbox EarnestStateCampus_ARHU_Text_TourHealthCenter, MSGBOX_DEFAULT
	closemessage
	call_if_eq VAR_TEMP_4, FALSE, EarnestStateCampus_ARHU_EventScript_MeetNurse
	setspeaker EarnestStateCampus_ARHU_Text_SpeakerPaige
	msgbox EarnestStateCampus_ARHU_Text_TourHealthCenter2, MSGBOX_DEFAULT
	closemessage
	setspeaker EarnestStateCampus_ARHU_Text_SpeakerPaige
	msgbox EarnestStateCampus_ARHU_Text_TourSchedule, MSGBOX_DEFAULT
	msgbox EarnestStateCampus_ARHU_Text_TourGoodbye, MSGBOX_DEFAULT
	closemessage
	special CampusLife_FinishTour
	applymovement LOCALID_ESU_TOUR_GUIDE, EarnestStateCampus_ARHU_Movement_PaigeBackToPost
	waitmovement 0
	releaseall
	end

@ First tour only. The JOURNALIST, BATTLER and NURSE are placed in front of their buildings while the
@ tour is still out of sight, and PAIGE calls them over when it arrives. The RESEARCHER bursts out of
@ the SCIENCE CENTER into the player. Each student's own lines come from CampusLife_IntroLine.
EarnestStateCampus_ARHU_EventScript_PlaceJournalist::
	clearflag FLAG_TEMP_1C+CAMPUS_STUDENT_JOURNALIST
	setobjectxyperm LOCALID_ESU_TOUR_STUDENT_1, 30, 22
	addobject LOCALID_ESU_TOUR_STUDENT_1
	return

EarnestStateCampus_ARHU_EventScript_PlaceBattler::
	clearflag FLAG_TEMP_1C+CAMPUS_STUDENT_BATTLER
	setobjectxyperm LOCALID_ESU_TOUR_STUDENT_3, 29, 40
	addobject LOCALID_ESU_TOUR_STUDENT_3
	return

EarnestStateCampus_ARHU_EventScript_PlaceNurse::
	clearflag FLAG_TEMP_1C+CAMPUS_STUDENT_NURSE
	setobjectxyperm LOCALID_ESU_TOUR_STUDENT_2, 31, 29
	addobject LOCALID_ESU_TOUR_STUDENT_2
	return

EarnestStateCampus_ARHU_EventScript_MeetJournalist::
	setvar VAR_0x8004, CAMPUS_STUDENT_JOURNALIST
	special CampusLife_BufferName
	setspeaker EarnestStateCampus_ARHU_Text_SpeakerPaige
	msgbox EarnestStateCampus_ARHU_Text_PaigeCallsJournalist, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_ESU_TOUR_STUDENT_1, Common_Movement_FaceDown
	turnobject LOCALID_PLAYER, DIR_NORTH
	waitmovement 0
	special CampusLife_SetSpeaker
	special CampusLife_IntroLine
	msgbox gCampusLifeText, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_ESU_TOUR_STUDENT_1, EarnestStateCampus_ARHU_Movement_StudentRunOffMediaCenter
	waitmovement 0
	removeobject LOCALID_ESU_TOUR_STUDENT_1
	setflag FLAG_TEMP_1C+CAMPUS_STUDENT_JOURNALIST
	applymovement LOCALID_ESU_TOUR_GUIDE, Common_Movement_FacePlayer
	turnobject LOCALID_PLAYER, DIR_EAST
	waitmovement 0
	setspeaker EarnestStateCampus_ARHU_Text_SpeakerPaige
	msgbox EarnestStateCampus_ARHU_Text_PaigeAboutJournalist, MSGBOX_DEFAULT
	closemessage
	return

EarnestStateCampus_ARHU_EventScript_BumpResearcher::
	setvar VAR_0x8004, CAMPUS_STUDENT_RESEARCHER
	clearflag FLAG_TEMP_1C+CAMPUS_STUDENT_RESEARCHER
	setobjectxyperm LOCALID_ESU_TOUR_STUDENT_0, 18, 32
	addobject LOCALID_ESU_TOUR_STUDENT_0
	applymovement LOCALID_ESU_TOUR_STUDENT_0, EarnestStateCampus_ARHU_Movement_StudentBurstOut
	waitmovement 0
	playse SE_WALL_HIT
	applymovement LOCALID_PLAYER, EarnestStateCampus_ARHU_Movement_PlayerBumped
	waitmovement 0
	special CampusLife_SetSpeaker
	special CampusLife_IntroLine
	msgbox gCampusLifeText, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_ESU_TOUR_STUDENT_0, EarnestStateCampus_ARHU_Movement_StudentRunOffScienceCenter
	waitmovement 0
	removeobject LOCALID_ESU_TOUR_STUDENT_0
	setflag FLAG_TEMP_1C+CAMPUS_STUDENT_RESEARCHER
	applymovement LOCALID_ESU_TOUR_GUIDE, Common_Movement_FacePlayer
	turnobject LOCALID_PLAYER, DIR_EAST
	waitmovement 0
	setspeaker EarnestStateCampus_ARHU_Text_SpeakerPaige
	msgbox EarnestStateCampus_ARHU_Text_PaigeAboutResearcher, MSGBOX_DEFAULT
	closemessage
	return

EarnestStateCampus_ARHU_EventScript_MeetBattler::
	setvar VAR_0x8004, CAMPUS_STUDENT_BATTLER
	special CampusLife_BufferName
	setspeaker EarnestStateCampus_ARHU_Text_SpeakerPaige
	msgbox EarnestStateCampus_ARHU_Text_PaigeCallsBattler, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_ESU_TOUR_STUDENT_3, Common_Movement_FaceDown
	turnobject LOCALID_PLAYER, DIR_NORTH
	waitmovement 0
	special CampusLife_SetSpeaker
	special CampusLife_IntroLine
	msgbox gCampusLifeText, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_ESU_TOUR_STUDENT_3, EarnestStateCampus_ARHU_Movement_StudentRunOffGymnasium
	waitmovement 0
	removeobject LOCALID_ESU_TOUR_STUDENT_3
	setflag FLAG_TEMP_1C+CAMPUS_STUDENT_BATTLER
	applymovement LOCALID_ESU_TOUR_GUIDE, Common_Movement_FacePlayer
	turnobject LOCALID_PLAYER, DIR_WEST
	waitmovement 0
	setspeaker EarnestStateCampus_ARHU_Text_SpeakerPaige
	msgbox EarnestStateCampus_ARHU_Text_PaigeAboutBattler, MSGBOX_DEFAULT
	closemessage
	return

EarnestStateCampus_ARHU_EventScript_MeetNurse::
	setvar VAR_0x8004, CAMPUS_STUDENT_NURSE
	special CampusLife_BufferName
	setspeaker EarnestStateCampus_ARHU_Text_SpeakerPaige
	msgbox EarnestStateCampus_ARHU_Text_PaigeCallsNurse, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_ESU_TOUR_STUDENT_2, Common_Movement_FaceDown
	turnobject LOCALID_PLAYER, DIR_NORTH
	waitmovement 0
	special CampusLife_SetSpeaker
	special CampusLife_IntroLine
	msgbox gCampusLifeText, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_ESU_TOUR_STUDENT_2, EarnestStateCampus_ARHU_Movement_StudentRunOffHealthCenter
	waitmovement 0
	removeobject LOCALID_ESU_TOUR_STUDENT_2
	setflag FLAG_TEMP_1C+CAMPUS_STUDENT_NURSE
	applymovement LOCALID_ESU_TOUR_GUIDE, Common_Movement_FacePlayer
	turnobject LOCALID_PLAYER, DIR_EAST
	waitmovement 0
	setspeaker EarnestStateCampus_ARHU_Text_SpeakerPaige
	msgbox EarnestStateCampus_ARHU_Text_PaigeAboutNurse, MSGBOX_DEFAULT
	closemessage
	return

@ The four students only appear during their tour run-ins.
EarnestStateCampus_ARHU_EventScript_TourStudent::
	msgbox EarnestStateCampus_ARHU_Text_TourStudent, MSGBOX_NPC
	end

EarnestStateCampus_ARHU_EventScript_BattleGroundsSign::
	msgbox EarnestStateCampus_ARHU_Text_BattleGroundsSign, MSGBOX_SIGN
	end

EarnestStateCampus_ARHU_EventScript_BattlerLeft::
	msgbox EarnestStateCampus_ARHU_Text_BattlerRight, MSGBOX_NPC
	end

EarnestStateCampus_ARHU_EventScript_BattlerRight::
	msgbox EarnestStateCampus_ARHU_Text_BattlerLeft, MSGBOX_NPC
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

EarnestStateCampus_ARHU_Movement_StudentBurstOut:
	walk_fast_down
	walk_in_place_fast_down
	step_end

EarnestStateCampus_ARHU_Movement_PlayerBumped:
	face_up
	jump_in_place_up
	step_end

EarnestStateCampus_ARHU_Movement_PaigeApproach20:
	.rept 9
	walk_right
	.endr
	.rept 2
	walk_up
	.endr
	face_right
	step_end

EarnestStateCampus_ARHU_Movement_PaigeReturn20:
	.rept 2
	walk_down
	.endr
	.rept 9
	walk_left
	.endr
	face_right
	step_end

EarnestStateCampus_ARHU_Movement_PaigeApproach21:
	walk_up
	.rept 9
	walk_right
	.endr
	face_right
	step_end

EarnestStateCampus_ARHU_Movement_PaigeReturn21:
	.rept 9
	walk_left
	.endr
	walk_down
	face_right
	step_end

EarnestStateCampus_ARHU_Movement_PaigeApproach22:
	.rept 9
	walk_right
	.endr
	face_right
	step_end

EarnestStateCampus_ARHU_Movement_PaigeReturn22:
	.rept 9
	walk_left
	.endr
	face_right
	step_end

EarnestStateCampus_ARHU_Movement_PaigeApproach23:
	.rept 9
	walk_right
	.endr
	walk_down
	face_right
	step_end

EarnestStateCampus_ARHU_Movement_PaigeReturn23:
	walk_up
	.rept 9
	walk_left
	.endr
	face_right
	step_end

EarnestStateCampus_ARHU_Movement_PaigeApproach24:
	.rept 9
	walk_right
	.endr
	.rept 2
	walk_down
	.endr
	face_right
	step_end

EarnestStateCampus_ARHU_Movement_PaigeReturn24:
	.rept 2
	walk_up
	.endr
	.rept 9
	walk_left
	.endr
	face_right
	step_end

EarnestStateCampus_ARHU_Movement_PaigeApproach25:
	.rept 9
	walk_right
	.endr
	.rept 3
	walk_down
	.endr
	face_right
	step_end

EarnestStateCampus_ARHU_Movement_PaigeReturn25:
	.rept 3
	walk_up
	.endr
	.rept 9
	walk_left
	.endr
	face_right
	step_end

EarnestStateCampus_ARHU_Movement_PaigeTalk_ToCampusStore:
	.rept 2
	walk_up
	.endr
	walk_left
	face_right
	step_end

EarnestStateCampus_ARHU_Movement_PlayerTalk_ToCampusStore:
	delay_16
	.rept 3
	walk_up
	.endr
	face_left
	step_end

EarnestStateCampus_ARHU_Movement_PaigeEdge20_ToCampusStore:
	walk_down
	.rept 9
	walk_left
	.endr
	walk_up
	walk_left
	face_right
	step_end

EarnestStateCampus_ARHU_Movement_PlayerEdge20_ToCampusStore:
	delay_16
	walk_left
	walk_down
	.rept 9
	walk_left
	.endr
	walk_up
	face_left
	step_end

EarnestStateCampus_ARHU_Movement_PaigeEdge21_ToCampusStore:
	.rept 9
	walk_left
	.endr
	walk_up
	walk_left
	face_right
	step_end

EarnestStateCampus_ARHU_Movement_PlayerEdge21_ToCampusStore:
	delay_16
	.rept 10
	walk_left
	.endr
	walk_up
	face_left
	step_end

EarnestStateCampus_ARHU_Movement_PaigeEdge22_ToCampusStore:
	.rept 9
	walk_left
	.endr
	.rept 2
	walk_up
	.endr
	walk_left
	face_right
	step_end

EarnestStateCampus_ARHU_Movement_PlayerEdge22_ToCampusStore:
	delay_16
	.rept 10
	walk_left
	.endr
	.rept 2
	walk_up
	.endr
	face_left
	step_end

EarnestStateCampus_ARHU_Movement_PaigeEdge23_ToCampusStore:
	.rept 9
	walk_left
	.endr
	.rept 3
	walk_up
	.endr
	walk_left
	face_right
	step_end

EarnestStateCampus_ARHU_Movement_PlayerEdge23_ToCampusStore:
	delay_16
	.rept 10
	walk_left
	.endr
	.rept 3
	walk_up
	.endr
	face_left
	step_end

EarnestStateCampus_ARHU_Movement_PaigeEdge24_ToCampusStore:
	.rept 9
	walk_left
	.endr
	.rept 4
	walk_up
	.endr
	walk_left
	face_right
	step_end

EarnestStateCampus_ARHU_Movement_PlayerEdge24_ToCampusStore:
	delay_16
	.rept 10
	walk_left
	.endr
	.rept 4
	walk_up
	.endr
	face_left
	step_end

EarnestStateCampus_ARHU_Movement_PaigeEdge25_ToCampusStore:
	.rept 8
	walk_left
	.endr
	.rept 5
	walk_up
	.endr
	.rept 2
	walk_left
	.endr
	face_right
	step_end

EarnestStateCampus_ARHU_Movement_PlayerEdge25_ToCampusStore:
	delay_16
	.rept 9
	walk_left
	.endr
	.rept 5
	walk_up
	.endr
	walk_left
	face_left
	step_end

EarnestStateCampus_ARHU_Movement_PaigeToBattleGrounds:
	.rept 2
	walk_left
	.endr
	.rept 6
	walk_up
	.endr
	walk_left
	face_right
	step_end

EarnestStateCampus_ARHU_Movement_PlayerToBattleGrounds:
	delay_16
	.rept 3
	walk_left
	.endr
	.rept 6
	walk_up
	.endr
	face_left
	step_end

EarnestStateCampus_ARHU_Movement_PaigeToMediaCenter:
	.rept 9
	walk_down
	.endr
	.rept 4
	walk_left
	.endr
	walk_right
	face_left
	step_end

EarnestStateCampus_ARHU_Movement_PlayerToMediaCenter:
	delay_16
	walk_left
	.rept 9
	walk_down
	.endr
	.rept 4
	walk_left
	.endr
	face_right
	step_end

EarnestStateCampus_ARHU_Movement_PaigeToLectureHall:
	walk_up
	.rept 12
	walk_left
	.endr
	walk_up
	walk_left
	face_right
	step_end

EarnestStateCampus_ARHU_Movement_PlayerToLectureHall:
	delay_16
	walk_right
	walk_up
	.rept 12
	walk_left
	.endr
	walk_up
	face_left
	step_end

EarnestStateCampus_ARHU_Movement_PaigeToAdminBuilding:
	.rept 5
	walk_left
	.endr
	.rept 6
	walk_up
	.endr
	walk_right
	face_left
	step_end

EarnestStateCampus_ARHU_Movement_PlayerToAdminBuilding:
	delay_16
	.rept 6
	walk_left
	.endr
	.rept 6
	walk_up
	.endr
	face_right
	step_end

EarnestStateCampus_ARHU_Movement_PaigeToLibrary:
	.rept 14
	walk_down
	.endr
	.rept 5
	walk_left
	.endr
	walk_right
	face_left
	step_end

EarnestStateCampus_ARHU_Movement_PlayerToLibrary:
	delay_16
	walk_right
	.rept 14
	walk_down
	.endr
	.rept 5
	walk_left
	.endr
	face_right
	step_end

EarnestStateCampus_ARHU_Movement_PaigeToDorms:
	.rept 2
	walk_right
	.endr
	.rept 11
	walk_down
	.endr
	.rept 6
	walk_left
	.endr
	walk_up
	walk_left
	face_right
	step_end

EarnestStateCampus_ARHU_Movement_PlayerToDorms:
	delay_16
	.rept 3
	walk_right
	.endr
	.rept 11
	walk_down
	.endr
	.rept 6
	walk_left
	.endr
	walk_up
	face_left
	step_end

EarnestStateCampus_ARHU_Movement_PaigeToMuseum:
	.rept 2
	walk_down
	.endr
	.rept 13
	walk_right
	.endr
	walk_left
	face_right
	step_end

EarnestStateCampus_ARHU_Movement_PlayerToMuseum:
	delay_16
	walk_left
	.rept 2
	walk_down
	.endr
	.rept 13
	walk_right
	.endr
	face_left
	step_end

EarnestStateCampus_ARHU_Movement_PaigeToScienceCenter:
	.rept 3
	walk_left
	.endr
	.rept 7
	walk_up
	.endr
	.rept 5
	walk_right
	.endr
	face_left
	step_end

EarnestStateCampus_ARHU_Movement_PlayerToScienceCenter:
	delay_16
	.rept 4
	walk_left
	.endr
	.rept 7
	walk_up
	.endr
	.rept 4
	walk_right
	.endr
	face_right
	step_end

EarnestStateCampus_ARHU_Movement_PaigeToGymnasium:
	walk_down
	.rept 5
	walk_left
	.endr
	.rept 6
	walk_down
	.endr
	.rept 15
	walk_right
	.endr
	walk_left
	face_right
	step_end

EarnestStateCampus_ARHU_Movement_PlayerToGymnasium:
	delay_16
	walk_right
	walk_down
	.rept 5
	walk_left
	.endr
	.rept 6
	walk_down
	.endr
	.rept 15
	walk_right
	.endr
	face_left
	step_end

EarnestStateCampus_ARHU_Movement_PaigeToGarden:
	walk_up
	.rept 7
	walk_right
	.endr
	.rept 9
	walk_up
	.endr
	.rept 3
	walk_right
	.endr
	face_left
	step_end

EarnestStateCampus_ARHU_Movement_PlayerToGarden:
	delay_16
	walk_left
	walk_up
	.rept 7
	walk_right
	.endr
	.rept 9
	walk_up
	.endr
	.rept 2
	walk_right
	.endr
	face_right
	step_end

EarnestStateCampus_ARHU_Movement_PaigeToHealthCenter:
	walk_up
	.rept 7
	walk_left
	.endr
	walk_right
	face_left
	step_end

EarnestStateCampus_ARHU_Movement_PlayerToHealthCenter:
	delay_16
	walk_right
	walk_up
	.rept 7
	walk_left
	.endr
	face_right
	step_end

EarnestStateCampus_ARHU_Movement_StudentRunOffMediaCenter:
	.rept 5
	walk_fast_left
	.endr
	step_end

EarnestStateCampus_ARHU_Movement_StudentRunOffScienceCenter:
	.rept 5
	walk_fast_left
	.endr
	step_end

EarnestStateCampus_ARHU_Movement_StudentRunOffGymnasium:
	.rept 5
	walk_fast_right
	.endr
	step_end

EarnestStateCampus_ARHU_Movement_StudentRunOffHealthCenter:
	.rept 5
	walk_fast_left
	.endr
	step_end

EarnestStateCampus_ARHU_Movement_PaigeBackToPost:
	.rept 5
	walk_right
	.endr
	.rept 8
	walk_up
	.endr
	walk_right
	face_right
	step_end

EarnestStateCampus_ARHU_Text_TourStudent:
	.string "Nice to meet you!$"

EarnestStateCampus_ARHU_Text_SpeakerPaige:
	.string "PAIGE$"

EarnestStateCampus_ARHU_Text_PaigeHeyThere:
	.string "Hi there! Hold on, don't go\n"
	.string "anywhere!$"

EarnestStateCampus_ARHU_Text_TourGuide:
	.string "Welcome to EARNEST STATE UNIVERSITY!\n"
	.string "I'm PAIGE, a student ambassador.\p"
	.string "We're the oldest POKéMON college\n"
	.string "in the region.\p"
	.string "Is this your first time on campus?\n"
	.string "Do you want the grand tour?$"

EarnestStateCampus_ARHU_Text_FollowMe:
	.string "Wonderful! Stick with me, and keep\n"
	.string "your eyes peeled!$"

EarnestStateCampus_ARHU_Text_TourDeclined:
	.string "No problem! I'm always by the\n"
	.string "entrance if you change your mind.$"

EarnestStateCampus_ARHU_Text_TourAgain:
	.string "Back for another look?\n"
	.string "Want me to show you around again?$"

EarnestStateCampus_ARHU_Text_TourCampusStore:
	.string "First stop, the CAMPUS STORE!\p"
	.string "The business students run it, and\n"
	.string "it's stocked just like a POKé MART.$"

EarnestStateCampus_ARHU_Text_TourBattleGrounds:
	.string "These are the BATTLE GROUNDS.\p"
	.string "When students disagree, they settle\n"
	.string "it here. The POKéMON way.$"

EarnestStateCampus_ARHU_Text_TourMediaCenter:
	.string "This is the MEDIA CENTER. The\n"
	.string "campus radio station is in here,\l"
	.string "and so is the student paper…$"

EarnestStateCampus_ARHU_Text_TourMediaCenter2:
	.string "Anyway! If you hear music around\n"
	.string "campus, it's probably coming from\l"
	.string "this building.$"

EarnestStateCampus_ARHU_Text_TourLectureHall:
	.string "This is the LECTURE HALL.\n"
	.string "PROFESSOR ROWE teaches BATTLE\l"
	.string "THEORY in there.\p"
	.string "Anyone can sit in on a lecture.\n"
	.string "You'd be surprised what you pick up.$"

EarnestStateCampus_ARHU_Text_TourAdminBuilding:
	.string "This is the ADMIN BUILDING.\p"
	.string "The offices are up front, and the\n"
	.string "STUDENT UNION is inside. That's\l"
	.string "where everybody hangs out.$"

EarnestStateCampus_ARHU_Text_TourLibrary:
	.string "This is the LIBRARY.\p"
	.string "If you ever want to know something\n"
	.string "about a POKéMON, start here.$"

EarnestStateCampus_ARHU_Text_TourDorms:
	.string "And these are the EARNEST DORMS.\n"
	.string "Home sweet home for most of us.$"

EarnestStateCampus_ARHU_Text_TourMuseum:
	.string "This is the CULTURAL MUSEUM. Art,\n"
	.string "history and old POKéMON legends.\p"
	.string "The exhibits change now and then,\n"
	.string "so check back every so often.$"

EarnestStateCampus_ARHU_Text_TourScienceCenter:
	.string "And this is the SCIENCE CENTER.\n"
	.string "The researchers in there are always\l"
	.string "in a hurry…$"

EarnestStateCampus_ARHU_Text_TourGymnasium:
	.string "That's the GYMNASIUM. It's not a\n"
	.string "POKéMON LEAGUE GYM, but our varsity\l"
	.string "team practices there.$"

EarnestStateCampus_ARHU_Text_TourGymnasium2:
	.string "If you can beat our varsity team,\n"
	.string "you'll earn some serious bragging\l"
	.string "rights.$"

EarnestStateCampus_ARHU_Text_TourGarden:
	.string "This is the BOTANICAL GARDEN!\n"
	.string "Our horticulture students grow\l"
	.string "BERRIES here.\p"
	.string "Feel free to pick some.\n"
	.string "They grow back!$"

EarnestStateCampus_ARHU_Text_TourHealthCenter:
	.string "Last stop, the HEALTH CENTER!\n"
	.string "It works just like a POKéMON\l"
	.string "CENTER, and it's free for everyone.$"

EarnestStateCampus_ARHU_Text_TourHealthCenter2:
	.string "Students on the NURSE track train\n"
	.string "in there, so your POKéMON are in\l"
	.string "good hands.$"

EarnestStateCampus_ARHU_Text_PaigeCallsJournalist:
	.string "Oh! Speaking of the paper… Hey,\n"
	.string "{STR_VAR_1}! Come meet someone new!$"

EarnestStateCampus_ARHU_Text_PaigeCallsBattler:
	.string "Hey, {STR_VAR_1}! Got a second? Come\n"
	.string "meet someone new!$"

EarnestStateCampus_ARHU_Text_PaigeCallsNurse:
	.string "Oh, there's {STR_VAR_1}! Hey! Come\n"
	.string "say hi to someone new!$"

EarnestStateCampus_ARHU_Text_PaigeAboutJournalist:
	.string "Ha! {STR_VAR_1}'s always chasing a\n"
	.string "story. Usually at full speed.$"

EarnestStateCampus_ARHU_Text_PaigeAboutResearcher:
	.string "{STR_VAR_1} practically lives in that\n"
	.string "lab. Say hi sometime!$"

EarnestStateCampus_ARHU_Text_PaigeAboutBattler:
	.string "{STR_VAR_1} has been chasing a varsity\n"
	.string "spot since freshman year.$"

EarnestStateCampus_ARHU_Text_PaigeAboutNurse:
	.string "{STR_VAR_1} works more shifts than\n"
	.string "anyone in there. Sweetest person\l"
	.string "on campus.$"

EarnestStateCampus_ARHU_Text_TourSchedule:
	.string "Oh, one more thing!\p"
	.string "Students here go to class, then to\n"
	.string "their college building to study and\l"
	.string "work, and then the STUDENT UNION\l"
	.string "and the dorms.\p"
	.string "So there's usually something to do,\n"
	.string "depending on the day.$"

EarnestStateCampus_ARHU_Text_TourGoodbye:
	.string "That's the tour! Welcome to\n"
	.string "EARNEST STATE, {PLAYER}!$"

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
	.string "ADMIN BUILDING\n"
	.string "Admin Offices - STUDENT UNION$"

EarnestStateCampus_ARHU_Text_LectureHallSign:
	.string "LECTURE HALL\n"
	.string "Now in session: BATTLE THEORY 201$"

EarnestStateCampus_ARHU_Text_MediaCenterSign:
	.string "MEDIA CENTER\n"
	.string "Home of KEST 88.1 Campus Radio$"

EarnestStateCampus_ARHU_Text_CampusStoreSign:
	.string "CAMPUS STORE\n"
	.string "Student-run POKé MART$"

EarnestStateCampus_ARHU_Text_LibrarySign:
	.string "EARNEST STATE LIBRARY\n"
	.string "Quiet, please!$"

EarnestStateCampus_ARHU_Text_HealthCenterSign:
	.string "HEALTH CENTER\n"
	.string "Campus POKéMON CENTER$"

EarnestStateCampus_ARHU_Text_ScienceTowerSign:
	.string "SCIENCE CENTER\n"
	.string "Water Resources & Natural Sciences$"

EarnestStateCampus_ARHU_Text_DormSign:
	.string "EARNEST DORMS\n"
	.string "Residents and guests only$"

EarnestStateCampus_ARHU_Text_MuseumSign:
	.string "CULTURAL MUSEUM\n"
	.string "Art, history and POKéMON legends$"

EarnestStateCampus_ARHU_Text_GymnasiumSign:
	.string "GYMNASIUM\n"
	.string "Home of the Varsity Battle Team$"

EarnestStateCampus_ARHU_Text_FountainPlaque:
	.string "FOUNDERS' FOUNTAIN\n"
	.string "EARNEST STATE UNIVERSITY\p"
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
	.string "NORTH: ADMIN BUILDING, LECTURE HALL,\n"
	.string "BATTLE GROUNDS, MEDIA CENTER\p"
	.string "SOUTH: LIBRARY, SCIENCE TOWER,\n"
	.string "DORMS, MUSEUM, GYMNASIUM\p"
	.string "EAST: HEALTH CENTER, CAMPUS STORE,\n"
	.string "GARDEN, ROUTE 1 CYCLING ROAD$"
