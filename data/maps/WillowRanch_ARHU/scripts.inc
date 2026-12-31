WillowRanch_ARHU_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, WillowRanch_ARHU_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, WillowRanch_ARHU_OnFrame
	.byte 0

@ First visit: the rancher waits near the east entrance (from WILLOW WOODS), greets the player and
@ walks them to the SEED SHOP. Afterwards he stands at (15,23), beside the shop door (map.json position).
@ The POKéMON in the pen behind the DAY CARE (FLAG_TEMP_11) only show up once BETTY is home.
@ Temp flags reset on every map load, so this costs no saved flag.
WillowRanch_ARHU_OnTransition:
	call_if_unset FLAG_WILLOW_DAYCARE_BETTY_MET, WillowRanch_ARHU_EventScript_HideNurseryMons
	goto_if_set FLAG_RECEIVED_WILLOW_RANCH_BERRIES, WillowRanch_ARHU_OnTransition_End
	getplayerxy VAR_TEMP_2, VAR_TEMP_3
	goto_if_ne VAR_TEMP_2, 38, WillowRanch_ARHU_OnTransition_End
	setobjectxyperm LOCALID_WILLOW_RANCH_OLD_MAN, 32, 24
	setobjectmovementtype LOCALID_WILLOW_RANCH_OLD_MAN, MOVEMENT_TYPE_FACE_RIGHT
	setvar VAR_TEMP_1, 1
WillowRanch_ARHU_OnTransition_End:
	end

WillowRanch_ARHU_EventScript_HideNurseryMons::
	setflag FLAG_TEMP_11
	return

WillowRanch_ARHU_OnFrame:
	map_script_2 VAR_TEMP_1, 1, WillowRanch_ARHU_EventScript_RancherIntro
	.2byte 0

WillowRanch_ARHU_EventScript_RancherIntro::
	lockall
	setvar VAR_TEMP_1, 0
	playse SE_PIN
	applymovement LOCALID_WILLOW_RANCH_OLD_MAN, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox WillowRanch_ARHU_Text_RancherHoldOn, MSGBOX_DEFAULT
	closemessage
	getplayerxy VAR_TEMP_2, VAR_TEMP_3
	call_if_eq VAR_TEMP_3, 23, WillowRanch_ARHU_EventScript_RancherApproach23
	call_if_eq VAR_TEMP_3, 24, WillowRanch_ARHU_EventScript_RancherApproach24
	call_if_eq VAR_TEMP_3, 25, WillowRanch_ARHU_EventScript_RancherApproach25
	msgbox WillowRanch_ARHU_Text_RancherSeenYouBefore, MSGBOX_DEFAULT
	closemessage
	call_if_eq VAR_TEMP_3, 23, WillowRanch_ARHU_EventScript_WalkToShop23
	call_if_eq VAR_TEMP_3, 24, WillowRanch_ARHU_EventScript_WalkToShop24
	call_if_eq VAR_TEMP_3, 25, WillowRanch_ARHU_EventScript_WalkToShop25
	applymovement LOCALID_WILLOW_RANCH_OLD_MAN, Common_Movement_WalkInPlaceFasterRight
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	call WillowRanch_ARHU_EventScript_RancherGift
	setobjectmovementtype LOCALID_WILLOW_RANCH_OLD_MAN, MOVEMENT_TYPE_FACE_DOWN
	releaseall
	end

WillowRanch_ARHU_EventScript_RancherApproach23::
	applymovement LOCALID_WILLOW_RANCH_OLD_MAN, WillowRanch_ARHU_Movement_Approach23
	waitmovement 0
	return

WillowRanch_ARHU_EventScript_RancherApproach24::
	applymovement LOCALID_WILLOW_RANCH_OLD_MAN, WillowRanch_ARHU_Movement_Approach24
	waitmovement 0
	return

WillowRanch_ARHU_EventScript_RancherApproach25::
	applymovement LOCALID_WILLOW_RANCH_OLD_MAN, WillowRanch_ARHU_Movement_Approach25
	waitmovement 0
	return

@ The player trails one step behind the rancher (delay_16 = one walking step).
WillowRanch_ARHU_EventScript_WalkToShop23::
	applymovement LOCALID_WILLOW_RANCH_OLD_MAN, WillowRanch_ARHU_Movement_RancherToShop23
	applymovement LOCALID_PLAYER, WillowRanch_ARHU_Movement_PlayerToShop23
	waitmovement 0
	return

WillowRanch_ARHU_EventScript_WalkToShop24::
	applymovement LOCALID_WILLOW_RANCH_OLD_MAN, WillowRanch_ARHU_Movement_RancherToShop24
	applymovement LOCALID_PLAYER, WillowRanch_ARHU_Movement_PlayerToShop24
	waitmovement 0
	return

