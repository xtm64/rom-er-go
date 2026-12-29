@ Earnest State lecture classes (Wesley Arts & Science Hall, PROFESSOR ROWE).
@ Class N (1-8) opens once the player has N-1 badges. Each class is a short lecture, then three questions,
@ each followed by an explanation. Two right answers pass. Passed classes can be retaken any time as review.
@ The midterm (classes 1-4) and final (classes 1-8) give one-time rewards.
@ Scratch vars: VAR_0x8004 class id, VAR_0x8006 score, VAR_0x8009 already passed before this sitting.

	.macro earnest_question question:req, a:req, b:req, c:req, correct:req, explain:req
	msgbox \question, MSGBOX_DEFAULT
	dynmultipush \a, (\correct == 0)
	dynmultipush \b, (\correct == 1)
	dynmultipush \c, (\correct == 2)
	dynmultistack 0, 0, TRUE, 3, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	call EarnestClasses_EventScript_Grade
	msgbox \explain, MSGBOX_DEFAULT
	.endm

	.macro earnest_push_class id:req, label:req, labeldone:req
	goto_if_lt VAR_0x800A, \id, EarnestClasses_EventScript_PushExams
	setvar VAR_0x8004, \id
	special EarnestClasses_IsPassed
	call_if_eq VAR_RESULT, FALSE, EarnestClasses_EventScript_Push_\label
	call_if_eq VAR_RESULT, TRUE, EarnestClasses_EventScript_Push_\labeldone
	.endm

EarnestClasses_EventScript_Professor::
	lock
	faceplayer
	msgbox EarnestClasses_Text_Welcome, MSGBOX_DEFAULT
	special EarnestClasses_GetBadgeCount
	copyvar VAR_0x800A, VAR_RESULT
	earnest_push_class EARNEST_CLASS_TYPES, Types, TypesDone
	earnest_push_class EARNEST_CLASS_STATUS, Status, StatusDone
	earnest_push_class EARNEST_CLASS_ABILITIES, Abilities, AbilitiesDone
	earnest_push_class EARNEST_CLASS_STATS, Stats, StatsDone
	earnest_push_class EARNEST_CLASS_WEATHER, Weather, WeatherDone
	earnest_push_class EARNEST_CLASS_ITEMS, Items, ItemsDone
	earnest_push_class EARNEST_CLASS_SPEED, Speed, SpeedDone
	earnest_push_class EARNEST_CLASS_DOUBLES, Doubles, DoublesDone
EarnestClasses_EventScript_PushExams::
	setvar VAR_0x8004, EARNEST_EXAM_MIDTERM
	special EarnestClasses_IsExamReady
	call_if_eq VAR_RESULT, TRUE, EarnestClasses_EventScript_Push_Midterm
	setvar VAR_0x8004, EARNEST_EXAM_FINAL
	special EarnestClasses_IsExamReady
	call_if_eq VAR_RESULT, TRUE, EarnestClasses_EventScript_Push_Final
	dynmultipush EarnestClasses_Text_MenuNotNow, 127
	dynmultistack 0, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	switch VAR_RESULT
	case EARNEST_CLASS_STATUS, EarnestClasses_EventScript_ClassStatus
	case EARNEST_CLASS_TYPES, EarnestClasses_EventScript_ClassTypes
	case EARNEST_CLASS_ABILITIES, EarnestClasses_EventScript_ClassAbilities
	case EARNEST_CLASS_STATS, EarnestClasses_EventScript_ClassStats
	case EARNEST_CLASS_WEATHER, EarnestClasses_EventScript_ClassWeather
	case EARNEST_CLASS_ITEMS, EarnestClasses_EventScript_ClassItems
	case EARNEST_CLASS_SPEED, EarnestClasses_EventScript_ClassSpeed
	case EARNEST_CLASS_DOUBLES, EarnestClasses_EventScript_ClassDoubles
	case EARNEST_EXAM_MIDTERM, EarnestClasses_EventScript_Midterm
	case EARNEST_EXAM_FINAL, EarnestClasses_EventScript_Final
	msgbox EarnestClasses_Text_ComeBack, MSGBOX_DEFAULT
	release
	end

EarnestClasses_EventScript_Push_Status::
	dynmultipush EarnestClasses_Text_MenuStatus, EARNEST_CLASS_STATUS
	return
EarnestClasses_EventScript_Push_StatusDone::
	dynmultipush EarnestClasses_Text_MenuStatusDone, EARNEST_CLASS_STATUS
	return
EarnestClasses_EventScript_Push_Types::
	dynmultipush EarnestClasses_Text_MenuTypes, EARNEST_CLASS_TYPES
	return
EarnestClasses_EventScript_Push_TypesDone::
	dynmultipush EarnestClasses_Text_MenuTypesDone, EARNEST_CLASS_TYPES
	return
EarnestClasses_EventScript_Push_Abilities::
	dynmultipush EarnestClasses_Text_MenuAbilities, EARNEST_CLASS_ABILITIES
	return
EarnestClasses_EventScript_Push_AbilitiesDone::
	dynmultipush EarnestClasses_Text_MenuAbilitiesDone, EARNEST_CLASS_ABILITIES
	return
EarnestClasses_EventScript_Push_Stats::
	dynmultipush EarnestClasses_Text_MenuStats, EARNEST_CLASS_STATS
	return
EarnestClasses_EventScript_Push_StatsDone::
	dynmultipush EarnestClasses_Text_MenuStatsDone, EARNEST_CLASS_STATS
	return
EarnestClasses_EventScript_Push_Weather::
	dynmultipush EarnestClasses_Text_MenuWeather, EARNEST_CLASS_WEATHER
	return
EarnestClasses_EventScript_Push_WeatherDone::
	dynmultipush EarnestClasses_Text_MenuWeatherDone, EARNEST_CLASS_WEATHER
	return
EarnestClasses_EventScript_Push_Items::
	dynmultipush EarnestClasses_Text_MenuItems, EARNEST_CLASS_ITEMS
	return
EarnestClasses_EventScript_Push_ItemsDone::
	dynmultipush EarnestClasses_Text_MenuItemsDone, EARNEST_CLASS_ITEMS
	return
EarnestClasses_EventScript_Push_Speed::
	dynmultipush EarnestClasses_Text_MenuSpeed, EARNEST_CLASS_SPEED
	return
EarnestClasses_EventScript_Push_SpeedDone::
	dynmultipush EarnestClasses_Text_MenuSpeedDone, EARNEST_CLASS_SPEED
	return
EarnestClasses_EventScript_Push_Doubles::
	dynmultipush EarnestClasses_Text_MenuDoubles, EARNEST_CLASS_DOUBLES
	return
EarnestClasses_EventScript_Push_DoublesDone::
	dynmultipush EarnestClasses_Text_MenuDoublesDone, EARNEST_CLASS_DOUBLES
	return
EarnestClasses_EventScript_Push_Midterm::
	dynmultipush EarnestClasses_Text_MenuMidterm, EARNEST_EXAM_MIDTERM
	return
EarnestClasses_EventScript_Push_Final::
	dynmultipush EarnestClasses_Text_MenuFinal, EARNEST_EXAM_FINAL
	return

