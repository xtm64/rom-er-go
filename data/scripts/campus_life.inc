@ Earnest State Campus Life. Student objects call this with VAR_0x8004 = student (CAMPUS_STUDENT_*).
@ Dialogue that depends on personality or relationship is composed in C (src/campus_life.c) into gCampusLifeText.

CampusLife_EventScript_Student::
	lock
	faceplayer
	special CampusLife_SetSpeaker
	special CampusLife_Greet
	goto_if_ne VAR_RESULT, 0, CampusLife_EventScript_SpecialEvent
	msgbox gCampusLifeText, MSGBOX_DEFAULT
CampusLife_EventScript_Menu::
	special CampusLife_GetHangoutType
	copyvar VAR_0x8006, VAR_RESULT
	dynmultipush CampusLife_Text_OptTalk, 0
	dynmultipush CampusLife_Text_OptGift, 1
	call_if_eq VAR_0x8006, 1, CampusLife_EventScript_PushHangOut
	call_if_eq VAR_0x8006, 2, CampusLife_EventScript_PushDate
	dynmultipush CampusLife_Text_OptFeelings, 3
	dynmultipush CampusLife_Text_OptBye, 4
	dynmultistack 0, 0, FALSE, 5, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	switch VAR_RESULT
	case 0, CampusLife_EventScript_Talk
	case 1, CampusLife_EventScript_Gift
	case 2, CampusLife_EventScript_Hangout
	case 3, CampusLife_EventScript_Feelings
	goto CampusLife_EventScript_Bye
	end

CampusLife_EventScript_PushHangOut::
	dynmultipush CampusLife_Text_OptHangOut, 2
	return

CampusLife_EventScript_PushDate::
	dynmultipush CampusLife_Text_OptDate, 2
	return

CampusLife_EventScript_Bye::
	msgbox CampusLife_Text_Bye, MSGBOX_DEFAULT
	goto CampusLife_EventScript_End
	end

CampusLife_EventScript_End::
	call CampusLife_EventScript_ShowNarration
	closemessage
	release
	end

@ Status changes and event bonds show as narration in their own box, without the student's name box.
CampusLife_EventScript_ShowNarration::
	special CampusLife_TakeNarration
	goto_if_eq VAR_RESULT, FALSE, CampusLife_EventScript_ShowNarrationEnd
	closemessage
	msgbox gStringVar4, MSGBOX_DEFAULT
CampusLife_EventScript_ShowNarrationEnd::
	return

CampusLife_EventScript_Talk::
	special CampusLife_Talk
	msgbox gCampusLifeText, MSGBOX_DEFAULT
	goto_if_eq VAR_RESULT, CAMPUS_TALK_WORD_PROMPT, CampusLife_EventScript_WordPrompt
	goto CampusLife_EventScript_End
	end

@ The reporter-style word picker: the answer shapes how they see you.
CampusLife_EventScript_WordPrompt::
	closemessage
	fadescreen FADE_TO_BLACK
	special CampusLife_OpenWordPicker
	waitstate
	special CampusLife_SetSpeaker
	special CampusLife_ReactToWord
	msgbox gCampusLifeText, MSGBOX_DEFAULT
	goto CampusLife_EventScript_End
	end

CampusLife_EventScript_Gift::
	special CampusLife_CheckGiftToday
	msgbox gCampusLifeText, MSGBOX_DEFAULT
	goto_if_eq VAR_RESULT, FALSE, CampusLife_EventScript_End
	closemessage
	fadescreen FADE_TO_BLACK
	special CampusLife_OpenGiftBag
	waitstate
	special CampusLife_SetSpeaker
	goto_if_eq VAR_0x8005, ITEM_NONE, CampusLife_EventScript_GiftCancelled
	special CampusLife_ReceiveGift
	msgbox gCampusLifeText, MSGBOX_DEFAULT
	goto_if_eq VAR_RESULT, ITEM_NONE, CampusLife_EventScript_End
	giveitem VAR_RESULT
	goto CampusLife_EventScript_End
	end

