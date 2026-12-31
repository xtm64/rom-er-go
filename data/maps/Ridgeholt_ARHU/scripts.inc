Ridgeholt_ARHU_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Ridgeholt_ARHU_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, Ridgeholt_ARHU_OnFrame
	.byte 0

@ RIDGEHOLT: the logging camp on the GENEVIEVE peak (layout from Pewter City).
@ MIRA, WESTIN and ABSOL are only shown for the scene after ABRAMS is beaten (VAR_RIDGEHOLT_STATE 2).
Ridgeholt_ARHU_OnTransition:
	setflag FLAG_HIDE_RIDGEHOLT_MIRA_WESTIN
	call_if_eq VAR_RIDGEHOLT_STATE, 2, Ridgeholt_ARHU_EventScript_ShowFriends
	end

Ridgeholt_ARHU_EventScript_ShowFriends::
	clearflag FLAG_HIDE_RIDGEHOLT_MIRA_WESTIN
	return

Ridgeholt_ARHU_OnFrame:
	map_script_2 VAR_RIDGEHOLT_STATE, 2, Ridgeholt_ARHU_EventScript_FriendsScene
	.2byte 0

@ After the badge MIRA and WESTIN are waiting outside the yard. Each one either thanks the player
@ (found on the mountain) or admits VICTORIA's rangers had to bring them in.
Ridgeholt_ARHU_EventScript_FriendsScene::
	lockall
	applymovement LOCALID_PLAYER, Common_Movement_FaceDown
	waitmovement 0
	msgbox Ridgeholt_ARHU_Text_MiraCallsOut, MSGBOX_DEFAULT
	goto_if_set FLAG_GENEVIEVE_FOUND_MIRA, Ridgeholt_ARHU_EventScript_MiraThanks
	msgbox Ridgeholt_ARHU_Text_MiraRescued, MSGBOX_DEFAULT
	goto Ridgeholt_ARHU_EventScript_WestinTurn

Ridgeholt_ARHU_EventScript_MiraThanks::
	msgbox Ridgeholt_ARHU_Text_MiraThanks, MSGBOX_DEFAULT
	addvar VAR_BOND_MIRA, 1
Ridgeholt_ARHU_EventScript_WestinTurn::
	closemessage
	applymovement LOCALID_RIDGEHOLT_ABSOL, Common_Movement_FaceUp
	waitmovement 0
	playmoncry SPECIES_ABSOL, CRY_MODE_NORMAL
	waitmoncry
	goto_if_set FLAG_GENEVIEVE_FOUND_WESTIN, Ridgeholt_ARHU_EventScript_WestinThanks
	msgbox Ridgeholt_ARHU_Text_WestinRescued, MSGBOX_DEFAULT
	goto Ridgeholt_ARHU_EventScript_FriendsLeave

Ridgeholt_ARHU_EventScript_WestinThanks::
	msgbox Ridgeholt_ARHU_Text_WestinThanks, MSGBOX_DEFAULT
	addvar VAR_BOND_WESTIN, 1
Ridgeholt_ARHU_EventScript_FriendsLeave::
	msgbox Ridgeholt_ARHU_Text_Orion, MSGBOX_DEFAULT
	applymovement LOCALID_RIDGEHOLT_MIRA, Common_Movement_FaceRight
	waitmovement 0
	msgbox Ridgeholt_ARHU_Text_MiraToWestin, MSGBOX_DEFAULT
	applymovement LOCALID_RIDGEHOLT_WESTIN, Common_Movement_FaceLeft
	waitmovement 0
	msgbox Ridgeholt_ARHU_Text_WestinToMira, MSGBOX_DEFAULT
	applymovement LOCALID_RIDGEHOLT_MIRA, Common_Movement_FaceUp
	applymovement LOCALID_RIDGEHOLT_WESTIN, Common_Movement_FaceUp
	waitmovement 0
	msgbox Ridgeholt_ARHU_Text_SeeYou, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_RIDGEHOLT_MIRA
	removeobject LOCALID_RIDGEHOLT_WESTIN
	removeobject LOCALID_RIDGEHOLT_ABSOL
	setflag FLAG_HIDE_RIDGEHOLT_MIRA_WESTIN
	setflag FLAG_HIDE_RIDGEHOLT_CABIN_VICTORIA
	setvar VAR_RIDGEHOLT_STATE, 3
	fadescreen FADE_FROM_BLACK
	releaseall
	end

@ Only reached if the player talks to them before the scene runs (it runs on the first frame).
Ridgeholt_ARHU_EventScript_Mira::
	msgbox Ridgeholt_ARHU_Text_SeeYou, MSGBOX_NPC
	end

