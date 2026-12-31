Ridgeholt_AbramsCabin_ARHU_MapScripts::
	map_script MAP_SCRIPT_ON_FRAME_TABLE, Ridgeholt_AbramsCabin_ARHU_OnFrame
	.byte 0

Ridgeholt_AbramsCabin_ARHU_OnFrame:
	map_script_2 VAR_RIDGEHOLT_STATE, 0, Ridgeholt_AbramsCabin_ARHU_EventScript_VictoriaArrives
	.2byte 0

@ ABRAMS hasn't left the cabin in weeks: his HERDIER is sick and he was waiting on VICTORIA's medicine.
@ She got here first. If the player missed MIRA or WESTIN on the mountain, VICTORIA is worried about them.
@ ABRAMS meets the player and has no choice but to open the yard.
Ridgeholt_AbramsCabin_ARHU_EventScript_VictoriaArrives::
	lockall
	applymovement LOCALID_PLAYER, Common_Movement_FaceUp
	waitmovement 0
	msgbox Ridgeholt_AbramsCabin_ARHU_Text_EasyGirl, MSGBOX_DEFAULT
	closemessage
	playmoncry SPECIES_HERDIER, CRY_MODE_WEAK
	waitmoncry
	msgbox Ridgeholt_AbramsCabin_ARHU_Text_NineDays, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_RIDGEHOLT_CABIN_VICTORIA, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_RIDGEHOLT_CABIN_VICTORIA, Common_Movement_FaceDown
	waitmovement 0
	msgbox Ridgeholt_AbramsCabin_ARHU_Text_YouMadeItUp, MSGBOX_DEFAULT
	goto_if_unset FLAG_GENEVIEVE_FOUND_MIRA, Ridgeholt_AbramsCabin_ARHU_EventScript_MiraMissing
	goto_if_unset FLAG_GENEVIEVE_FOUND_WESTIN, Ridgeholt_AbramsCabin_ARHU_EventScript_WestinMissing
	msgbox Ridgeholt_AbramsCabin_ARHU_Text_AllAccountedFor, MSGBOX_DEFAULT
	goto Ridgeholt_AbramsCabin_ARHU_EventScript_AbramsSpeaks

Ridgeholt_AbramsCabin_ARHU_EventScript_MiraMissing::
	goto_if_unset FLAG_GENEVIEVE_FOUND_WESTIN, Ridgeholt_AbramsCabin_ARHU_EventScript_BothMissing
	msgbox Ridgeholt_AbramsCabin_ARHU_Text_MiraMissing, MSGBOX_DEFAULT
	goto Ridgeholt_AbramsCabin_ARHU_EventScript_Worried

Ridgeholt_AbramsCabin_ARHU_EventScript_WestinMissing::
	msgbox Ridgeholt_AbramsCabin_ARHU_Text_WestinMissing, MSGBOX_DEFAULT
	goto Ridgeholt_AbramsCabin_ARHU_EventScript_Worried

Ridgeholt_AbramsCabin_ARHU_EventScript_BothMissing::
	msgbox Ridgeholt_AbramsCabin_ARHU_Text_BothMissing, MSGBOX_DEFAULT
Ridgeholt_AbramsCabin_ARHU_EventScript_Worried::
	msgbox Ridgeholt_AbramsCabin_ARHU_Text_RangersSearching, MSGBOX_DEFAULT