CampusLife_EventScript_GiftCancelled::
	msgbox CampusLife_Text_GiftCancelled, MSGBOX_DEFAULT
	goto CampusLife_EventScript_End
	end

CampusLife_EventScript_Hangout::
	special CampusLife_HangoutIntro
	msgbox gCampusLifeText, MSGBOX_DEFAULT
	goto_if_eq VAR_RESULT, FALSE, CampusLife_EventScript_End
	closemessage
	fadescreen FADE_TO_BLACK
	delay 30
	fadescreen FADE_FROM_BLACK
	special CampusLife_HangoutScene
	msgbox gCampusLifeText, MSGBOX_DEFAULT
	msgbox CampusLife_Text_HangoutWhatDo, MSGBOX_DEFAULT
	call_if_eq VAR_0x8006, 2, CampusLife_EventScript_PushHoldHand
	call_if_ne VAR_0x8006, 2, CampusLife_EventScript_PushSuggest
	dynmultipush CampusLife_Text_HangJoke, CAMPUS_TONE_OUTGOING
	dynmultipush CampusLife_Text_HangDreams, CAMPUS_TONE_IMAGINATIVE
	dynmultipush CampusLife_Text_HangListen, CAMPUS_TONE_RESERVED
	dynmultistack 0, 0, TRUE, 4, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	copyvar VAR_0x8005, VAR_RESULT
	special CampusLife_HangoutChoice
	msgbox gCampusLifeText, MSGBOX_DEFAULT
	goto CampusLife_EventScript_End
	end

@ VAR_0x8006 = hangout type from the menu (2 = date). Holding hands is only offered on dates.
CampusLife_EventScript_PushHoldHand::
	dynmultipush CampusLife_Text_HangHoldHand, CAMPUS_TONE_SPONTANEOUS
	return

CampusLife_EventScript_PushSuggest::
	dynmultipush CampusLife_Text_HangSuggest, CAMPUS_TONE_SPONTANEOUS
	return

CampusLife_EventScript_Feelings::
	special CampusLife_Feelings
	msgbox gCampusLifeText, MSGBOX_DEFAULT
	goto CampusLife_EventScript_End
	end

@ ---------------------------------------------------------------------------
@ Special events: one per student every two badges (VAR_RESULT = tier 1-4), at most one a day, and only at
@ the student's track building (see CampusLife_Greet). Each sets VAR_0x8005 to the tone of the player's
@ answer, calls CampusLife_EventScript_EventReaction (their reaction to it), shows its closing line, then
@ goes to CampusLife_EventScript_FinishEvent.
@ ---------------------------------------------------------------------------

CampusLife_EventScript_SpecialEvent::
	switch VAR_0x8004
	case CAMPUS_STUDENT_RESEARCHER, CampusLife_EventScript_ResearcherEvent
	case CAMPUS_STUDENT_JOURNALIST, CampusLife_EventScript_JournalistEvent
	case CAMPUS_STUDENT_NURSE, CampusLife_EventScript_NurseEvent
	goto CampusLife_EventScript_BattlerEvent
	end

CampusLife_EventScript_EventReaction::
	special CampusLife_CompleteEvent
	msgbox gCampusLifeText, MSGBOX_DEFAULT
	return

@ The romance line after a final event, if you're together; then the bond narration (in _End).
CampusLife_EventScript_FinishEvent::
	special CampusLife_EventAfterword
	goto_if_eq VAR_RESULT, FALSE, CampusLife_EventScript_End
	msgbox gCampusLifeText, MSGBOX_DEFAULT
	goto CampusLife_EventScript_End
	end

CampusLife_EventScript_ChooseTone::
	dynmultistack 0, 0, TRUE, 3, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	copyvar VAR_0x8005, VAR_RESULT
	return

@ ---- Researcher ----
CampusLife_EventScript_ResearcherEvent::
	switch VAR_RESULT
	case 1, CampusLife_EventScript_Researcher1
	case 2, CampusLife_EventScript_Researcher2
	case 3, CampusLife_EventScript_Researcher3
	goto CampusLife_EventScript_Researcher4
	end