@ VAR_0x8004 = class. Resets the score and remembers whether this is a review.
EarnestClasses_EventScript_BeginClass::
	setvar VAR_0x8006, 0
	special EarnestClasses_IsPassed
	copyvar VAR_0x8009, VAR_RESULT
	msgbox EarnestClasses_Text_TakeYourSeat, MSGBOX_DEFAULT
	closemessage
	call EarnestStateCampus_LectureHall_ARHU_EventScript_ClassStart
	return

EarnestClasses_EventScript_Grade::
	goto_if_eq VAR_RESULT, 0, EarnestClasses_EventScript_Wrong
	addvar VAR_0x8006, 1
	playse SE_SUCCESS
	msgbox EarnestClasses_Text_Correct, MSGBOX_DEFAULT
	return

EarnestClasses_EventScript_Wrong::
	playse SE_FAILURE
	msgbox EarnestClasses_Text_Wrong, MSGBOX_DEFAULT
	return

EarnestClasses_EventScript_EndClass::
	goto_if_lt VAR_0x8006, 2, EarnestClasses_EventScript_ClassFailed
	special EarnestClasses_MarkPassed
	goto_if_eq VAR_0x8009, TRUE, EarnestClasses_EventScript_ReviewDone
	msgbox EarnestClasses_Text_ClassPassed, MSGBOX_DEFAULT
	closemessage
	call EarnestStateCampus_LectureHall_ARHU_EventScript_ClassOver
	call EarnestStateCampus_LectureHall_ARHU_EventScript_WalkToClassmate
	call CampusLife_EventScript_ClassDiscussion
	closemessage
	release
	end

EarnestClasses_EventScript_ReviewDone::
	msgbox EarnestClasses_Text_ReviewDone, MSGBOX_DEFAULT
	closemessage
	call EarnestStateCampus_LectureHall_ARHU_EventScript_ClassOver
	release
	end

EarnestClasses_EventScript_ClassFailed::
	msgbox EarnestClasses_Text_ClassFailed, MSGBOX_DEFAULT
	closemessage
	call EarnestStateCampus_LectureHall_ARHU_EventScript_ClassOver
	release
	end

@ ---------------------------------------------------------------------------
@ Class 2: STATUS CONDITIONS (1 badge)
@ ---------------------------------------------------------------------------
EarnestClasses_EventScript_ClassStatus::
	setvar VAR_0x8004, EARNEST_CLASS_STATUS
	call EarnestClasses_EventScript_BeginClass
	msgbox EarnestClasses_Text_StatusLectureA, MSGBOX_DEFAULT
	msgbox EarnestClasses_Text_StatusInterject, MSGBOX_DEFAULT
	msgbox EarnestClasses_Text_StatusLectureB, MSGBOX_DEFAULT
	msgbox EarnestClasses_Text_QuizTime, MSGBOX_DEFAULT
	earnest_question EarnestClasses_Text_StatusQ1, EarnestClasses_Text_AnsPhysical, EarnestClasses_Text_AnsSpecial, EarnestClasses_Text_AnsStatusMoves, 0, EarnestClasses_Text_StatusE1
	earnest_question EarnestClasses_Text_StatusQ2, EarnestClasses_Text_AnsGround, EarnestClasses_Text_AnsElectric, EarnestClasses_Text_AnsNormal, 1, EarnestClasses_Text_StatusE2
	earnest_question EarnestClasses_Text_StatusQ3, EarnestClasses_Text_AnsWearsOff, EarnestClasses_Text_AnsLowersSpeed, EarnestClasses_Text_AnsGrows, 2, EarnestClasses_Text_StatusE3
	goto EarnestClasses_EventScript_EndClass
	end

@ ---------------------------------------------------------------------------
@ Class 1: TYPE MATCHUPS AND STAB (no badges needed)
@ ---------------------------------------------------------------------------
EarnestClasses_EventScript_ClassTypes::
	setvar VAR_0x8004, EARNEST_CLASS_TYPES
	call EarnestClasses_EventScript_BeginClass
	msgbox EarnestClasses_Text_TypesLectureA, MSGBOX_DEFAULT
	msgbox EarnestClasses_Text_TypesInterject, MSGBOX_DEFAULT
	msgbox EarnestClasses_Text_TypesLectureB, MSGBOX_DEFAULT
	msgbox EarnestClasses_Text_QuizTime, MSGBOX_DEFAULT
	earnest_question EarnestClasses_Text_TypesQ1, EarnestClasses_Text_AnsTimes4, EarnestClasses_Text_AnsTimes2, EarnestClasses_Text_AnsTimes1, 0, EarnestClasses_Text_TypesE1
	earnest_question EarnestClasses_Text_TypesQ2, EarnestClasses_Text_AnsDouble, EarnestClasses_Text_AnsHalfMore, EarnestClasses_Text_AnsTenPercent, 1, EarnestClasses_Text_TypesE2
	earnest_question EarnestClasses_Text_TypesQ3, EarnestClasses_Text_AnsSteel, EarnestClasses_Text_AnsGrass, EarnestClasses_Text_AnsFlying, 2, EarnestClasses_Text_TypesE3
	goto EarnestClasses_EventScript_EndClass
	end

@ ---------------------------------------------------------------------------
@ Class 3: ABILITIES (2 badges)
@ ---------------------------------------------------------------------------
EarnestClasses_EventScript_ClassAbilities::
	setvar VAR_0x8004, EARNEST_CLASS_ABILITIES
	call EarnestClasses_EventScript_BeginClass
	msgbox EarnestClasses_Text_AbilitiesLectureA, MSGBOX_DEFAULT
	msgbox EarnestClasses_Text_AbilitiesInterject, MSGBOX_DEFAULT
	msgbox EarnestClasses_Text_AbilitiesLectureB, MSGBOX_DEFAULT
	msgbox EarnestClasses_Text_QuizTime, MSGBOX_DEFAULT
	earnest_question EarnestClasses_Text_AbilitiesQ1, EarnestClasses_Text_AnsAttack, EarnestClasses_Text_AnsDefense, EarnestClasses_Text_AnsSpeed, 0, EarnestClasses_Text_AbilitiesE1
	earnest_question EarnestClasses_Text_AbilitiesQ2, EarnestClasses_Text_AnsFlyingMoves, EarnestClasses_Text_AnsGroundMoves, EarnestClasses_Text_AnsStatusCond, 1, EarnestClasses_Text_AbilitiesE2
	earnest_question EarnestClasses_Text_AbilitiesQ3, EarnestClasses_Text_AnsSunny, EarnestClasses_Text_AnsFirstTurn, EarnestClasses_Text_AnsLowHP, 2, EarnestClasses_Text_AbilitiesE3
	goto EarnestClasses_EventScript_EndClass
	end

