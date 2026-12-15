GenevieveMtn_SplitTerrain_ARHU_MapScripts::
	map_script MAP_SCRIPT_ON_FRAME_TABLE, GenevieveMtn_SplitTerrain_ARHU_OnFrame
	.byte 0

GenevieveMtn_SplitTerrain_ARHU_OnFrame:
	map_script_2 VAR_GENEVIEVE_MIRA_STATE, 1, GenevieveMtn_SplitTerrain_ARHU_EventScript_MiraParts
	.2byte 0

@ Out of the dark, MIRA lets go of the player's shoulder and goes on at her own pace.
GenevieveMtn_SplitTerrain_ARHU_EventScript_MiraParts::
	lockall
	checkfollowernpc
	goto_if_eq VAR_RESULT, FALSE, GenevieveMtn_SplitTerrain_ARHU_EventScript_MiraAlreadyGone
	facefollowernpc
	msgbox GenevieveMtn_SplitTerrain_ARHU_Text_MiraParts, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	destroyfollowernpc
	fadescreen FADE_FROM_BLACK
	msgbox GenevieveMtn_SplitTerrain_ARHU_Text_MiraGone, MSGBOX_DEFAULT
GenevieveMtn_SplitTerrain_ARHU_EventScript_MiraAlreadyGone::
	setvar VAR_GENEVIEVE_MIRA_STATE, 2
	releaseall
	end

GenevieveMtn_SplitTerrain_ARHU_Text_MiraParts:
	.string "MIRA: Daylight. Okay...\n"
	.string "I'm good from here.\p"
	.string "No, really. Go on, {PLAYER}. I'll take\n"
	.string "it slow. Slow is still forward.\p"
	.string "Thanks for finding me. I mean it.\p"
	.string "See you at the top. Promise.$"

GenevieveMtn_SplitTerrain_ARHU_Text_MiraGone:
	.string "MIRA went on, one careful step\n"
	.string "at a time.$"

GenevieveMtn_SplitTerrain_ARHU_EventScript_Harold::
	trainerbattle_single TRAINER_GENEVIEVE_SPLIT_HAROLD, GenevieveMtn_SplitTerrain_ARHU_Text_HaroldIntro, GenevieveMtn_SplitTerrain_ARHU_Text_HaroldDefeat
	msgbox GenevieveMtn_SplitTerrain_ARHU_Text_HaroldPost, MSGBOX_AUTOCLOSE
	end

GenevieveMtn_SplitTerrain_ARHU_Text_HaroldIntro:
	.string "Wait, didn't I pass you already?\n"
	.string "Or was that this rock?\p"
	.string "Never mind. Battle!$"

GenevieveMtn_SplitTerrain_ARHU_Text_HaroldDefeat:
	.string "Hah... At least I know where I am\n"
	.string "now. Losing.$"

GenevieveMtn_SplitTerrain_ARHU_Text_HaroldPost:
	.string "I've walked past this same pine three\n"
	.string "times. I've started naming it.\p...It's called GERALD.$"

GenevieveMtn_SplitTerrain_ARHU_EventScript_Priya::
	trainerbattle_single TRAINER_GENEVIEVE_SPLIT_PRIYA, GenevieveMtn_SplitTerrain_ARHU_Text_PriyaIntro, GenevieveMtn_SplitTerrain_ARHU_Text_PriyaDefeat
	msgbox GenevieveMtn_SplitTerrain_ARHU_Text_PriyaPost, MSGBOX_AUTOCLOSE
	end

GenevieveMtn_SplitTerrain_ARHU_Text_PriyaIntro:
	.string "Is this the way up? Is ANY of this\n"
	.string "the way up?$"

GenevieveMtn_SplitTerrain_ARHU_Text_PriyaDefeat:
	.string "That didn't help me find the trail\n"
	.string "either...$"

GenevieveMtn_SplitTerrain_ARHU_Text_PriyaPost:
	.string "The path forks, and both forks look\n"
	.string "like up. Then they both look like\ldown.$"

GenevieveMtn_SplitTerrain_ARHU_EventScript_Grunt::
	trainerbattle_single TRAINER_ORION_GRUNT_SPLIT, GenevieveMtn_SplitTerrain_ARHU_Text_GruntIntro, GenevieveMtn_SplitTerrain_ARHU_Text_GruntDefeat
	msgbox GenevieveMtn_SplitTerrain_ARHU_Text_GruntPost, MSGBOX_AUTOCLOSE
	end