CampusLife_EventScript_Researcher1::
	msgbox CampusLife_Text_Researcher1, MSGBOX_DEFAULT
	dynmultipush CampusLife_Text_R1_Together, CAMPUS_TONE_COOPERATIVE
	dynmultipush CampusLife_Text_R1_Data, CAMPUS_TONE_LOGICAL
	dynmultipush CampusLife_Text_R1_Sense, CAMPUS_TONE_IMAGINATIVE
	call CampusLife_EventScript_ChooseTone
	call CampusLife_EventScript_EventReaction
	msgbox CampusLife_Text_Researcher1End, MSGBOX_DEFAULT
	goto CampusLife_EventScript_FinishEvent
	end

CampusLife_EventScript_Researcher2::
	msgbox CampusLife_Text_Researcher2, MSGBOX_DEFAULT
	dynmultipush CampusLife_Text_R2_Heart, CAMPUS_TONE_SPONTANEOUS
	dynmultipush CampusLife_Text_R2_Plan, CAMPUS_TONE_PLANNED
	dynmultipush CampusLife_Text_R2_Regret, CAMPUS_TONE_RESERVED
	call CampusLife_EventScript_ChooseTone
	call CampusLife_EventScript_EventReaction
	msgbox CampusLife_Text_Researcher2End, MSGBOX_DEFAULT
	goto CampusLife_EventScript_FinishEvent
	end

CampusLife_EventScript_Researcher3::
	msgbox CampusLife_Text_Researcher3, MSGBOX_DEFAULT
	dynmultipush CampusLife_Text_Debate_Pro, CAMPUS_TONE_COMPETITIVE
	dynmultipush CampusLife_Text_Debate_Fun, CAMPUS_TONE_OUTGOING
	dynmultipush CampusLife_Text_Debate_Both, CAMPUS_TONE_COOPERATIVE
	call CampusLife_EventScript_ChooseTone
	call CampusLife_EventScript_EventReaction
	msgbox CampusLife_Text_Researcher3End, MSGBOX_DEFAULT
	goto CampusLife_EventScript_FinishEvent
	end

CampusLife_EventScript_Researcher4::
	msgbox CampusLife_Text_Researcher4, MSGBOX_DEFAULT
	dynmultipush CampusLife_Text_FrontRow, CAMPUS_TONE_OUTGOING
	dynmultipush CampusLife_Text_CheerQuietly, CAMPUS_TONE_RESERVED
	call CampusLife_EventScript_ChooseTone
	call CampusLife_EventScript_EventReaction
	msgbox CampusLife_Text_Researcher4End, MSGBOX_DEFAULT
	goto CampusLife_EventScript_FinishEvent
	end

@ ---- Journalist ----
CampusLife_EventScript_JournalistEvent::
	switch VAR_RESULT
	case 1, CampusLife_EventScript_Journalist1
	case 2, CampusLife_EventScript_Journalist2
	case 3, CampusLife_EventScript_Journalist3
	goto CampusLife_EventScript_Journalist4
	end

@ The campus paper profiles the player, using the interview word picker.
CampusLife_EventScript_Journalist1::
	msgbox CampusLife_Text_Journalist1, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	special CampusLife_OpenWordPicker
	waitstate
	special CampusLife_GetWordTone
	special CampusLife_SetSpeaker
	goto_if_eq VAR_0x8005, CAMPUS_TONE_NONE, CampusLife_EventScript_Journalist1Plain
	msgbox CampusLife_Text_Journalist1Quote, MSGBOX_DEFAULT
	call CampusLife_EventScript_EventReaction
	goto CampusLife_EventScript_FinishEvent
	end

CampusLife_EventScript_Journalist1Plain::
	msgbox CampusLife_Text_Journalist1NoQuote, MSGBOX_DEFAULT
	call CampusLife_EventScript_EventReaction
	goto CampusLife_EventScript_FinishEvent
	end