@ ---------------------------------------------------------------------------
@ Class 4: POKEMON STATS (3 badges)
@ ---------------------------------------------------------------------------
EarnestClasses_EventScript_ClassStats::
	setvar VAR_0x8004, EARNEST_CLASS_STATS
	call EarnestClasses_EventScript_BeginClass
	msgbox EarnestClasses_Text_StatsLectureA, MSGBOX_DEFAULT
	msgbox EarnestClasses_Text_StatsInterject, MSGBOX_DEFAULT
	msgbox EarnestClasses_Text_StatsLectureB, MSGBOX_DEFAULT
	msgbox EarnestClasses_Text_QuizTime, MSGBOX_DEFAULT
	earnest_question EarnestClasses_Text_StatsQ1, EarnestClasses_Text_AnsSpAtk, EarnestClasses_Text_AnsAttack, EarnestClasses_Text_AnsSpeed, 0, EarnestClasses_Text_StatsE1
	earnest_question EarnestClasses_Text_StatsQ2, EarnestClasses_Text_AnsHalfMore, EarnestClasses_Text_AnsTenPercent, EarnestClasses_Text_AnsOnePoint, 1, EarnestClasses_Text_StatsE2
	earnest_question EarnestClasses_Text_StatsQ3, EarnestClasses_Text_AnsNever, EarnestClasses_Text_AnsTurnEnd, EarnestClasses_Text_AnsSwitchOut, 2, EarnestClasses_Text_StatsE3
	goto EarnestClasses_EventScript_EndClass
	end

@ ---------------------------------------------------------------------------
@ Class 5: WEATHER AND TERRAIN (4 badges)
@ ---------------------------------------------------------------------------
EarnestClasses_EventScript_ClassWeather::
	setvar VAR_0x8004, EARNEST_CLASS_WEATHER
	call EarnestClasses_EventScript_BeginClass
	msgbox EarnestClasses_Text_WeatherLecture, MSGBOX_DEFAULT
	msgbox EarnestClasses_Text_QuizTime, MSGBOX_DEFAULT
	earnest_question EarnestClasses_Text_WeatherQ1, EarnestClasses_Text_AnsStronger, EarnestClasses_Text_AnsWeaker, EarnestClasses_Text_AnsUnchanged, 0, EarnestClasses_Text_WeatherE1
	earnest_question EarnestClasses_Text_WeatherQ2, EarnestClasses_Text_AnsWater, EarnestClasses_Text_AnsRock, EarnestClasses_Text_AnsFire, 1, EarnestClasses_Text_WeatherE2
	earnest_question EarnestClasses_Text_WeatherQ3, EarnestClasses_Text_AnsPoisoned, EarnestClasses_Text_AnsSwitching, EarnestClasses_Text_AnsSleep, 2, EarnestClasses_Text_WeatherE3
	goto EarnestClasses_EventScript_EndClass
	end

@ ---------------------------------------------------------------------------
@ Class 6: HELD ITEMS (5 badges)
@ ---------------------------------------------------------------------------
EarnestClasses_EventScript_ClassItems::
	setvar VAR_0x8004, EARNEST_CLASS_ITEMS
	call EarnestClasses_EventScript_BeginClass
	msgbox EarnestClasses_Text_ItemsLecture, MSGBOX_DEFAULT
	msgbox EarnestClasses_Text_QuizTime, MSGBOX_DEFAULT
	earnest_question EarnestClasses_Text_ItemsQ1, EarnestClasses_Text_AnsLocked, EarnestClasses_Text_AnsHealsTurn, EarnestClasses_Text_AnsNoPoison, 0, EarnestClasses_Text_ItemsE1
	earnest_question EarnestClasses_Text_ItemsQ2, EarnestClasses_Text_AnsHalfHP, EarnestClasses_Text_AnsEveryTurn, EarnestClasses_Text_AnsOnSwitch, 1, EarnestClasses_Text_ItemsE2
	earnest_question EarnestClasses_Text_ItemsQ3, EarnestClasses_Text_AnsIsPoisoned, EarnestClasses_Text_AnsIsFaster, EarnestClasses_Text_AnsFullHP, 2, EarnestClasses_Text_ItemsE3
	goto EarnestClasses_EventScript_EndClass
	end

@ ---------------------------------------------------------------------------
@ Class 7: PRIORITY AND SPEED (6 badges)
@ ---------------------------------------------------------------------------
EarnestClasses_EventScript_ClassSpeed::
	setvar VAR_0x8004, EARNEST_CLASS_SPEED
	call EarnestClasses_EventScript_BeginClass
	msgbox EarnestClasses_Text_SpeedLecture, MSGBOX_DEFAULT
	msgbox EarnestClasses_Text_QuizTime, MSGBOX_DEFAULT
	earnest_question EarnestClasses_Text_SpeedQ1, EarnestClasses_Text_AnsPriority, EarnestClasses_Text_AnsHighPower, EarnestClasses_Text_AnsAccuracy, 0, EarnestClasses_Text_SpeedE1
	earnest_question EarnestClasses_Text_SpeedQ2, EarnestClasses_Text_AnsFaster, EarnestClasses_Text_AnsSlower, EarnestClasses_Text_AnsRandom, 1, EarnestClasses_Text_SpeedE2
	earnest_question EarnestClasses_Text_SpeedQ3, EarnestClasses_Text_AnsAfterAttacks, EarnestClasses_Text_AnsTurnEnd, EarnestClasses_Text_AnsBeforeAttacks, 2, EarnestClasses_Text_SpeedE3
	goto EarnestClasses_EventScript_EndClass
	end

@ ---------------------------------------------------------------------------
@ Class 8: DOUBLE BATTLES (7 badges)
@ ---------------------------------------------------------------------------
EarnestClasses_EventScript_ClassDoubles::
	setvar VAR_0x8004, EARNEST_CLASS_DOUBLES
	call EarnestClasses_EventScript_BeginClass
	msgbox EarnestClasses_Text_DoublesLecture, MSGBOX_DEFAULT
	msgbox EarnestClasses_Text_QuizTime, MSGBOX_DEFAULT
	earnest_question EarnestClasses_Text_DoublesQ1, EarnestClasses_Text_AnsLessDamage, EarnestClasses_Text_AnsDoubleDamage, EarnestClasses_Text_AnsNormalDamage, 0, EarnestClasses_Text_DoublesE1
	earnest_question EarnestClasses_Text_DoublesQ2, EarnestClasses_Text_AnsDoublesPower, EarnestClasses_Text_AnsEQMisses, EarnestClasses_Text_AnsBlocksSun, 1, EarnestClasses_Text_DoublesE2
	earnest_question EarnestClasses_Text_DoublesQ3, EarnestClasses_Text_AnsHealsPartner, EarnestClasses_Text_AnsSwapsPlaces, EarnestClasses_Text_AnsBoostsPartner, 2, EarnestClasses_Text_DoublesE3
	goto EarnestClasses_EventScript_EndClass
	end

