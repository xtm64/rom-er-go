IkpeeValley_RangerLodge_ARHU_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, IkpeeValley_RangerLodge_ARHU_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, IkpeeValley_RangerLodge_ARHU_OnFrame
	.byte 0

@ If VICTORIA was somehow beaten before the address, skip it (the crowd has already gone home).
IkpeeValley_RangerLodge_ARHU_OnTransition:
	call_if_set FLAG_BADGE02_GET, IkpeeValley_RangerLodge_ARHU_EventScript_SkipAddress
	end

IkpeeValley_RangerLodge_ARHU_EventScript_SkipAddress::
	setflag FLAG_HIDE_IKPEE_LODGE_VICTORIA
	setvar VAR_IKPEE_STATE, 1
	return

IkpeeValley_RangerLodge_ARHU_OnFrame:
	map_script_2 VAR_IKPEE_STATE, 0, IkpeeValley_RangerLodge_ARHU_EventScript_Address
	.2byte 0

IkpeeValley_RangerLodge_ARHU_EventScript_Address::
	lockall
	applymovement LOCALID_PLAYER, Common_Movement_WalkUp
	waitmovement 0
	msgbox IkpeeValley_RangerLodge_ARHU_Text_CrowdHiker, MSGBOX_DEFAULT
	msgbox IkpeeValley_RangerLodge_ARHU_Text_CrowdLass, MSGBOX_DEFAULT
	applymovement LOCALID_IKPEE_LODGE_PRESTON, Common_Movement_FaceUp
	waitmovement 0
	msgbox IkpeeValley_RangerLodge_ARHU_Text_PrestonDemand, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_IKPEE_LODGE_VICTORIA, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	msgbox IkpeeValley_RangerLodge_ARHU_Text_VictoriaAddress, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_IKPEE_LODGE_PRESTON, Common_Movement_FaceLeft
	waitmovement 0
	msgbox IkpeeValley_RangerLodge_ARHU_Text_CrowdGrumble, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_IKPEE_LODGE_VICTORIA, IkpeeValley_RangerLodge_ARHU_Movement_VictoriaLeaves
	waitmovement 0
	removeobject LOCALID_IKPEE_LODGE_VICTORIA
	setflag FLAG_HIDE_IKPEE_LODGE_VICTORIA
	delay 30
	applymovement LOCALID_IKPEE_LODGE_TANGLEWOOD, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox IkpeeValley_RangerLodge_ARHU_Text_TanglewoodSpots, MSGBOX_DEFAULT
	closemessage
	getplayerxy VAR_TEMP_0, VAR_TEMP_1
	call_if_eq VAR_TEMP_0, 9, IkpeeValley_RangerLodge_ARHU_EventScript_TanglewoodWalkFar
	call_if_ne VAR_TEMP_0, 9, IkpeeValley_RangerLodge_ARHU_EventScript_TanglewoodWalkNear
	applymovement LOCALID_PLAYER, Common_Movement_FaceRight
	waitmovement 0
	msgbox IkpeeValley_RangerLodge_ARHU_Text_TanglewoodRangers, MSGBOX_DEFAULT
	closemessage
	setvar VAR_IKPEE_STATE, 1
	releaseall
	end

IkpeeValley_RangerLodge_ARHU_EventScript_TanglewoodWalkFar::
	applymovement LOCALID_IKPEE_LODGE_TANGLEWOOD, IkpeeValley_RangerLodge_ARHU_Movement_TanglewoodFar
	waitmovement 0
	return

IkpeeValley_RangerLodge_ARHU_EventScript_TanglewoodWalkNear::
	applymovement LOCALID_IKPEE_LODGE_TANGLEWOOD, IkpeeValley_RangerLodge_ARHU_Movement_TanglewoodNear
	waitmovement 0
	return

IkpeeValley_RangerLodge_ARHU_Movement_VictoriaLeaves:
	walk_up
	walk_up
	step_end

IkpeeValley_RangerLodge_ARHU_Movement_TanglewoodFar:
	walk_left
	walk_left
	walk_left
	face_left
	step_end

IkpeeValley_RangerLodge_ARHU_Movement_TanglewoodNear:
	walk_left
	walk_left
	face_left
	step_end