CampusLife_EventScript_Journalist2::
	msgbox CampusLife_Text_Journalist2, MSGBOX_DEFAULT
	dynmultipush CampusLife_Text_J2_Truth, CAMPUS_TONE_LOGICAL
	dynmultipush CampusLife_Text_J2_TalkFirst, CAMPUS_TONE_COOPERATIVE
	dynmultipush CampusLife_Text_J2_RunIt, CAMPUS_TONE_COMPETITIVE
	call CampusLife_EventScript_ChooseTone
	call CampusLife_EventScript_EventReaction
	msgbox CampusLife_Text_Journalist2End, MSGBOX_DEFAULT
	goto CampusLife_EventScript_FinishEvent
	end

CampusLife_EventScript_Journalist3::
	msgbox CampusLife_Text_Journalist3, MSGBOX_DEFAULT
	dynmultipush CampusLife_Text_J3_Protect, CAMPUS_TONE_RESERVED
	dynmultipush CampusLife_Text_J3_Proof, CAMPUS_TONE_PLANNED
	dynmultipush CampusLife_Text_Gut, CAMPUS_TONE_IMAGINATIVE
	call CampusLife_EventScript_ChooseTone
	call CampusLife_EventScript_EventReaction
	msgbox CampusLife_Text_Journalist3End, MSGBOX_DEFAULT
	goto CampusLife_EventScript_FinishEvent
	end

CampusLife_EventScript_Journalist4::
	msgbox CampusLife_Text_Journalist4, MSGBOX_DEFAULT
	dynmultipush CampusLife_Text_J4_GoAhead, CAMPUS_TONE_OUTGOING
	dynmultipush CampusLife_Text_J4_KeepSmall, CAMPUS_TONE_RESERVED
	call CampusLife_EventScript_ChooseTone
	call CampusLife_EventScript_EventReaction
	msgbox CampusLife_Text_Journalist4End, MSGBOX_DEFAULT
	goto CampusLife_EventScript_FinishEvent
	end

@ ---- Nurse ----
CampusLife_EventScript_NurseEvent::
	switch VAR_RESULT
	case 1, CampusLife_EventScript_Nurse1
	case 2, CampusLife_EventScript_Nurse2
	case 3, CampusLife_EventScript_Nurse3
	goto CampusLife_EventScript_Nurse4
	end

CampusLife_EventScript_Nurse1::
	msgbox CampusLife_Text_Nurse1, MSGBOX_DEFAULT
	dynmultipush CampusLife_Text_N1_GotIt, CAMPUS_TONE_COOPERATIVE
	dynmultipush CampusLife_Text_N1_Steps, CAMPUS_TONE_LOGICAL
	dynmultipush CampusLife_Text_N1_Hum, CAMPUS_TONE_IMAGINATIVE
	call CampusLife_EventScript_ChooseTone
	call CampusLife_EventScript_EventReaction
	msgbox CampusLife_Text_Nurse1End, MSGBOX_DEFAULT
	goto CampusLife_EventScript_FinishEvent
	end

CampusLife_EventScript_Nurse2::
	msgbox CampusLife_Text_Nurse2, MSGBOX_DEFAULT
	dynmultipush CampusLife_Text_N2_Quiz, CAMPUS_TONE_PLANNED
	dynmultipush CampusLife_Text_N2_Crush, CAMPUS_TONE_COMPETITIVE
	dynmultipush CampusLife_Text_N2_Break, CAMPUS_TONE_SPONTANEOUS
	call CampusLife_EventScript_ChooseTone
	call CampusLife_EventScript_EventReaction
	msgbox CampusLife_Text_Nurse2End, MSGBOX_DEFAULT
	goto CampusLife_EventScript_FinishEvent
	end

CampusLife_EventScript_Nurse3::
	msgbox CampusLife_Text_Nurse3, MSGBOX_DEFAULT
	dynmultipush CampusLife_Text_N3_Stronger, CAMPUS_TONE_COMPETITIVE
	dynmultipush CampusLife_Text_N3_Health, CAMPUS_TONE_COOPERATIVE
	dynmultipush CampusLife_Text_N3_Trust, CAMPUS_TONE_IMAGINATIVE
	call CampusLife_EventScript_ChooseTone
	call CampusLife_EventScript_EventReaction
	msgbox CampusLife_Text_Nurse3End, MSGBOX_DEFAULT
	goto CampusLife_EventScript_FinishEvent
	end