@ ---------------------------------------------------------------------------
@ Exams
@ ---------------------------------------------------------------------------
EarnestClasses_EventScript_Midterm::
	setvar VAR_0x8004, EARNEST_EXAM_MIDTERM
	call EarnestClasses_EventScript_BeginClass
	msgbox EarnestClasses_Text_MidtermIntro, MSGBOX_DEFAULT
	earnest_question EarnestClasses_Text_MidQ1, EarnestClasses_Text_AnsWater, EarnestClasses_Text_AnsSteel, EarnestClasses_Text_AnsNormal, 1, EarnestClasses_Text_MidE1
	earnest_question EarnestClasses_Text_MidQ2, EarnestClasses_Text_AnsQuarter, EarnestClasses_Text_AnsHalf, EarnestClasses_Text_AnsTimes2, 0, EarnestClasses_Text_MidE2
	earnest_question EarnestClasses_Text_MidQ3, EarnestClasses_Text_AnsDodge, EarnestClasses_Text_AnsDoubleDef, EarnestClasses_Text_AnsSurvive, 2, EarnestClasses_Text_MidE3
	earnest_question EarnestClasses_Text_MidQ4, EarnestClasses_Text_AnsAttack, EarnestClasses_Text_AnsSpeed, EarnestClasses_Text_AnsHP, 1, EarnestClasses_Text_MidE4
	goto_if_lt VAR_0x8006, 3, EarnestClasses_EventScript_ExamFailed
	special EarnestClasses_MarkPassed
	goto_if_set FLAG_RECEIVED_EARNEST_MIDTERM_REWARD, EarnestClasses_EventScript_ExamReviewDone
	call EarnestStateCampus_LectureHall_ARHU_EventScript_ClassOver
	msgbox EarnestClasses_Text_MidtermPassed, MSGBOX_DEFAULT
	giveitem ITEM_ABILITY_CAPSULE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_EARNEST_MIDTERM_REWARD
	msgbox EarnestClasses_Text_ExplainAbilityCapsule, MSGBOX_DEFAULT
	release
	end

EarnestClasses_EventScript_Final::
	setvar VAR_0x8004, EARNEST_EXAM_FINAL
	call EarnestClasses_EventScript_BeginClass
	msgbox EarnestClasses_Text_FinalIntro, MSGBOX_DEFAULT
	earnest_question EarnestClasses_Text_FinQ1, EarnestClasses_Text_AnsQuarterSpeed, EarnestClasses_Text_AnsHalfSpeed, EarnestClasses_Text_AnsNothing, 1, EarnestClasses_Text_FinE1
	earnest_question EarnestClasses_Text_FinQ2, EarnestClasses_Text_AnsStronger, EarnestClasses_Text_AnsWeaker, EarnestClasses_Text_AnsUnchanged, 0, EarnestClasses_Text_FinE2
	earnest_question EarnestClasses_Text_FinQ3, EarnestClasses_Text_AnsPP, EarnestClasses_Text_AnsSpeedStat, EarnestClasses_Text_AnsHPPerHit, 2, EarnestClasses_Text_FinE3
	earnest_question EarnestClasses_Text_FinQ4, EarnestClasses_Text_AnsPriority, EarnestClasses_Text_AnsHighSpeed, EarnestClasses_Text_AnsItsType, 0, EarnestClasses_Text_FinE4
	earnest_question EarnestClasses_Text_FinQ5, EarnestClasses_Text_AnsNobody, EarnestClasses_Text_AnsPartner, EarnestClasses_Text_AnsOnlyFlying, 1, EarnestClasses_Text_FinE5
	earnest_question EarnestClasses_Text_FinQ6, EarnestClasses_Text_AnsSteel, EarnestClasses_Text_AnsGhost, EarnestClasses_Text_AnsDark, 2, EarnestClasses_Text_FinE6
	goto_if_lt VAR_0x8006, 5, EarnestClasses_EventScript_ExamFailed
	special EarnestClasses_MarkPassed
	goto_if_set FLAG_RECEIVED_EARNEST_FINAL_REWARD, EarnestClasses_EventScript_ExamReviewDone
	call EarnestStateCampus_LectureHall_ARHU_EventScript_ClassOver
	msgbox EarnestClasses_Text_FinalPassed, MSGBOX_DEFAULT
	giveitem ITEM_ABILITY_PATCH
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_EARNEST_FINAL_REWARD
	msgbox EarnestClasses_Text_ExplainAbilityPatch, MSGBOX_DEFAULT
	release
	end

EarnestClasses_EventScript_ExamFailed::
	call EarnestStateCampus_LectureHall_ARHU_EventScript_ClassOver
	msgbox EarnestClasses_Text_ExamFailed, MSGBOX_DEFAULT
	release
	end

EarnestClasses_EventScript_ExamReviewDone::
	call EarnestStateCampus_LectureHall_ARHU_EventScript_ClassOver
	msgbox EarnestClasses_Text_ExamReviewDone, MSGBOX_DEFAULT
	release
	end

@ ---------------------------------------------------------------------------
@ Text
@ ---------------------------------------------------------------------------

EarnestClasses_Text_Welcome:
	.string "PROFESSOR ROWE: Welcome to BATTLE\n"
	.string "THEORY at EARNEST STATE!\p"
	.string "I add new lectures to the syllabus\n"
	.string "as the term goes on, so do check\l"
	.string "back. And any lecture you've taken\l"
	.string "can be retaken as a review.\p"
	.string "Which lecture will it be today?$"

EarnestClasses_Text_ComeBack:
	.string "Knowledge never expires! Come back\n"
	.string "whenever you'd like a lesson.$"

EarnestClasses_Text_TakeYourSeat:
	.string "Splendid! Take a seat, and do try\n"
	.string "to stay awake.$"

EarnestClasses_Text_QuizTime:
	.string "Now then! Let's see what stuck.\n"
	.string "Three questions!$"

EarnestClasses_Text_Correct:
	.string "Correct!$"

EarnestClasses_Text_Wrong:
	.string "Not quite!$"

EarnestClasses_Text_ClassPassed:
	.string "Well done! You've passed this\n"
	.string "class. I'll mark it in my records.$"

EarnestClasses_Text_ReviewDone:
	.string "A fine review! Repetition is the\n"
	.string "mother of mastery.$"

EarnestClasses_Text_ClassFailed:
	.string "Hmm, you'll need two right answers\n"
	.string "to pass.\p"
	.string "No shame in it! Sit in again\n"
	.string "whenever you're ready.$"

EarnestClasses_Text_MenuStatus:
	.string "Status Conditions$"
EarnestClasses_Text_MenuStatusDone:
	.string "Status Conditions (done)$"
EarnestClasses_Text_MenuTypes:
	.string "Type Matchups & STAB$"
EarnestClasses_Text_MenuTypesDone:
	.string "Type Matchups (done)$"
EarnestClasses_Text_MenuAbilities:
	.string "Abilities$"
EarnestClasses_Text_MenuAbilitiesDone:
	.string "Abilities (done)$"
EarnestClasses_Text_MenuStats:
	.string "POKéMON Stats$"
EarnestClasses_Text_MenuStatsDone:
	.string "POKéMON Stats (done)$"
EarnestClasses_Text_MenuWeather:
	.string "Weather & Terrain$"
EarnestClasses_Text_MenuWeatherDone:
	.string "Weather & Terrain (done)$"
EarnestClasses_Text_MenuItems:
	.string "Held Items$"
EarnestClasses_Text_MenuItemsDone:
	.string "Held Items (done)$"
EarnestClasses_Text_MenuSpeed:
	.string "Priority & Speed$"
EarnestClasses_Text_MenuSpeedDone:
	.string "Priority & Speed (done)$"