GenevieveMtn_SplitTerrain_ARHU_Text_GruntIntro:
	.string "ORION GRUNT: You. You're the one who\n"
	.string "embarrassed our trailhead team.$"

GenevieveMtn_SplitTerrain_ARHU_Text_GruntDefeat:
	.string "Ugh. Fine. Go get lost in the fog.$"

GenevieveMtn_SplitTerrain_ARHU_Text_GruntPost:
	.string "Mr. SIRIUS says every strong POKéMON\n"
	.string "needs a number and a collar.\pThat white one on the ridge has been\l"
	.string "making fools of us for weeks.$"

GenevieveMtn_SplitTerrain_ARHU_EventScript_SurveyGrunt::
	msgbox GenevieveMtn_SplitTerrain_ARHU_Text_SurveyGrunt, MSGBOX_NPC
	end

GenevieveMtn_SplitTerrain_ARHU_Text_SurveyGrunt:
	.string "ORION GRUNT: Restricted. This ridge\n"
	.string "is an ORION survey post.\p"
	.string "We count everything that moves up\n"
	.string "here. Everything.$"

GenevieveMtn_SplitTerrain_ARHU_EventScript_SurveyGrunt2::
	msgbox GenevieveMtn_SplitTerrain_ARHU_Text_SurveyGrunt2, MSGBOX_NPC
	end

GenevieveMtn_SplitTerrain_ARHU_Text_SurveyGrunt2:
	.string "ORION GRUNT: Unit 4 was supposed to\n"
	.string "check in from the deep pass hours ago.\p"
	.string "...They're fine. Probably.$"

GenevieveMtn_SplitTerrain_ARHU_EventScript_LostHiker::
	msgbox GenevieveMtn_SplitTerrain_ARHU_Text_LostHiker, MSGBOX_NPC
	end

GenevieveMtn_SplitTerrain_ARHU_Text_LostHiker:
	.string "Which way's up?\p"
	.string "Every way up here looks like up until\n"
	.string "you walk it.$"

GenevieveMtn_SplitTerrain_ARHU_EventScript_CirclingMan::
	msgbox GenevieveMtn_SplitTerrain_ARHU_Text_CirclingMan, MSGBOX_NPC
	end

GenevieveMtn_SplitTerrain_ARHU_Text_CirclingMan:
	.string "I came out of that cave sure I was\n"
	.string "going north...\p"
	.string "Then the sun came out on the wrong\n"
	.string "side of me.$"

GenevieveMtn_SplitTerrain_ARHU_EventScript_Camper::
	msgbox GenevieveMtn_SplitTerrain_ARHU_Text_Camper, MSGBOX_NPC
	end

GenevieveMtn_SplitTerrain_ARHU_Text_Camper:
	.string "There's a cave in the cliff with no\n"
	.string "light at all.\p"
	.string "My friend went in looking for a\n"
	.string "shortcut. Fell right through the\l"
	.string "floor, he said.\p"
	.string "He climbed back out somewhere else.$"

GenevieveMtn_SplitTerrain_ARHU_EventScript_SignUp::
	msgbox GenevieveMtn_SplitTerrain_ARHU_Text_SignUp, MSGBOX_SIGN
	end

GenevieveMtn_SplitTerrain_ARHU_Text_SignUp:
	.string "THE PEAK ->\p"
	.string "Someone has scratched an arrow\lpointing the other way.$"

GenevieveMtn_SplitTerrain_ARHU_EventScript_SignCave::
	msgbox GenevieveMtn_SplitTerrain_ARHU_Text_SignCave, MSGBOX_SIGN
	end

GenevieveMtn_SplitTerrain_ARHU_Text_SignCave:
	.string "CAVE: NO LIGHT. CRACKED FLOORS.\n"
	.string "ENTER AT YOUR OWN RISK.$"

GenevieveMtn_SplitTerrain_ARHU_EventScript_SignBoth::
	msgbox GenevieveMtn_SplitTerrain_ARHU_Text_SignBoth, MSGBOX_SIGN
	end

GenevieveMtn_SplitTerrain_ARHU_Text_SignBoth:
	.string "THE SPLIT\n"
	.string "Both paths go up. Eventually.$"