CampusLife_EventScript_Nurse4::
	msgbox CampusLife_Text_Nurse4, MSGBOX_DEFAULT
	dynmultipush CampusLife_Text_N4_Visit, CAMPUS_TONE_OUTGOING
	dynmultipush CampusLife_Text_N4_Miss, CAMPUS_TONE_RESERVED
	call CampusLife_EventScript_ChooseTone
	call CampusLife_EventScript_EventReaction
	msgbox CampusLife_Text_Nurse4End, MSGBOX_DEFAULT
	goto CampusLife_EventScript_FinishEvent
	end

@ ---- Battler ----
CampusLife_EventScript_BattlerEvent::
	switch VAR_RESULT
	case 1, CampusLife_EventScript_Battler1
	case 2, CampusLife_EventScript_Battler2
	case 3, CampusLife_EventScript_Battler3
	goto CampusLife_EventScript_Battler4
	end

CampusLife_EventScript_Battler1::
	msgbox CampusLife_Text_Battler1, MSGBOX_DEFAULT
	dynmultipush CampusLife_Text_B1_TrainTogether, CAMPUS_TONE_COOPERATIVE
	dynmultipush CampusLife_Text_B1_Crush, CAMPUS_TONE_COMPETITIVE
	dynmultipush CampusLife_Text_B1_Rest, CAMPUS_TONE_PLANNED
	call CampusLife_EventScript_ChooseTone
	call CampusLife_EventScript_EventReaction
	msgbox CampusLife_Text_Battler1End, MSGBOX_DEFAULT
	goto CampusLife_EventScript_FinishEvent
	end

CampusLife_EventScript_Battler2::
	msgbox CampusLife_Text_Battler2, MSGBOX_DEFAULT
	dynmultipush CampusLife_Text_B2_Bond, CAMPUS_TONE_OUTGOING
	dynmultipush CampusLife_Text_B2_Rules, CAMPUS_TONE_LOGICAL
	dynmultipush CampusLife_Text_B2_Listen, CAMPUS_TONE_COOPERATIVE
	call CampusLife_EventScript_ChooseTone
	call CampusLife_EventScript_EventReaction
	msgbox CampusLife_Text_Battler2End, MSGBOX_DEFAULT
	goto CampusLife_EventScript_FinishEvent
	end

CampusLife_EventScript_Battler3::
	msgbox CampusLife_Text_Battler3, MSGBOX_DEFAULT
	dynmultipush CampusLife_Text_B3_TakeIt, CAMPUS_TONE_COMPETITIVE
	dynmultipush CampusLife_Text_B3_CheckOnHim, CAMPUS_TONE_COOPERATIVE
	dynmultipush CampusLife_Text_B3_SleepOnIt, CAMPUS_TONE_PLANNED
	call CampusLife_EventScript_ChooseTone
	call CampusLife_EventScript_EventReaction
	msgbox CampusLife_Text_Battler3End, MSGBOX_DEFAULT
	goto CampusLife_EventScript_FinishEvent
	end

CampusLife_EventScript_Battler4::
	msgbox CampusLife_Text_Battler4, MSGBOX_DEFAULT
	dynmultipush CampusLife_Text_B4_There, CAMPUS_TONE_OUTGOING
	dynmultipush CampusLife_Text_B4_Rival, CAMPUS_TONE_COMPETITIVE
	call CampusLife_EventScript_ChooseTone
	call CampusLife_EventScript_EventReaction
	msgbox CampusLife_Text_Battler4End, MSGBOX_DEFAULT
	goto CampusLife_EventScript_FinishEvent
	end

@ ---------------------------------------------------------------------------
@ After-class discussion (lecture hall). VAR_0x8004 = class just finished.
@ ---------------------------------------------------------------------------