EarnestClasses_Text_MenuDoubles:
	.string "Double Battles$"
EarnestClasses_Text_MenuDoublesDone:
	.string "Double Battles (done)$"
EarnestClasses_Text_MenuMidterm:
	.string "MIDTERM EXAM$"
EarnestClasses_Text_MenuFinal:
	.string "FINAL EXAM$"
EarnestClasses_Text_MenuNotNow:
	.string "Not today$"

@ Shared answers
EarnestClasses_Text_AnsPhysical:
	.string "PHYSICAL moves$"
EarnestClasses_Text_AnsSpecial:
	.string "SPECIAL moves$"
EarnestClasses_Text_AnsStatusMoves:
	.string "STATUS moves$"
EarnestClasses_Text_AnsGround:
	.string "GROUND$"
EarnestClasses_Text_AnsElectric:
	.string "ELECTRIC$"
EarnestClasses_Text_AnsNormal:
	.string "NORMAL$"
EarnestClasses_Text_AnsWearsOff:
	.string "It wears off faster$"
EarnestClasses_Text_AnsLowersSpeed:
	.string "It lowers SPEED$"
EarnestClasses_Text_AnsGrows:
	.string "Its damage grows$"
EarnestClasses_Text_AnsTimes4:
	.string "4x damage$"
EarnestClasses_Text_AnsTimes2:
	.string "2x damage$"
EarnestClasses_Text_AnsTimes1:
	.string "Normal damage$"
EarnestClasses_Text_AnsDouble:
	.string "Doubles it$"
EarnestClasses_Text_AnsHalfMore:
	.string "Half again (1.5x)$"
EarnestClasses_Text_AnsTenPercent:
	.string "10 percent$"
EarnestClasses_Text_AnsOnePoint:
	.string "Exactly 1 point$"
EarnestClasses_Text_AnsSteel:
	.string "STEEL$"
EarnestClasses_Text_AnsGrass:
	.string "GRASS$"
EarnestClasses_Text_AnsFlying:
	.string "FLYING$"
EarnestClasses_Text_AnsAttack:
	.string "ATTACK$"
EarnestClasses_Text_AnsDefense:
	.string "DEFENSE$"
EarnestClasses_Text_AnsSpeed:
	.string "SPEED$"
EarnestClasses_Text_AnsSpAtk:
	.string "SP. ATK$"
EarnestClasses_Text_AnsHP:
	.string "HP$"
EarnestClasses_Text_AnsFlyingMoves:
	.string "FLYING moves$"
EarnestClasses_Text_AnsGroundMoves:
	.string "GROUND moves$"
EarnestClasses_Text_AnsStatusCond:
	.string "Status conditions$"
EarnestClasses_Text_AnsSunny:
	.string "When it's sunny$"
EarnestClasses_Text_AnsFirstTurn:
	.string "On the first turn$"
EarnestClasses_Text_AnsLowHP:
	.string "When its HP is low$"
EarnestClasses_Text_AnsNever:
	.string "Never$"
EarnestClasses_Text_AnsTurnEnd:
	.string "At the end of the turn$"
EarnestClasses_Text_AnsSwitchOut:
	.string "When it switches out$"
EarnestClasses_Text_AnsStronger:
	.string "Stronger$"
EarnestClasses_Text_AnsWeaker:
	.string "Weaker$"
EarnestClasses_Text_AnsUnchanged:
	.string "Unchanged$"
EarnestClasses_Text_AnsWater:
	.string "WATER$"
EarnestClasses_Text_AnsRock:
	.string "ROCK$"
EarnestClasses_Text_AnsFire:
	.string "FIRE$"
EarnestClasses_Text_AnsPoisoned:
	.string "Being poisoned$"
EarnestClasses_Text_AnsSwitching:
	.string "Switching out$"
EarnestClasses_Text_AnsSleep:
	.string "Falling asleep$"
EarnestClasses_Text_AnsLocked:
	.string "It's locked into a move$"
EarnestClasses_Text_AnsHealsTurn:
	.string "It heals every turn$"
EarnestClasses_Text_AnsNoPoison:
	.string "It can't be poisoned$"
EarnestClasses_Text_AnsHalfHP:
	.string "Once, at half HP$"
EarnestClasses_Text_AnsEveryTurn:
	.string "A little every turn$"
EarnestClasses_Text_AnsOnSwitch:
	.string "Only when switching$"
EarnestClasses_Text_AnsIsPoisoned:
	.string "Is poisoned$"
EarnestClasses_Text_AnsIsFaster:
	.string "Is faster than the foe$"
EarnestClasses_Text_AnsFullHP:
	.string "Is at full HP$"
EarnestClasses_Text_AnsPriority:
	.string "Priority$"
EarnestClasses_Text_AnsHighPower:
	.string "High power$"
EarnestClasses_Text_AnsAccuracy:
	.string "Perfect accuracy$"
EarnestClasses_Text_AnsFaster:
	.string "The faster one$"
EarnestClasses_Text_AnsSlower:
	.string "The slower one$"
EarnestClasses_Text_AnsRandom:
	.string "It's random$"
EarnestClasses_Text_AnsAfterAttacks:
	.string "After attacks$"
EarnestClasses_Text_AnsBeforeAttacks:
	.string "Before attacks$"
EarnestClasses_Text_AnsLessDamage:
	.string "Less damage each$"
EarnestClasses_Text_AnsDoubleDamage:
	.string "Double damage$"
EarnestClasses_Text_AnsNormalDamage:
	.string "Normal damage$"
EarnestClasses_Text_AnsDoublesPower:
	.string "It doubles EQ's power$"
EarnestClasses_Text_AnsEQMisses:
	.string "EARTHQUAKE won't hit it$"
EarnestClasses_Text_AnsBlocksSun:
	.string "It blocks the sun$"
EarnestClasses_Text_AnsHealsPartner:
	.string "Heals your partner$"
EarnestClasses_Text_AnsSwapsPlaces:
	.string "Swaps places$"
EarnestClasses_Text_AnsBoostsPartner:
	.string "Powers up the partner$"
EarnestClasses_Text_AnsQuarter:
	.string "1/4 damage$"
EarnestClasses_Text_AnsHalf:
	.string "1/2 damage$"
EarnestClasses_Text_AnsDodge:
	.string "Dodge one move$"
EarnestClasses_Text_AnsDoubleDef:
	.string "Double its DEFENSE$"
EarnestClasses_Text_AnsSurvive:
	.string "Survive one big hit$"
EarnestClasses_Text_AnsQuarterSpeed:
	.string "By a quarter$"
EarnestClasses_Text_AnsHalfSpeed:
	.string "By half$"
EarnestClasses_Text_AnsNothing:
	.string "Not at all$"
EarnestClasses_Text_AnsPP:
	.string "Extra PP$"
EarnestClasses_Text_AnsSpeedStat:
	.string "Some SPEED$"
EarnestClasses_Text_AnsHPPerHit:
	.string "HP with each attack$"
EarnestClasses_Text_AnsHighSpeed:
	.string "High SPEED$"
EarnestClasses_Text_AnsItsType:
	.string "Its type$"