Ridgeholt_AbramsCabin_ARHU_EventScript_AbramsSpeaks::
	closemessage
	applymovement LOCALID_RIDGEHOLT_CABIN_ABRAMS, Common_Movement_FaceDown
	waitmovement 0
	msgbox Ridgeholt_AbramsCabin_ARHU_Text_MostFolks, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_RIDGEHOLT_CABIN_VICTORIA, Common_Movement_FaceLeft
	waitmovement 0
	msgbox Ridgeholt_AbramsCabin_ARHU_Text_RulesAreRules, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_RIDGEHOLT_CABIN_ABRAMS, Common_Movement_FaceRight
	waitmovement 0
	msgbox Ridgeholt_AbramsCabin_ARHU_Text_IWroteThem, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_RIDGEHOLT_CABIN_ABRAMS, Common_Movement_FaceDown
	waitmovement 0
	msgbox Ridgeholt_AbramsCabin_ARHU_Text_YardIsOpen, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_RIDGEHOLT_CABIN_ABRAMS
	setflag FLAG_HIDE_RIDGEHOLT_CABIN_ABRAMS
	setflag FLAG_HIDE_RIDGEHOLT_GYM_BLOCKER
	setvar VAR_RIDGEHOLT_STATE, 1
	playse SE_EXIT
	delay 30
	fadescreen FADE_FROM_BLACK
	applymovement LOCALID_RIDGEHOLT_CABIN_VICTORIA, Common_Movement_FaceDown
	waitmovement 0
	msgbox Ridgeholt_AbramsCabin_ARHU_Text_GentlerThanHeSounds, MSGBOX_DEFAULT
	releaseall
	end

Ridgeholt_AbramsCabin_ARHU_EventScript_Abrams::
	lock
	faceplayer
	msgbox Ridgeholt_AbramsCabin_ARHU_Text_YardIsOpen, MSGBOX_DEFAULT
	release
	end

Ridgeholt_AbramsCabin_ARHU_EventScript_Victoria::
	lock
	faceplayer
	goto_if_ge VAR_RIDGEHOLT_STATE, 2, Ridgeholt_AbramsCabin_ARHU_EventScript_VictoriaAfterBadge
	msgbox Ridgeholt_AbramsCabin_ARHU_Text_VictoriaHint, MSGBOX_DEFAULT
	release
	end

Ridgeholt_AbramsCabin_ARHU_EventScript_VictoriaAfterBadge::
	msgbox Ridgeholt_AbramsCabin_ARHU_Text_VictoriaAfterBadge, MSGBOX_DEFAULT
	release
	end

Ridgeholt_AbramsCabin_ARHU_EventScript_Herdier::
	lock
	goto_if_ge VAR_RIDGEHOLT_STATE, 2, Ridgeholt_AbramsCabin_ARHU_EventScript_HerdierBetter
	playmoncry SPECIES_HERDIER, CRY_MODE_WEAK
	waitmoncry
	msgbox Ridgeholt_AbramsCabin_ARHU_Text_HerdierSick, MSGBOX_DEFAULT
	release
	end

Ridgeholt_AbramsCabin_ARHU_EventScript_HerdierBetter::
	faceplayer
	playmoncry SPECIES_HERDIER, CRY_MODE_NORMAL
	waitmoncry
	msgbox Ridgeholt_AbramsCabin_ARHU_Text_HerdierBetter, MSGBOX_DEFAULT
	release
	end

Ridgeholt_AbramsCabin_ARHU_Text_EasyGirl:
	.string "VICTORIA: Easy, girl. Easy...\n"
	.string "There. All of it. Good.$"

Ridgeholt_AbramsCabin_ARHU_Text_NineDays:
	.string "ABRAMS: Nine days she wouldn't eat.\p"
	.string "I wasn't going to leave her to go\n"
	.string "swing an axe for an audience.\p"
	.string "VICTORIA: That's why I carried it up\n"
	.string "myself. Ranger's orders.\p"
	.string "ABRAMS: ...You always say that.\p"
	.string "VICTORIA: And you always make me\n"
	.string "climb the whole mountain.$"

Ridgeholt_AbramsCabin_ARHU_Text_YouMadeItUp:
	.string "VICTORIA: {PLAYER}! You made it up.\n"
	.string "In one piece, even.$"

Ridgeholt_AbramsCabin_ARHU_Text_AllAccountedFor:
	.string "And you found MIRA and WESTIN on the\n"
	.string "way? Both of them?\p"
	.string "...Good. Then all three of\n"
	.string "TANGLEWOOD's kids are accounted for.\p"
	.string "He'll sleep tonight. So will I.$"