CampusLife_EventScript_ClassDiscussion::
	special CampusLife_ClassDiscussion
	goto_if_eq VAR_RESULT, FALSE, CampusLife_EventScript_ClassDiscussionNone
	msgbox gCampusLifeText, MSGBOX_DEFAULT
	dynmultipush CampusLife_Text_Class_Together, CAMPUS_TONE_COOPERATIVE
	dynmultipush CampusLife_Text_Class_Race, CAMPUS_TONE_COMPETITIVE
	dynmultipush CampusLife_Text_Class_Myself, CAMPUS_TONE_RESERVED
	dynmultistack 0, 0, TRUE, 3, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	copyvar VAR_0x8005, VAR_RESULT
	special CampusLife_ClassResponse
	copyvar VAR_0x8004, VAR_0x8007
	special CampusLife_SetSpeaker
	msgbox gCampusLifeText, MSGBOX_DEFAULT
	call CampusLife_EventScript_ShowNarration
CampusLife_EventScript_ClassDiscussionNone::
	return

@ ---------------------------------------------------------------------------
@ Menu and shared text
@ ---------------------------------------------------------------------------

CampusLife_Text_OptTalk:
	.string "Talk$"
CampusLife_Text_OptGift:
	.string "Give a gift$"
CampusLife_Text_OptHangOut:
	.string "Hang out$"
CampusLife_Text_OptDate:
	.string "Ask on a date$"
CampusLife_Text_OptFeelings:
	.string "How do you feel?$"
CampusLife_Text_OptBye:
	.string "See you later$"

CampusLife_Text_Bye:
	.string "See you around, {PLAYER}!$"

CampusLife_Text_GiftCancelled:
	.string "Changed your mind? That's okay.\n"
	.string "It's the thought that counts!$"

CampusLife_Text_HangoutWhatDo:
	.string "What do you do?$"
CampusLife_Text_HangHoldHand:
	.string "Take their hand$"
CampusLife_Text_HangSuggest:
	.string "Suggest something new$"
CampusLife_Text_HangJoke:
	.string "Make them laugh$"
CampusLife_Text_HangDreams:
	.string "Talk about dreams$"
CampusLife_Text_HangListen:
	.string "Just listen$"

CampusLife_Text_Class_Together:
	.string "Let's study together.$"
CampusLife_Text_Class_Race:
	.string "Race you to an A.$"
CampusLife_Text_Class_Myself:
	.string "I'll figure it out.$"

CampusLife_Text_Debate_Pro:
	.string "It's a real profession.$"
CampusLife_Text_Debate_Fun:
	.string "It's for the fans.$"
CampusLife_Text_Debate_Both:
	.string "It can be both.$"
CampusLife_Text_Gut:
	.string "What does your gut say?$"
CampusLife_Text_FrontRow:
	.string "Front row, obviously.$"
CampusLife_Text_CheerQuietly:
	.string "I'll cheer quietly.$"

@ ---- Researcher events ----
CampusLife_Text_Researcher1:
	.string "{PLAYER}! Come look.\p"
	.string "The WINGULL over the garden fly in\n"
	.string "circles right before it rains.\p"
	.string "Every single time. My advisor says\n"
	.string "it's a coincidence.\p"
	.string "What do you think we should do?$"
CampusLife_Text_R1_Together:
	.string "Let's track it together.$"
CampusLife_Text_R1_Data:
	.string "Get hard data first.$"
CampusLife_Text_R1_Sense:
	.string "They sense something.$"
CampusLife_Text_Researcher1End:
	.string "I'm writing this down.\p"
	.string "If I'm right, you're going in the\n"
	.string "acknowledgments.$"

CampusLife_Text_Researcher2:
	.string "My advisor wants me in\n"
	.string "the lab full time next year.\p"
	.string "But the field is where POKéMON\n"
	.string "actually live.\p"
	.string "Safe path, or the one I love?\n"
	.string "What would you do?$"
CampusLife_Text_R2_Heart:
	.string "Follow your heart.$"
CampusLife_Text_R2_Plan:
	.string "Make a plan for both.$"
CampusLife_Text_R2_Regret:
	.string "What would you regret?$"