Ridgeholt_ARHU_EventScript_Westin::
	msgbox Ridgeholt_ARHU_Text_SeeYou, MSGBOX_NPC
	end

Ridgeholt_ARHU_EventScript_Absol::
	lock
	playmoncry SPECIES_ABSOL, CRY_MODE_NORMAL
	waitmoncry
	release
	end

@ ---------------------------------------------------------------- town
Ridgeholt_ARHU_EventScript_Sawyer::
	msgbox Ridgeholt_ARHU_Text_YardShut, MSGBOX_NPC
	end

Ridgeholt_ARHU_EventScript_EastTrailClosed::
	lockall
	msgbox Ridgeholt_ARHU_Text_EastTrailClosed, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, Common_Movement_WalkLeft
	waitmovement 0
	releaseall
	end

Ridgeholt_ARHU_EventScript_TownSign::
	msgbox Ridgeholt_ARHU_Text_TownSign, MSGBOX_SIGN
	end

Ridgeholt_ARHU_EventScript_GymSign::
	msgbox Ridgeholt_ARHU_Text_GymSign, MSGBOX_SIGN
	end

Ridgeholt_ARHU_EventScript_Lookout::
	msgbox Ridgeholt_ARHU_Text_Lookout, MSGBOX_NPC
	end

Ridgeholt_ARHU_EventScript_ContestGirl::
	msgbox Ridgeholt_ARHU_Text_ContestGirl, MSGBOX_NPC
	end

Ridgeholt_ARHU_EventScript_Woman::
	lock
	faceplayer
	goto_if_ge VAR_RIDGEHOLT_STATE, 1, Ridgeholt_ARHU_EventScript_WomanYardOpen
	msgbox Ridgeholt_ARHU_Text_WomanShutIn, MSGBOX_DEFAULT
	release
	end

Ridgeholt_ARHU_EventScript_WomanYardOpen::
	msgbox Ridgeholt_ARHU_Text_WomanYardOpen, MSGBOX_DEFAULT
	release
	end

Ridgeholt_ARHU_EventScript_BridgeBoy::
	msgbox Ridgeholt_ARHU_Text_BridgeBoy, MSGBOX_NPC
	end

Ridgeholt_ARHU_EventScript_Elder::
	msgbox Ridgeholt_ARHU_Text_Elder, MSGBOX_NPC
	end

Ridgeholt_ARHU_EventScript_Logger::
	msgbox Ridgeholt_ARHU_Text_Logger, MSGBOX_NPC
	end

@ ---------------------------------------------------------------- text
Ridgeholt_ARHU_Text_MiraCallsOut:
	.string "MIRA: {PLAYER}! Over here!\p"
	.string "We heard the whole yard cheering.\n"
	.string "You beat ABRAMS!$"

Ridgeholt_ARHU_Text_MiraThanks:
	.string "MIRA: I wouldn't be standing here if\n"
	.string "you hadn't found me in that hollow.\p"
	.string "My ankle's still mad at me. But slow\n"
	.string "was still forward, right?\p"
	.string "Thanks, {PLAYER}. Really.$"

Ridgeholt_ARHU_Text_MiraRescued:
	.string "MIRA: ...Okay, don't laugh.\p"
	.string "I tried a shortcut in the dark and\n"
	.string "rolled my ankle. VICTORIA's rangers\l"
	.string "carried me the rest of the way.\p"
	.string "On a stretcher. In front of people.\p"
	.string "Next time I'm the one doing the\n"
	.string "rescuing. Just watch.$"

Ridgeholt_ARHU_Text_WestinThanks:
	.string "WESTIN: Told you I'd find another way\n"
	.string "up.\p"
	.string "...It found the way. Not me.\p"
	.string "Back in the pass, you didn't ask a\n"
	.string "bunch of questions. Just walked with\l"
	.string "me a while.\p"
	.string "I won't forget it.$"

Ridgeholt_ARHU_Text_WestinRescued:
	.string "WESTIN: The ground gave out in the\n"
	.string "Deep Pass.\p"
	.string "Rangers found me hanging off a root\n"
	.string "with this one standing over me.\l"
	.string "Wouldn't let them near until I said\l"
	.string "it was fine.\p"
	.string "...I didn't need saving.\p"
	.string "Okay. Maybe a little.$"

Ridgeholt_ARHU_Text_Orion:
	.string "WESTIN: The silver jackets. ORION.\n"
	.string "They're still out there looking for\l"
	.string "it.\p"
	.string "Cameras. Collars. Numbers instead of\n"
	.string "names.\p"
	.string "VICTORIA says rangers are the ones\n"
	.string "who stand in the way of that.\p"
	.string "...I'm starting to get it.$"