EarnestClasses_Text_AnsNobody:
	.string "Nobody else$"
EarnestClasses_Text_AnsPartner:
	.string "Your own partner$"
EarnestClasses_Text_AnsOnlyFlying:
	.string "Only FLYING types$"
EarnestClasses_Text_AnsGhost:
	.string "GHOST$"
EarnestClasses_Text_AnsDark:
	.string "DARK$"

@ ---- Class 1 ----
EarnestClasses_Text_StatusLectureA:
	.string "PROFESSOR ROWE: Today: STATUS\n"
	.string "CONDITIONS. Five ways a battle\l"
	.string "can turn against you.\p"
	.string "First, BURN. Picture a POKéMON\n"
	.string "smoldering, every swing of its\l"
	.string "claws gone weak.\p"
	.string "A burn halves the damage of\n"
	.string "PHYSICAL moves, and it chips away\l"
	.string "a little HP every turn.\p"
	.string "Next, POISON. It drains HP every\n"
	.string "turn, too.\p"
	.string "TOXIC is worse. It drains more\n"
	.string "with each turn that passes.$"

EarnestClasses_Text_StatusInterject:
	.string "A STUDENT: Does switching out\n"
	.string "cure them?$"

EarnestClasses_Text_StatusLectureB:
	.string "PROFESSOR ROWE: Ah, no! A status\n"
	.string "stays with the POKéMON. Only\l"
	.string "TOXIC's count starts over.\p"
	.string "To cure one, use a FULL HEAL, or\n"
	.string "a LUM BERRY.\p"
	.string "Now, PARALYSIS. The POKéMON turns\n"
	.string "sluggish. Its SPEED is halved, and\l"
	.string "now and then it can't move at all.\p"
	.string "SLEEP robs a POKéMON of a few\n"
	.string "turns. FREEZE is worse. It lasts\l"
	.string "until the ice thaws.\p"
	.string "One comfort: type is a shield.\n"
	.string "FIRE can't be burned and ICE can't\l"
	.string "be frozen.\p"
	.string "ELECTRIC can't be paralyzed. And\n"
	.string "POISON and STEEL can't be poisoned.$"

EarnestClasses_Text_StatusQ1:
	.string "PROFESSOR ROWE: A burned POKéMON\n"
	.string "is smoldering. Its damage drops\l"
	.string "for which kind of move?$"
EarnestClasses_Text_StatusE1:
	.string "PHYSICAL moves. A burn halves\n"
	.string "them. Burn the foe's heavy hitters!$"
EarnestClasses_Text_StatusQ2:
	.string "PROFESSOR ROWE: Which type is\n"
	.string "never paralyzed, whatever hits it?$"
EarnestClasses_Text_StatusE2:
	.string "ELECTRIC. Sparks don't slow\n"
	.string "those who ride the current.$"
EarnestClasses_Text_StatusQ3:
	.string "PROFESSOR ROWE: What makes TOXIC\n"
	.string "worse than ordinary POISON?$"
EarnestClasses_Text_StatusE3:
	.string "Its damage grows every turn.\n"
	.string "Switching out resets the count!$"

@ ---- Class 2 ----
EarnestClasses_Text_TypesLectureA:
	.string "PROFESSOR ROWE: Today: TYPE\n"
	.string "MATCHUPS. Every battle begins here.\p"
	.string "A super-effective hit does double\n"
	.string "damage. A resisted hit, half.\p"
	.string "Many POKéMON have two types, and\n"
	.string "the effects multiply!\p"
	.string "Take LOTAD, WATER and GRASS. FIRE\n"
	.string "beats one and loses to the other,\l"
	.string "so it evens out.\p"
	.string "But NUMEL is FIRE and GROUND.\n"
	.string "WATER beats both. Two times two\l"
	.string "is four.\p"
	.string "A 4x hit. That ends battles.$"

EarnestClasses_Text_TypesInterject:
	.string "A STUDENT: Does anything ignore a\n"
	.string "type completely?$"

EarnestClasses_Text_TypesLectureB:
	.string "PROFESSOR ROWE: Good question!\n"
	.string "Yes. Immunities. Seven types\l"
	.string "ignore certain attacks entirely.\p"
	.string "GHOST ignores NORMAL and FIGHTING.\n"
	.string "NORMAL, in turn, ignores GHOST.\p"
	.string "GROUND ignores ELECTRIC.\n"
	.string "FLYING floats over GROUND.\p"
	.string "STEEL ignores POISON.\n"
	.string "DARK ignores PSYCHIC.\l"
	.string "FAIRY ignores DRAGON.\p"
	.string "Last lesson: STAB, the Same-Type\n"
	.string "Attack Bonus.\p"
	.string "A POKéMON using a move of its own\n"
	.string "type hits 1.5 times harder.\p"
	.string "Teach moves that suit your partner!$"

EarnestClasses_Text_TypesQ1:
	.string "PROFESSOR ROWE: Let's test it.\n"
	.string "A WATER move hits a ROCK and\l"
	.string "GROUND POKéMON. How hard?$"
EarnestClasses_Text_TypesE1:
	.string "WATER beats ROCK, and it beats\n"
	.string "GROUND. Two times two: 4x damage!$"
EarnestClasses_Text_TypesQ2:
	.string "PROFESSOR ROWE: A POKéMON uses a\n"
	.string "move of its own type. How much\l"
	.string "does STAB boost the power?$"
EarnestClasses_Text_TypesE2:
	.string "STAB gives 1.5x. Same type,\n"
	.string "stronger move. Remember it!$"
EarnestClasses_Text_TypesQ3:
	.string "PROFESSOR ROWE: Which type floats\n"
	.string "right over GROUND moves?$"
EarnestClasses_Text_TypesE3:
	.string "FLYING. EARTHQUAKE rumbles\n"
	.string "harmlessly beneath its wings.$"

@ ---- Class 3 ----
EarnestClasses_Text_AbilitiesLectureA:
	.string "PROFESSOR ROWE: Today: ABILITIES.\n"
	.string "Every POKéMON has one.\p"
	.string "Each species has one or two usual\n"
	.string "abilities, and sometimes a rare\l"
	.string "hidden one.\p"
	.string "INTIMIDATE is a glare. It saps the\n"
	.string "foe's ATTACK the moment its owner\l"
	.string "steps into battle.\p"
	.string "LEVITATE floats its owner above\n"
	.string "the ground. GROUND moves can't\l"
	.string "touch it.\p"
	.string "And STURDY! At full HP, its owner\n"
	.string "survives any single hit with 1 HP\l"
	.string "left. One-hit knockout moves\l"
	.string "fail against it entirely.$"

EarnestClasses_Text_AbilitiesInterject:
	.string "A STUDENT: Can you ever change a\n"
	.string "POKéMON's ability?$"

EarnestClasses_Text_AbilitiesLectureB:
	.string "PROFESSOR ROWE: You can!\p"
	.string "An ABILITY CAPSULE swaps between\n"
	.string "a POKéMON's usual abilities.\p"
	.string "An ABILITY PATCH unlocks the\n"
	.string "hidden one.\p"
	.string "One last family. BLAZE, TORRENT\n"
	.string "and OVERGROW wait quietly.\p"
	.string "When the owner is down to a third\n"
	.string "of its HP, they wake. FIRE, WATER\l"
	.string "or GRASS moves hit 1.5 times\l"
	.string "harder.\p"
	.string "A last stand, written into the\n"
	.string "POKéMON itself.$"