CampusLife_Text_Researcher2End:
	.string "…Yeah. I needed\n"
	.string "somebody to say it out loud.$"

CampusLife_Text_Researcher3:
	.string "The BATTLER kids keep\n"
	.string "saying battling is a real science.\p"
	.string "I say it's entertainment with extra\n"
	.string "steps. We've been arguing for days.\p"
	.string "Settle it. Whose side are you on?$"
CampusLife_Text_Researcher3End:
	.string "Huh. I'll bring that up\n"
	.string "at the next debate night.$"

CampusLife_Text_Researcher4:
	.string "My paper got accepted!\n"
	.string "The WINGULL one!\p"
	.string "You helped with that, you know.\p"
	.string "Will you come to the presentation?$"
CampusLife_Text_Researcher4End:
	.string "Promise you'll read it,\n"
	.string "too. Even the boring parts.\p"
	.string "When I'm out doing fieldwork,\n"
	.string "I'll send you postcards.$"

@ ---- Journalist events ----
CampusLife_Text_Journalist1:
	.string "{PLAYER}! I'm writing a\n"
	.string "profile on you for the campus paper!\p"
	.string "You're kind of a big deal around\n"
	.string "here. Interview time!\p"
	.string "One word. What drives you?$"
CampusLife_Text_Journalist1Quote:
	.string "“{STR_VAR_2}.”\n"
	.string "That's my headline!$"
CampusLife_Text_Journalist1NoQuote:
	.string "No comment, huh?\n"
	.string "Fine. I'll write it mysterious.$"

CampusLife_Text_Journalist2:
	.string "I found out a GYM\n"
	.string "apprentice cheated at a tournament.\p"
	.string "Running the story would get me\n"
	.string "noticed. But it'd wreck them.\p"
	.string "What should I do?$"
CampusLife_Text_J2_Truth:
	.string "The truth matters.$"
CampusLife_Text_J2_TalkFirst:
	.string "Talk to them first.$"
CampusLife_Text_J2_RunIt:
	.string "Run it. That's the job.$"
CampusLife_Text_Journalist2End:
	.string "Okay. Okay. I know what\n"
	.string "I'm going to write.$"

CampusLife_Text_Journalist3:
	.string "Someone at the STEAM PLANT says\n"
	.string "it dumps runoff into WILLOW LAKE.\p"
	.string "They'll only talk if I keep their\n"
	.string "name out of it.\p"
	.string "My editor says no name, no story.\n"
	.string "What would you do?$"
CampusLife_Text_J3_Protect:
	.string "Protect your source.$"
CampusLife_Text_J3_Proof:
	.string "Dig up more proof.$"
CampusLife_Text_Journalist3End:
	.string "I'm going to get this one right.\p"
	.string "And it's going in my portfolio\n"
	.string "the day I graduate. Watch me.$"

CampusLife_Text_Journalist4:
	.string "My final feature is\n"
	.string "about you. All of it.\p"
	.string "The badges, the battles, the\n"
	.string "people you've met.\p"
	.string "Can I quote you by name?$"
CampusLife_Text_J4_GoAhead:
	.string "Go ahead.$"
CampusLife_Text_J4_KeepSmall:
	.string "Keep my part small.$"
CampusLife_Text_Journalist4End:
	.string "You'll hear about it on\n"
	.string "the news someday. Watch for me.$"

@ ---- Nurse events ----
CampusLife_Text_Nurse1:
	.string "{PLAYER}, help! A\n"
	.string "ZIGZAGOON came in with a fever.\p"
	.string "I'm the only one on shift tonight.\n"
	.string "Can you hold it steady?$"
CampusLife_Text_N1_GotIt:
	.string "I've got it. Go!$"
CampusLife_Text_N1_Steps:
	.string "Tell me what to do.$"
CampusLife_Text_N1_Hum:
	.string "Hum to it. It helps.$"
CampusLife_Text_Nurse1End:
	.string "Look, its breathing's slowing down.\n"
	.string "The fever's breaking…\p"
	.string "We did it. You were\n"
	.string "amazing back there.$"