IkpeeValley_RangerLodge_ARHU_EventScript_Victoria::
	msgbox IkpeeValley_RangerLodge_ARHU_Text_VictoriaAddress, MSGBOX_NPC
	end

IkpeeValley_RangerLodge_ARHU_EventScript_Tanglewood::
	lock
	faceplayer
	msgbox IkpeeValley_RangerLodge_ARHU_Text_TanglewoodAfter, MSGBOX_DEFAULT
	release
	end

IkpeeValley_RangerLodge_ARHU_EventScript_Preston::
	msgbox IkpeeValley_RangerLodge_ARHU_Text_Preston, MSGBOX_NPC
	end

IkpeeValley_RangerLodge_ARHU_EventScript_CrowdHiker::
	msgbox IkpeeValley_RangerLodge_ARHU_Text_CrowdHiker, MSGBOX_NPC
	end

IkpeeValley_RangerLodge_ARHU_EventScript_CrowdLass::
	msgbox IkpeeValley_RangerLodge_ARHU_Text_CrowdLass, MSGBOX_NPC
	end

@ Captain CHIDI briefs Trainers on the crossing, but only once they hold VICTORIA's badge.
IkpeeValley_RangerLodge_ARHU_EventScript_Chidi::
	lock
	faceplayer
	goto_if_unset FLAG_BADGE02_GET, IkpeeValley_RangerLodge_ARHU_EventScript_ChidiNotYet
	goto_if_set FLAG_RECEIVED_IKPEE_LODGE_GUIDE, IkpeeValley_RangerLodge_ARHU_EventScript_ChidiRepeat
	msgbox IkpeeValley_RangerLodge_ARHU_Text_ChidiBriefing, MSGBOX_DEFAULT
	giveitem ITEM_SUPER_REPEL, 3
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	giveitem ITEM_ESCAPE_ROPE
	setflag FLAG_RECEIVED_IKPEE_LODGE_GUIDE
	msgbox IkpeeValley_RangerLodge_ARHU_Text_ChidiSendoff, MSGBOX_DEFAULT
	release
	end

IkpeeValley_RangerLodge_ARHU_EventScript_ChidiNotYet::
	msgbox IkpeeValley_RangerLodge_ARHU_Text_ChidiNotYet, MSGBOX_DEFAULT
	release
	end

IkpeeValley_RangerLodge_ARHU_EventScript_ChidiRepeat::
	msgbox IkpeeValley_RangerLodge_ARHU_Text_ChidiRepeat, MSGBOX_DEFAULT
	release
	end

IkpeeValley_RangerLodge_ARHU_EventScript_RescuedVulpix::
	lock
	playmoncry SPECIES_VULPIX, CRY_MODE_WEAK
	waitmoncry
	msgbox IkpeeValley_RangerLodge_ARHU_Text_RescuedVulpix, MSGBOX_DEFAULT
	release
	end

IkpeeValley_RangerLodge_ARHU_EventScript_Logbook::
	msgbox IkpeeValley_RangerLodge_ARHU_Text_Logbook, MSGBOX_SIGN
	end

IkpeeValley_RangerLodge_ARHU_EventScript_TrailMap::
	msgbox IkpeeValley_RangerLodge_ARHU_Text_TrailMap, MSGBOX_SIGN
	end

IkpeeValley_RangerLodge_ARHU_Text_CrowdHiker:
	.string "HIKER: Three weeks! The GENEVIEVE\n"
	.string "trail's been shut three whole weeks!$"

IkpeeValley_RangerLodge_ARHU_Text_CrowdLass:
	.string "LASS: The peak contest opens when the\n"
	.string "pass thaws. If I can't get up there,\l"
	.string "I lose my whole season!$"

IkpeeValley_RangerLodge_ARHU_Text_PrestonDemand:
	.string "PRESTON: My father donates to this\n"
	.string "lodge. Open the gate. Now.$"