Ridgeholt_ARHU_Text_MiraToWestin:
	.string "MIRA: Look at you, all serious.\n"
	.string "You'd make a terrible ranger.\l"
	.string "You'd never say good morning.$"

Ridgeholt_ARHU_Text_WestinToMira:
	.string "WESTIN: ...Good morning.\p"
	.string "MIRA: See? Terrible.$"

Ridgeholt_ARHU_Text_SeeYou:
	.string "MIRA: We're heading down the far side\n"
	.string "first. See you at the next badge,\l"
	.string "{PLAYER}!\p"
	.string "WESTIN: Don't get lost.$"

Ridgeholt_ARHU_Text_YardShut:
	.string "The TIMBER YARD's shut, friend.\p"
	.string "ABRAMS hasn't swung an axe in weeks.\n"
	.string "Not since his HERDIER took sick.\p"
	.string "Lamp's lit in his cabin, top of the\n"
	.string "walk, west end. But he won't come\l"
	.string "out. Not till the medicine comes up\l"
	.string "from the valley.$"

Ridgeholt_ARHU_Text_EastTrailClosed:
	.string "A ranger's sign is nailed across the\n"
	.string "trail.\p"
	.string "EAST FACE TRAIL CLOSED\n"
	.string "ROCKSLIDE. DO NOT PASS.\l"
	.string "- GENEVIEVE RANGERS$"

Ridgeholt_ARHU_Text_TownSign:
	.string "RIDGEHOLT\n"
	.string "Timber and quiet, above the clouds.$"

Ridgeholt_ARHU_Text_GymSign:
	.string "RIDGEHOLT POKéMON GYM\n"
	.string "THE TIMBER YARD\p"
	.string "LEADER: ABRAMS\n"
	.string "The axe that never rusts.$"

Ridgeholt_ARHU_Text_Lookout:
	.string "I watch for smoke from up here. Fire\n"
	.string "season's long on the GENEVIEVE.\p"
	.string "Lately I see other things. Little\n"
	.string "lights over the ridge at night.\l"
	.string "Drones. Moving in a grid.\p"
	.string "Somebody's counting this mountain.$"

Ridgeholt_ARHU_Text_ContestGirl:
	.string "The SUMMIT CONTEST is the oldest\n"
	.string "stage in the region!\p"
	.string "Well... it was. The judges can't get\n"
	.string "up the mountain with all the trails\l"
	.string "blocked.\p"
	.string "I climbed all this way to perform for\n"
	.string "a bunch of trees.$"

Ridgeholt_ARHU_Text_WomanShutIn:
	.string "My husband works the yard. Three\n"
	.string "weeks now with no work.\p"
	.string "Nobody's angry at ABRAMS, mind you.\p"
	.string "He stayed with this whole town\n"
	.string "through the big fire. If he's staying\l"
	.string "with his HERDIER now, we wait.$"

Ridgeholt_ARHU_Text_WomanYardOpen:
	.string "The yard's ringing again! You hear\n"
	.string "that?\p"
	.string "That's what RIDGEHOLT sounds like\n"
	.string "when it's alive.$"

Ridgeholt_ARHU_Text_BridgeBoy:
	.string "When I grow up I'm gonna face the\n"
	.string "sun every morning and swing an axe a\l"
	.string "thousand times, like ABRAMS!\p"
	.string "...I made it to twelve today.$"

Ridgeholt_ARHU_Text_Elder:
	.string "Folks down in the valley say ABRAMS\n"
	.string "is a hard man.\p"
	.string "Hard like heartwood. The rest of the\n"
	.string "tree rots around it, and it stays.$"

Ridgeholt_ARHU_Text_Logger:
	.string "Men in silver jackets came through\n"
	.string "last month. Wanted to put a camera on\l"
	.string "every tree on the ridge.\p"
	.string "ABRAMS said no. Just no. Didn't even\n"
	.string "set down his axe.\p"
	.string "They left. But they didn't go far.$"

Ridgeholt_ARHU_EventScript_TradingPostSign::
	msgbox Ridgeholt_ARHU_Text_TradingPostSign, MSGBOX_SIGN
	end

Ridgeholt_ARHU_EventScript_EastTrailSign::
	msgbox Ridgeholt_ARHU_Text_EastTrailSign, MSGBOX_SIGN
	end

Ridgeholt_ARHU_Text_TradingPostSign:
	.string "RIDGEHOLT TRADING POST\n"
	.string "Timber, tools and trail supplies$"

Ridgeholt_ARHU_Text_EastTrailSign:
	.string "EAST TRAIL\n"
	.string "Closed for logging. Keep out!$"