CampusLife_Text_Nurse2:
	.string "My licensing exam is\n"
	.string "next week.\p"
	.string "If I fail, I can't work in a\n"
	.string "POKéMON CENTER for a whole year.\p"
	.string "I can't sleep. I can't eat.$"
CampusLife_Text_N2_Quiz:
	.string "Let's quiz you nightly.$"
CampusLife_Text_N2_Crush:
	.string "You'll crush it.$"
CampusLife_Text_N2_Break:
	.string "Take a break first.$"
CampusLife_Text_Nurse2End:
	.string "…Okay. Breathe.\n"
	.string "I can do this.$"

CampusLife_Text_Nurse3:
	.string "The BATTLER kids keep\n"
	.string "bringing in hurt POKéMON like it's\l"
	.string "nothing.\p"
	.string "Is battling even worth it?$"
CampusLife_Text_N3_Stronger:
	.string "It makes them stronger.$"
CampusLife_Text_N3_Health:
	.string "Health comes first.$"
CampusLife_Text_N3_Trust:
	.string "It's about trust.$"
CampusLife_Text_Nurse3End:
	.string "I'm going to say that\n"
	.string "to the whole team.$"

CampusLife_Text_Nurse4:
	.string "I got my placement!\n"
	.string "A real POKéMON CENTER!\p"
	.string "If you ever come through, ask for\n"
	.string "me by name, okay?$"
CampusLife_Text_N4_Visit:
	.string "I'll visit every time.$"
CampusLife_Text_N4_Miss:
	.string "I'll miss you here.$"
CampusLife_Text_Nurse4End:
	.string "Your POKéMON will get\n"
	.string "the VIP treatment. Promise.$"

@ ---- Battler events ----
CampusLife_Text_Battler1:
	.string "MALIK called me “bench\n"
	.string "material” in front of the team.\p"
	.string "I'm going to train until I drop and\n"
	.string "crush him. Every day. All day.$"
CampusLife_Text_B1_TrainTogether:
	.string "Let's train together.$"
CampusLife_Text_B1_Crush:
	.string "Use it. Beat him!$"
CampusLife_Text_B1_Rest:
	.string "Rest. Then plan.$"
CampusLife_Text_Battler1End:
	.string "…Sorry. I needed to\n"
	.string "blow off steam. Thanks.$"

CampusLife_Text_Battler2:
	.string "The NURSE kids keep\n"
	.string "saying battling is cruel.\p"
	.string "It's not! …Is it?$"
CampusLife_Text_B2_Bond:
	.string "It's how we bond.$"
CampusLife_Text_B2_Rules:
	.string "It's a sport with rules.$"
CampusLife_Text_B2_Listen:
	.string "Hear them out, though.$"
CampusLife_Text_Battler2End:
	.string "Yeah. I'll talk to them.\n"
	.string "For real this time.$"

CampusLife_Text_Battler3:
	.string "MALIK hurt his wrist. Right\n"
	.string "before the Collegiate Cup.\p"
	.string "COACH BRIGGS wants me to take his\n"
	.string "spot. After everything he's said\l"
	.string "about me…\p"
	.string "Do I just take it?$"
CampusLife_Text_B3_TakeIt:
	.string "Take it. You earned it.$"
CampusLife_Text_B3_CheckOnHim:
	.string "Check on him first.$"
CampusLife_Text_B3_SleepOnIt:
	.string "Sleep on it.$"
CampusLife_Text_Battler3End:
	.string "A year ago I'd have just grabbed\n"
	.string "it. No questions.\p"
	.string "Guess I'm growing up. Don't tell\n"
	.string "anyone.$"

CampusLife_Text_Battler4:
	.string "Big tournament coming\n"
	.string "up. The real deal.\p"
	.string "If I make the finals… will you be\n"
	.string "there?$"
CampusLife_Text_B4_There:
	.string "Wouldn't miss it.$"
CampusLife_Text_B4_Rival:
	.string "I'll be your rival there.$"
CampusLife_Text_Battler4End:
	.string "Then I'll see you at the\n"
	.string "tournament, {PLAYER}. Count on it.$"