EarnestClasses_Text_AbilitiesQ1:
	.string "PROFESSOR ROWE: INTIMIDATE is a\n"
	.string "glare. Which of the foe's stats\l"
	.string "does it lower?$"
EarnestClasses_Text_AbilitiesE1:
	.string "ATTACK. A real nuisance for\n"
	.string "PHYSICAL attackers!$"
EarnestClasses_Text_AbilitiesQ2:
	.string "PROFESSOR ROWE: A LEVITATE\n"
	.string "POKéMON floats. What can't touch\l"
	.string "it?$"
EarnestClasses_Text_AbilitiesE2:
	.string "GROUND moves pass beneath it.\n"
	.string "Not FLYING moves, mind you!$"
EarnestClasses_Text_AbilitiesQ3:
	.string "PROFESSOR ROWE: When does BLAZE\n"
	.string "power up a POKéMON's FIRE moves?$"
EarnestClasses_Text_AbilitiesE3:
	.string "When HP falls to a third or less.\n"
	.string "A last stand!$"

@ ---- Class 4 ----
EarnestClasses_Text_StatsLectureA:
	.string "PROFESSOR ROWE: Today: POKéMON\n"
	.string "STATS. Six numbers tell a story.\p"
	.string "HP is how much it can take. SPEED\n"
	.string "is who strikes first.\p"
	.string "ATTACK and DEFENSE are the brawn.\n"
	.string "A PHYSICAL move pits ATTACK\l"
	.string "against DEFENSE.\p"
	.string "SP. ATK and SP. DEF are the mind.\n"
	.string "A SPECIAL move pits SP. ATK\l"
	.string "against SP. DEF.\p"
	.string "Know which side your POKéMON is\n"
	.string "strong on, and choose its moves\l"
	.string "to match.$"

EarnestClasses_Text_StatsInterject:
	.string "A STUDENT: Why are two of the same\n"
	.string "POKéMON never quite alike?$"

EarnestClasses_Text_StatsLectureB:
	.string "PROFESSOR ROWE: Two reasons.\p"
	.string "First, NATURE. It raises one stat\n"
	.string "by 10 percent and lowers another\l"
	.string "by 10 percent. A few natures do\l"
	.string "neither.\p"
	.string "Second, every POKéMON is born with\n"
	.string "hidden gifts, and grows from the\l"
	.string "foes it fights.\p"
	.string "Lastly, in battle. SWORDS DANCE\n"
	.string "lifts ATTACK by stages. Mighty!\p"
	.string "But the moment that POKéMON\n"
	.string "switches out, the boosts are gone.\p"
	.string "Unless it passes them on with\n"
	.string "BATON PASS. A clever trick!$"

EarnestClasses_Text_StatsQ1:
	.string "PROFESSOR ROWE: A SPECIAL move.\n"
	.string "Which of the attacker's stats\l"
	.string "does it use?$"
EarnestClasses_Text_StatsE1:
	.string "SP. ATK. Match the moves to the\n"
	.string "stats!$"
EarnestClasses_Text_StatsQ2:
	.string "PROFESSOR ROWE: A NATURE raises\n"
	.string "one stat. By how much?$"
EarnestClasses_Text_StatsE2:
	.string "Ten percent up, ten percent down.\n"
	.string "Small, but it adds up!$"
EarnestClasses_Text_StatsQ3:
	.string "PROFESSOR ROWE: A POKéMON has\n"
	.string "boosted a stat mid-battle. When\l"
	.string "do the boosts vanish?$"
EarnestClasses_Text_StatsE3:
	.string "When it switches out. Think\n"
	.string "before you swap!$"

@ ---- Class 5 ----
EarnestClasses_Text_WeatherLecture:
	.string "Today: WEATHER and TERRAIN.\p"
	.string "Harsh sunlight powers up FIRE moves\n"
	.string "and weakens WATER moves.\p"
	.string "Rain does the opposite: WATER up,\n"
	.string "FIRE down. THUNDER never misses in\l"
	.string "the rain.\p"
	.string "A SANDSTORM hurts every POKéMON\n"
	.string "each turn, except ROCK, GROUND and\l"
	.string "STEEL types.\p"
	.string "Weather usually lasts five turns.\p"
	.string "TERRAIN covers the ground for five\n"
	.string "turns and only affects grounded\l"
	.string "POKéMON.\p"
	.string "ELECTRIC TERRAIN boosts ELECTRIC\n"
	.string "moves and prevents sleep. GRASSY\l"
	.string "TERRAIN heals a little each turn.$"

EarnestClasses_Text_WeatherQ1:
	.string "In the rain, WATER moves become\n"
	.string "what?$"
EarnestClasses_Text_WeatherE1:
	.string "Rain makes WATER moves stronger.\n"
	.string "Pair rain with a SWIFT SWIM team!$"
EarnestClasses_Text_WeatherQ2:
	.string "Which type takes no damage from\n"
	.string "a SANDSTORM?$"
EarnestClasses_Text_WeatherE2:
	.string "ROCK types shrug off sand, and so\n"
	.string "do GROUND and STEEL.$"
EarnestClasses_Text_WeatherQ3:
	.string "ELECTRIC TERRAIN protects grounded\n"
	.string "POKéMON from what?$"
EarnestClasses_Text_WeatherE3:
	.string "No sleeping on ELECTRIC TERRAIN!\n"
	.string "It keeps everyone wide awake.$"

@ ---- Class 6 ----
EarnestClasses_Text_ItemsLecture:
	.string "Today: HELD ITEMS.\p"
	.string "LEFTOVERS restore a little HP at the\n"
	.string "end of every turn.\p"
	.string "BERRIES activate on their own.\n"
	.string "SITRUS heals at half HP, and LUM\l"
	.string "cures any status.\p"
	.string "CHOICE BAND, CHOICE SPECS and\n"
	.string "CHOICE SCARF give a big boost but\l"
	.string "lock the holder into one move.\p"
	.string "A LIFE ORB powers up every attack,\n"
	.string "but costs HP with each one.\p"
	.string "A FOCUS SASH lets a POKéMON at full\n"
	.string "HP survive one knockout blow.$"

EarnestClasses_Text_ItemsQ1:
	.string "What's the catch with a CHOICE\n"
	.string "SCARF?$"
EarnestClasses_Text_ItemsE1:
	.string "CHOICE items lock you into your\n"
	.string "first move until you switch out.$"
EarnestClasses_Text_ItemsQ2:
	.string "When do LEFTOVERS restore HP?$"
EarnestClasses_Text_ItemsE2:
	.string "A little every turn. Slow and\n"
	.string "steady wins long battles!$"
EarnestClasses_Text_ItemsQ3:
	.string "A FOCUS SASH only works when its\n"
	.string "holder…$"
EarnestClasses_Text_ItemsE3:
	.string "Full HP only! Any chip damage and\n"
	.string "the SASH won't save you.$"