IkpeeValley_RangerLodge_ARHU_Text_VictoriaAddress:
	.string "VICTORIA: Everyone. Thank you for\n"
	.string "your patience. I know it's worn thin.\p"
	.string "My name is VICTORIA. I'm a ranger,\n"
	.string "an herbalist, and the LEADER of the\l"
	.string "IKPEE VALLEY GYM.\p"
	.string "The GENEVIEVE range isn't a trail.\n"
	.string "It's alive, and it doesn't care how\l"
	.string "many badges you have.\p"
	.string "This spring three Trainers came down\n"
	.string "on stretchers. Burned. Poisoned.\l"
	.string "Lost for days in the fog.\p"
	.string "And someone has been bolting cameras\n"
	.string "into our trees. I don't know who yet.\p"
	.string "So until I do, nobody climbs who\n"
	.string "can't care for their POKéMON when the\l"
	.string "mountain turns on them.\p"
	.string "Pass my GYM. Prove you can heal what\n"
	.string "the wild breaks, and the gate is\l"
	.string "yours.\p"
	.string "That's not cruelty. That's the\n"
	.string "only promise I can make to your\l"
	.string "families. Thank you.$"

IkpeeValley_RangerLodge_ARHU_Text_CrowdGrumble:
	.string "...\p"
	.string "The crowd grumbles, but nobody\n"
	.string "argues.$"

IkpeeValley_RangerLodge_ARHU_Text_TanglewoodSpots:
	.string "PROF. TANGLEWOOD: {PLAYER}!\n"
	.string "Over here!$"

IkpeeValley_RangerLodge_ARHU_Text_TanglewoodRangers:
	.string "PROF. TANGLEWOOD: I hoped I'd catch\n"
	.string "you before the climb.\p"
	.string "MIRA came through two days ago. She\n"
	.string "asked me eleven questions and ran off\l"
	.string "before I answered six of them.\p"
	.string "WESTIN came in last night. He studied\n"
	.string "the trail map for an hour without\l"
	.string "saying a word.\p"
	.string "They've both passed VICTORIA's GYM and\n"
	.string "gone up the mountain. I asked her to\l"
	.string "keep an eye on them.\p"
	.string "Now. You heard her speech. Most\n"
	.string "people hear \"ranger\" and think park\l"
	.string "police. Gate-keepers.\p"
	.string "That isn't it, {PLAYER}.\p"
	.string "There's a GROWLITHE out in the square\n"
	.string "right now, sitting in the rain.\p"
	.string "Its trainer told it to wait. He's\n"
	.string "standing in this room, complaining\l"
	.string "about a gate.\p"
	.string "The rangers will feed that GROWLITHE.\n"
	.string "Keep it dry. And they'll still let it\l"
	.string "decide who it waits for.\p"
	.string "A ranger stands between people and\n"
	.string "the harm they do without meaning to.\p"
	.string "Not capture. Understanding. That's\n"
	.string "what I was, a long time ago.\p"
	.string "VICTORIA's GYM isn't about beating\n"
	.string "her. It's about whether you can\l"
	.string "look after your partners when a\l"
	.string "battle turns ugly.\p"
	.string "Go show her. I'll be here.$"

IkpeeValley_RangerLodge_ARHU_Text_TanglewoodAfter:
	.string "PROF. TANGLEWOOD: VICTORIA's\n"
	.string "GYM is in the big tent across the\l"
	.string "square.\p"
	.string "Status won't knock you out. It wears\n"
	.string "you down. Plan for it.$"

IkpeeValley_RangerLodge_ARHU_Text_Preston:
	.string "PRESTON: What? It was slow. It kept\n"
	.string "losing.\p"
	.string "...It'll find its way home. Dogs do\n"
	.string "that. Right?$"

IkpeeValley_RangerLodge_ARHU_EventScript_CrowdMan::
	msgbox IkpeeValley_RangerLodge_ARHU_Text_CrowdMan, MSGBOX_NPC
	end

IkpeeValley_RangerLodge_ARHU_Text_CrowdMan:
	.string "I drove six hours to climb this\n"
	.string "mountain. Six hours!$"

IkpeeValley_RangerLodge_ARHU_EventScript_CrowdKid::
	msgbox IkpeeValley_RangerLodge_ARHU_Text_CrowdKid, MSGBOX_NPC
	end

IkpeeValley_RangerLodge_ARHU_Text_CrowdKid:
	.string "My mom says the rangers saved my\n"
	.string "uncle in the fog once. I'm not mad.\lI just really wanna climb.$"

IkpeeValley_RangerLodge_ARHU_EventScript_CrowdWoman::
	msgbox IkpeeValley_RangerLodge_ARHU_Text_CrowdWoman, MSGBOX_NPC
	end