WillowRanch_ARHU_EventScript_WalkToShop25::
	applymovement LOCALID_WILLOW_RANCH_OLD_MAN, WillowRanch_ARHU_Movement_RancherToShop25
	applymovement LOCALID_PLAYER, WillowRanch_ARHU_Movement_PlayerToShop25
	waitmovement 0
	return

@ Talking to him without the entrance scene (e.g. arriving from WILLOW LAKE first).
WillowRanch_ARHU_EventScript_Rancher::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_WILLOW_RANCH_BERRIES, WillowRanch_ARHU_EventScript_RancherRepeat
	msgbox WillowRanch_ARHU_Text_RancherNewFace, MSGBOX_DEFAULT
	call WillowRanch_ARHU_EventScript_RancherGift
	release
	end

WillowRanch_ARHU_EventScript_RancherGift::
	msgbox WillowRanch_ARHU_Text_RancherWelcome, MSGBOX_DEFAULT
	giveitem ITEM_ORAN_BERRY, 10
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_WILLOW_RANCH_BERRIES
	msgbox WillowRanch_ARHU_Text_RancherPlanting, MSGBOX_DEFAULT
	closemessage
	return

WillowRanch_ARHU_EventScript_RancherRepeat::
	msgbox WillowRanch_ARHU_Text_RancherPlanting, MSGBOX_DEFAULT
	release
	end

@ From (32,24) to beside the player at the east entrance (38,y), y = 23-25, where the WILLOW WOODS gate lets out.
WillowRanch_ARHU_Movement_Approach23:
	walk_up
	.rept 5
	walk_right
	.endr
	step_end

WillowRanch_ARHU_Movement_Approach24:
	.rept 5
	walk_right
	.endr
	step_end

WillowRanch_ARHU_Movement_Approach25:
	walk_down
	.rept 5
	walk_right
	.endr
	step_end

@ Rancher ends at (15,23), one tile left of the shop door's front step; the player ends on (16,23),
@ right under the SEED SHOP door at (16,22).
WillowRanch_ARHU_Movement_RancherToShop23:
	.rept 22
	walk_left
	.endr
	step_end

WillowRanch_ARHU_Movement_PlayerToShop23:
	delay_16
	.rept 22
	walk_left
	.endr
	step_end

WillowRanch_ARHU_Movement_RancherToShop24:
	walk_up
	.rept 22
	walk_left
	.endr
	step_end

WillowRanch_ARHU_Movement_PlayerToShop24:
	delay_16
	walk_left
	walk_up
	.rept 21
	walk_left
	.endr
	step_end

WillowRanch_ARHU_Movement_RancherToShop25:
	walk_up
	walk_up
	.rept 22
	walk_left
	.endr
	step_end

WillowRanch_ARHU_Movement_PlayerToShop25:
	delay_16
	walk_left
	walk_up
	walk_up
	.rept 21
	walk_left
	.endr
	step_end

WillowRanch_ARHU_Text_RancherHoldOn::
	.string "Hey there! Hold on a second!$"

WillowRanch_ARHU_Text_RancherSeenYouBefore::
	.string "Hmm… Have I seen you before?\n"
	.string "…No? Must be my old eyes.\p"
	.string "Well, welcome to WILLOW RANCH!\n"
	.string "Let me show you around the ranch.\l"
	.string "Follow me!$"

WillowRanch_ARHU_Text_RancherNewFace::
	.string "Hmm… Have I seen you before?\n"
	.string "…No? Must be my old eyes.\p"
	.string "Well, welcome to WILLOW RANCH!$"

WillowRanch_ARHU_Text_RancherWelcome::
	.string "Here, a welcome gift.\n"
	.string "10 ORAN BERRIES, on the house!$"

WillowRanch_ARHU_Text_RancherPlanting::
	.string "That's the SEED SHOP. She sells\n"
	.string "berries, honey and such.\p"
	.string "You can get a WAILMER PAIL from one\n"
	.string "of the ladies inside. You need it\l"
	.string "so you can plant too.\p"
	.string "To plant, stand at the soft soil,\n"
	.string "choose a berry, and water it daily\l"
	.string "with the pail.\p"
	.string "The DAY CARE is east of the shop.\n"
	.string "Birds flock to WILLOW LAKE up north.\p"
	.string "Every POKéMON on this ranch is\n"
	.string "one of a kind, just like you.$"

WillowRanch_ARHU_EventScript_DayCareSign::
	msgbox WillowRanch_ARHU_Text_DayCareSign, MSGBOX_SIGN
	end

WillowRanch_ARHU_Text_DayCareSign::
	.string "WILLOW RANCH DAY CARE$"

WillowRanch_ARHU_EventScript_DirectionsSign::
	msgbox WillowRanch_ARHU_Text_Directions, MSGBOX_SIGN
	end

WillowRanch_ARHU_Text_Directions::
	.string "EAST: WILLOW WOODS\n"
	.string "NORTH: WILLOW LAKE$"