@ ---- Class 7 ----
EarnestClasses_Text_SpeedLecture:
	.string "Today: PRIORITY and SPEED.\p"
	.string "Normally the faster POKéMON moves\n"
	.string "first.\p"
	.string "But priority moves cut the line!\n"
	.string "QUICK ATTACK and PROTECT go before\l"
	.string "ordinary moves, whatever the SPEED.\p"
	.string "Some moves go last on purpose,\n"
	.string "like ROAR.\p"
	.string "TRICK ROOM flips the order for five\n"
	.string "turns. The slowest go first!\p"
	.string "And switching POKéMON always happens\n"
	.string "before anyone attacks.$"

EarnestClasses_Text_SpeedQ1:
	.string "Why does QUICK ATTACK usually go\n"
	.string "first?$"
EarnestClasses_Text_SpeedE1:
	.string "QUICK ATTACK has priority, so it\n"
	.string "beats ordinary moves.$"
EarnestClasses_Text_SpeedQ2:
	.string "Under TRICK ROOM, who moves\n"
	.string "first?$"
EarnestClasses_Text_SpeedE2:
	.string "The slower POKéMON! Heavy hitters\n"
	.string "love TRICK ROOM.$"
EarnestClasses_Text_SpeedQ3:
	.string "When does a switch happen?$"
EarnestClasses_Text_SpeedE3:
	.string "Switches come before attacks, so\n"
	.string "the new POKéMON takes the hit.$"

@ ---- Class 8 ----
EarnestClasses_Text_DoublesLecture:
	.string "Today: DOUBLE BATTLES.\p"
	.string "Two POKéMON per side. Teamwork\n"
	.string "matters as much as power.\p"
	.string "Spread moves like EARTHQUAKE,\n"
	.string "SURF and ROCK SLIDE hit several\l"
	.string "targets, at reduced power.\p"
	.string "EARTHQUAKE hits your own partner\n"
	.string "too! Pair it with a FLYING type or\l"
	.string "a POKéMON with LEVITATE.\p"
	.string "HELPING HAND powers up your\n"
	.string "partner's move. FOLLOW ME draws\l"
	.string "attacks toward its user.$"

EarnestClasses_Text_DoublesQ1:
	.string "A spread move hitting two targets\n"
	.string "deals…$"
EarnestClasses_Text_DoublesE1:
	.string "Spread moves lose some power when\n"
	.string "they hit more than one target.$"
EarnestClasses_Text_DoublesQ2:
	.string "Why pair EARTHQUAKE with a\n"
	.string "LEVITATE partner?$"
EarnestClasses_Text_DoublesE2:
	.string "EARTHQUAKE can't touch a LEVITATE\n"
	.string "partner. Free spread damage!$"
EarnestClasses_Text_DoublesQ3:
	.string "What does HELPING HAND do?$"
EarnestClasses_Text_DoublesE3:
	.string "It powers up your partner's move\n"
	.string "that turn. Teamwork!$"

@ ---- Exams ----
EarnestClasses_Text_MidtermIntro:
	.string "The MIDTERM! Four questions from\n"
	.string "our first four classes.\p"
	.string "Get three right to pass.\n"
	.string "Pencils ready!$"

EarnestClasses_Text_MidQ1:
	.string "Which type can't be poisoned?$"
EarnestClasses_Text_MidE1:
	.string "STEEL types are immune to\n"
	.string "poison. So are POISON types.$"
EarnestClasses_Text_MidQ2:
	.string "A GRASS move hits a FIRE and\n"
	.string "FLYING POKéMON. How hard?$"
EarnestClasses_Text_MidE2:
	.string "Both types resist GRASS.\n"
	.string "Half of half is 1/4!$"
EarnestClasses_Text_MidQ3:
	.string "STURDY lets a POKéMON at full HP\n"
	.string "do what?$"
EarnestClasses_Text_MidE3:
	.string "STURDY survives a hit that would\n"
	.string "knock it out, with 1 HP left.$"
EarnestClasses_Text_MidQ4:
	.string "Which stat decides who moves\n"
	.string "first?$"
EarnestClasses_Text_MidE4:
	.string "SPEED decides turn order,\n"
	.string "unless priority gets involved.$"

EarnestClasses_Text_MidtermPassed:
	.string "Splendid! You've passed the\n"
	.string "MIDTERM!\p"
	.string "Here's a little something from the\n"
	.string "department.$"

EarnestClasses_Text_ExplainAbilityCapsule:
	.string "An ABILITY CAPSULE switches a\n"
	.string "POKéMON between its normal\l"
	.string "abilities. Experiment!$"

EarnestClasses_Text_FinalIntro:
	.string "The FINAL EXAM! Six questions from\n"
	.string "every class.\p"
	.string "You need five right to pass.\n"
	.string "Good luck!$"

EarnestClasses_Text_FinQ1:
	.string "PARALYSIS lowers SPEED by how\n"
	.string "much?$"
EarnestClasses_Text_FinE1:
	.string "Paralysis halves SPEED. Slow them\n"
	.string "down, then outpace them!$"
EarnestClasses_Text_FinQ2:
	.string "In harsh sunlight, FIRE moves\n"
	.string "become what?$"
EarnestClasses_Text_FinE2:
	.string "Sun boosts FIRE moves, and weakens\n"
	.string "WATER moves.$"
EarnestClasses_Text_FinQ3:
	.string "A LIFE ORB boosts damage, but it\n"
	.string "costs what?$"
EarnestClasses_Text_FinE3:
	.string "A LIFE ORB costs a bit of HP with\n"
	.string "every attack.$"
EarnestClasses_Text_FinQ4:
	.string "PROTECT goes before other moves\n"
	.string "because of its…$"
EarnestClasses_Text_FinE4:
	.string "Priority! PROTECT has very high\n"
	.string "priority.$"
EarnestClasses_Text_FinQ5:
	.string "In a double battle, EARTHQUAKE\n"
	.string "also hits…$"
EarnestClasses_Text_FinE5:
	.string "Your own partner! Unless it flies\n"
	.string "or levitates.$"
EarnestClasses_Text_FinQ6:
	.string "PSYCHIC moves can't hit which\n"
	.string "type?$"
EarnestClasses_Text_FinE6:
	.string "DARK types are immune to PSYCHIC\n"
	.string "moves.$"

EarnestClasses_Text_FinalPassed:
	.string "Magnificent! You've passed the\n"
	.string "FINAL EXAM!\p"
	.string "Consider yourself an honorary\n"
	.string "graduate of EARNEST STATE.\p"
	.string "Please, accept this with the\n"
	.string "faculty's compliments.$"

EarnestClasses_Text_ExplainAbilityPatch:
	.string "An ABILITY PATCH unlocks a\n"
	.string "POKéMON's rare hidden ability.\p"
	.string "Use it wisely, graduate!$"

EarnestClasses_Text_ExamFailed:
	.string "Not quite enough to pass, I'm\n"
	.string "afraid.\p"
	.string "Review the classes and try the exam\n"
	.string "again any time.$"

EarnestClasses_Text_ExamReviewDone:
	.string "Passed again! You remember your\n"
	.string "lessons well.$"