IkpeeValley_RangerLodge_ARHU_Text_CrowdWoman:
	.string "Cameras in the trees? Who would even\n"
	.string "do that? Who's watching?$"

IkpeeValley_RangerLodge_ARHU_EventScript_CrowdCamper::
	msgbox IkpeeValley_RangerLodge_ARHU_Text_CrowdCamper, MSGBOX_NPC
	end

IkpeeValley_RangerLodge_ARHU_Text_CrowdCamper:
	.string "If VICTORIA says it's dangerous, it's\n"
	.string "dangerous. She's never been wrong\labout that mountain.$"

IkpeeValley_RangerLodge_ARHU_EventScript_RangerBea::
	msgbox IkpeeValley_RangerLodge_ARHU_Text_RangerBea, MSGBOX_NPC
	end

IkpeeValley_RangerLodge_ARHU_Text_RangerBea:
	.string "RANGER BEA: Welcome to the lodge!\p"
	.string "We patch up challengers, rescued\n"
	.string "POKéMON, lost hikers... whoever walks\l"
	.string "in, really.\p"
	.string "Rest as long as you need.$"

IkpeeValley_RangerLodge_ARHU_Text_ChidiNotYet:
	.string "CAPTAIN CHIDI: You're another of\n"
	.string "TANGLEWOOD's challengers?\p"
	.string "I brief climbers on the crossing, but\n"
	.string "only once VICTORIA's signed off on\l"
	.string "them. Come back with her badge.$"

IkpeeValley_RangerLodge_ARHU_Text_ChidiBriefing:
	.string "CAPTAIN CHIDI: VICTORIA's badge. Good.\n"
	.string "Then listen close. This is the\l"
	.string "crossing.\p"
	.string "One. The forest trails. They feel\n"
	.string "easy. Busy. Lots of Trainers. Don't\l"
	.string "let that fool you.\p"
	.string "Overgrowth blocks the old paths.\n"
	.string "Your new badge lets you use CUT\l"
	.string "outside of battle now.\p"
	.string "Two. The split. The trail forks and\n"
	.string "doubles back on itself. The signs\l"
	.string "up there lie. Trust the ground.\p"
	.string "There's a cave with no light. If the\n"
	.string "floor cracks under you, keep moving\l"
	.string "or you'll go through it.\p"
	.string "Three. The deep pass. Fog, all day.\n"
	.string "Stay on the trail. If someone talks\l"
	.string "to you and then isn't there...\p"
	.string "...just keep walking. Take these.$"

IkpeeValley_RangerLodge_ARHU_Text_ChidiSendoff:
	.string "And {PLAYER}. People in silver jackets\n"
	.string "were seen on the ridge. A star on\l"
	.string "their sleeves.\p"
	.string "If they get in your way, don't be a\n"
	.string "hero. Find a ranger.$"

IkpeeValley_RangerLodge_ARHU_Text_ChidiRepeat:
	.string "CAPTAIN CHIDI: Forest, split, deep\n"
	.string "pass. Cut the overgrowth, trust the\l"
	.string "ground, stay on the trail.$"

IkpeeValley_RangerLodge_ARHU_Text_RescuedVulpix:
	.string "VULPIX is curled up by the heater.\n"
	.string "A bandage covers one paw.$"

IkpeeValley_RangerLodge_ARHU_Text_Logbook:
	.string "RANGER LOGBOOK\p"
	.string "Day 12: Another camera on the ridge.\n"
	.string "Bolted in. Pointed at the cliffs.\p"
	.string "Day 15: White shape seen near the\n"
	.string "deep pass at dawn. ABSOL? Gone when\l"
	.string "we got close.\p"
	.string "Day 19: Hikers report a star logo\n"
	.string "on the camera housings.$"

IkpeeValley_RangerLodge_ARHU_Text_TrailMap:
	.string "GENEVIEVE MOUNTAINS TRAIL MAP\p"
	.string "FOREST TRAILS - THE SPLIT - DEEP PASS\n"
	.string "- THE PEAK\p"
	.string "Someone has written in pen across the\n"
	.string "deep pass: FOG. DO NOT LEAVE TRAIL.$"