Ridgeholt_AbramsCabin_ARHU_Text_MiraMissing:
	.string "TANGLEWOOD asked me to keep an eye on\n"
	.string "three of you. WESTIN came through.\p"
	.string "But MIRA... Nobody's seen her since\n"
	.string "the split in the trail.$"

Ridgeholt_AbramsCabin_ARHU_Text_WestinMissing:
	.string "TANGLEWOOD asked me to keep an eye on\n"
	.string "three of you. MIRA checked in.\p"
	.string "But WESTIN... Nobody's seen him since\n"
	.string "the Deep Pass.$"

Ridgeholt_AbramsCabin_ARHU_Text_BothMissing:
	.string "TANGLEWOOD asked me to keep an eye on\n"
	.string "three of you.\p"
	.string "You're the only one who's checked in.\p"
	.string "MIRA. WESTIN. Nobody's seen either of\n"
	.string "them since the split.$"

Ridgeholt_AbramsCabin_ARHU_Text_RangersSearching:
	.string "My rangers are combing the mountain.\n"
	.string "They know these trails better than\l"
	.string "anyone. If they're up here, we'll\l"
	.string "find them.\p"
	.string "...They're tougher than they look.\n"
	.string "I keep telling myself that.$"

Ridgeholt_AbramsCabin_ARHU_Text_MostFolks:
	.string "ABRAMS: So this is one of\n"
	.string "TANGLEWOOD's.\p"
	.string "Most folks think this mountain is\n"
	.string "the thing they need to conquer.\p"
	.string "It isn't. The mountain doesn't care\n"
	.string "if you climb it.\p"
	.string "What you beat on the way up is the\n"
	.string "part of you that wanted to turn back.\p"
	.string "...I suppose you came for a badge.$"

Ridgeholt_AbramsCabin_ARHU_Text_RulesAreRules:
	.string "VICTORIA: Rules are rules, ABRAMS.\n"
	.string "A challenger made the climb.\p"
	.string "You can't keep the yard shut just\n"
	.string "because you'd rather be in here.$"

Ridgeholt_AbramsCabin_ARHU_Text_IWroteThem:
	.string "ABRAMS: I know the rules. I wrote\n"
	.string "half of them.\p"
	.string "...Watch her for me?\p"
	.string "VICTORIA: I'm not going anywhere.$"

Ridgeholt_AbramsCabin_ARHU_Text_YardIsOpen:
	.string "ABRAMS: The TIMBER YARD is open.\p"
	.string "Fell only what you need. I'll be\n"
	.string "waiting at the far end.$"

Ridgeholt_AbramsCabin_ARHU_Text_GentlerThanHeSounds:
	.string "VICTORIA: Don't mind him. He's\n"
	.string "gentler than he sounds. Mostly.\p"
	.string "Listen. Everybody who fights me comes\n"
	.string "up here thinking burns and poison\l"
	.string "will win it for them.\p"
	.string "His team was raised on it. Status\n"
	.string "only makes them angrier.\p"
	.string "Don't fight him like you'd fight me.$"

Ridgeholt_AbramsCabin_ARHU_Text_VictoriaHint:
	.string "VICTORIA: His ZANGOOSE gets stronger\n"
	.string "when it's poisoned. His URSARING when\l"
	.string "it's burned.\p"
	.string "And that LINOONE... if it starts\n"
	.string "drumming, end it fast.$"

Ridgeholt_AbramsCabin_ARHU_Text_VictoriaAfterBadge:
	.string "VICTORIA: You beat him? ...He smiled,\n"
	.string "didn't he. I can always tell.\p"
	.string "Go on outside. I think some friends\n"
	.string "of yours just made it up the trail.$"

Ridgeholt_AbramsCabin_ARHU_Text_HerdierSick:
	.string "HERDIER thumps its tail weakly\n"
	.string "against the floorboards.$"

Ridgeholt_AbramsCabin_ARHU_Text_HerdierBetter:
	.string "HERDIER looks a lot livelier. It\n"
	.string "sniffs your hand and wags.$"
