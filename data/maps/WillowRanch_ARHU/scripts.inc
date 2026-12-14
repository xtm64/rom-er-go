WillowRanch_ARHU_MapScripts::
	.byte 0

WillowRanch_ARHU_EventScript_Rancher::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_WILLOW_RANCH_BERRIES, WillowRanch_ARHU_EventScript_RancherRepeat
	msgbox WillowRanch_ARHU_Text_RancherWelcome, MSGBOX_DEFAULT
	giveitem ITEM_ORAN_BERRY, 10
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_WILLOW_RANCH_BERRIES
	msgbox WillowRanch_ARHU_Text_RancherFollowMe, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_WILLOW_RANCH_OLD_MAN, WillowRanch_ARHU_Movement_RancherToShop
	waitmovement 0
	msgbox WillowRanch_ARHU_Text_RancherPlanting, MSGBOX_DEFAULT
	release
	end

WillowRanch_ARHU_EventScript_RancherRepeat::
	msgbox WillowRanch_ARHU_Text_RancherPlanting, MSGBOX_DEFAULT
	release
	end

WillowRanch_ARHU_Movement_RancherToShop:
	walk_up
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	face_down
	step_end

WillowRanch_ARHU_Text_RancherWelcome::
	.string "Well now, a new face!\n"
	.string "Welcome to WILLOW RANCH.\p"
	.string "Here, a welcome gift.\n"
	.string "10 ORAN BERRIES, on the house!$"

WillowRanch_ARHU_Text_RancherFollowMe::
	.string "Walk with me.\n"
	.string "I'll take you to the seed seller.$"

WillowRanch_ARHU_Text_RancherPlanting::
	.string "That's the SEED SHOP. She sells\n"
	.string "berries, and honey and such.\p"
	.string "To plant, stand at the soft soil,\n"
	.string "choose a berry, and water it daily\l"
	.string "with a WAILMER PAIL.\p"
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
