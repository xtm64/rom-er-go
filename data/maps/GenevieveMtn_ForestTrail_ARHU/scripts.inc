GenevieveMtn_ForestTrail_ARHU_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, GenevieveMtn_ForestTrail_ARHU_OnTransition
	.byte 0

GenevieveMtn_ForestTrail_ARHU_OnTransition:
	setflag FLAG_TEMP_11
	setflag FLAG_TEMP_12
	end

@ ORION blocks the top of the forest. VICTORIA catches up and fights beside the player (tag battle),
@ then heads up the mountain with medicine for ABRAMS. WESTIN arrives right after.
GenevieveMtn_ForestTrail_ARHU_EventScript_Blockade::
	lockall
	getplayerxy VAR_TEMP_0, VAR_TEMP_1
	call_if_eq VAR_TEMP_0, 5, GenevieveMtn_ForestTrail_ARHU_EventScript_PlayerStepLeft
	applymovement LOCALID_PLAYER, Common_Movement_FaceUp
	applymovement LOCALID_GENEVIEVE_FOREST_GRUNT_1, Common_Movement_ExclamationMark
	applymovement LOCALID_GENEVIEVE_FOREST_GRUNT_2, Common_Movement_ExclamationMark
	waitmovement 0
	playbgm MUS_ENCOUNTER_MAGMA, FALSE
	msgbox GenevieveMtn_ForestTrail_ARHU_Text_GruntHalt, MSGBOX_DEFAULT
	msgbox GenevieveMtn_ForestTrail_ARHU_Text_Grunt2Orders, MSGBOX_DEFAULT
	msgbox GenevieveMtn_ForestTrail_ARHU_Text_LookoutBadge, MSGBOX_DEFAULT
	closemessage
	clearflag FLAG_TEMP_11
	addobject LOCALID_GENEVIEVE_FOREST_VICTORIA
	applymovement LOCALID_GENEVIEVE_FOREST_VICTORIA, Common_Movement_WalkUp2
	waitmovement 0
	msgbox GenevieveMtn_ForestTrail_ARHU_Text_VictoriaArrives, MSGBOX_DEFAULT
	msgbox GenevieveMtn_ForestTrail_ARHU_Text_GruntTwoOnTwo, MSGBOX_DEFAULT
	closemessage
	setmultitrainerbattle TRAINER_ORION_GRUNT_FOREST_1, GenevieveMtn_ForestTrail_ARHU_Text_Grunt1Defeat, TRAINER_ORION_GRUNT_FOREST_2, GenevieveMtn_ForestTrail_ARHU_Text_Grunt2Defeat, PARTNER_IKPEE_VICTORIA
	setvar VAR_0x8004, SPECIAL_BATTLE_MULTI
	setvar VAR_0x8005, MULTI_BATTLE_2_VS_2
	special DoSpecialTrainerBattle
	waitstate
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_WON, GenevieveMtn_ForestTrail_ARHU_EventScript_BlockadeLost
	msgbox GenevieveMtn_ForestTrail_ARHU_Text_GruntRetreat, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_GENEVIEVE_FOREST_GRUNT_1, Common_Movement_WalkUpFast
	applymovement LOCALID_GENEVIEVE_FOREST_GRUNT_2, Common_Movement_WalkUpFast
	applymovement LOCALID_GENEVIEVE_FOREST_LOOKOUT, Common_Movement_WalkUpFast
	waitmovement 0
	removeobject LOCALID_GENEVIEVE_FOREST_GRUNT_1
	removeobject LOCALID_GENEVIEVE_FOREST_GRUNT_2
	removeobject LOCALID_GENEVIEVE_FOREST_LOOKOUT
	setflag FLAG_GENEVIEVE_FOREST_BLOCKADE_CLEARED
	fadedefaultbgm
	applymovement LOCALID_GENEVIEVE_FOREST_VICTORIA, Common_Movement_FaceLeft
	applymovement LOCALID_PLAYER, Common_Movement_FaceRight
	waitmovement 0
	msgbox GenevieveMtn_ForestTrail_ARHU_Text_VictoriaThanks, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_GENEVIEVE_FOREST_VICTORIA, Common_Movement_WalkUp2
	waitmovement 0
	applymovement LOCALID_GENEVIEVE_FOREST_VICTORIA, Common_Movement_WalkUp
	waitmovement 0
	removeobject LOCALID_GENEVIEVE_FOREST_VICTORIA
	delay 30
	clearflag FLAG_TEMP_12
	addobject LOCALID_GENEVIEVE_FOREST_WESTIN
	applymovement LOCALID_GENEVIEVE_FOREST_WESTIN, Common_Movement_WalkUp
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_FaceDown
	waitmovement 0
	msgbox GenevieveMtn_ForestTrail_ARHU_Text_WestinArrives, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_GENEVIEVE_FOREST_WESTIN, GenevieveMtn_ForestTrail_ARHU_Movement_WestinLeaves
	waitmovement 0
	removeobject LOCALID_GENEVIEVE_FOREST_WESTIN
	setvar VAR_GENEVIEVE_STATE, 1
	releaseall
	end

@ Tag battles return to the script, so a loss here never whites out. Heal and send the player back down.
GenevieveMtn_ForestTrail_ARHU_EventScript_BlockadeLost::
	msgbox GenevieveMtn_ForestTrail_ARHU_Text_VictoriaFallBack, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	special HealPlayerParty
	removeobject LOCALID_GENEVIEVE_FOREST_VICTORIA
	setflag FLAG_TEMP_11
	applymovement LOCALID_PLAYER, Common_Movement_WalkDown
	waitmovement 0
	fadedefaultbgm
	fadescreen FADE_FROM_BLACK
	releaseall
	end

GenevieveMtn_ForestTrail_ARHU_EventScript_PlayerStepLeft::
	applymovement LOCALID_PLAYER, Common_Movement_WalkLeft
	waitmovement 0
	return

GenevieveMtn_ForestTrail_ARHU_Movement_WestinLeaves:
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

GenevieveMtn_ForestTrail_ARHU_EventScript_GruntTalk::
	msgbox GenevieveMtn_ForestTrail_ARHU_Text_GruntHalt, MSGBOX_NPC
	end

GenevieveMtn_ForestTrail_ARHU_Text_GruntHalt:
	.string "ORION GRUNT: Halt. This trail is an\n"
	.string "ORION survey zone as of this morning.\p"
	.string "Regulated access. Turn around.$"

GenevieveMtn_ForestTrail_ARHU_Text_Grunt2Orders:
	.string "ORION GRUNT: Mr. SIRIUS's orders.\n"
	.string "Nobody goes up until the target is\l"
	.string "tagged and tracked.\p"
	.string "POKéMON are getting too strong to\n"
	.string "leave wandering around unwatched.$"

GenevieveMtn_ForestTrail_ARHU_Text_LookoutBadge:
	.string "LOOKOUT: That kid's wearing the\n"
	.string "valley badge.\p"
	.string "Doesn't matter. Badges aren't permits.$"

GenevieveMtn_ForestTrail_ARHU_Text_VictoriaArrives:
	.string "VICTORIA: Since when does ORION hand\n"
	.string "out permits for my mountain?\p"
	.string "{PLAYER}. You carry my badge, so you\n"
	.string "have my back. Ready?$"

GenevieveMtn_ForestTrail_ARHU_Text_GruntTwoOnTwo:
	.string "ORION GRUNT: A ranger. Great.\n"
	.string "Fine. Two on two!$"

GenevieveMtn_ForestTrail_ARHU_Text_Grunt1Defeat:
	.string "Tch... Those status moves...$"

GenevieveMtn_ForestTrail_ARHU_Text_Grunt2Defeat:
	.string "My MAGNEMITE can't even move!$"

GenevieveMtn_ForestTrail_ARHU_Text_GruntRetreat:
	.string "ORION GRUNT: Pull back! Report to the\n"
	.string "ridge camp.\p"
	.string "The target's up there somewhere. We\n"
	.string "don't need the trailhead.$"

GenevieveMtn_ForestTrail_ARHU_Text_VictoriaThanks:
	.string "VICTORIA: Thank you, {PLAYER}. You\n"
	.string "kept your head the whole fight.\p"
	.string "ORION... That's who's been bolting\n"
	.string "cameras into my trees. And they're\l"
	.string "hunting something.\p"
	.string "I have something to deliver to the\n"
	.string "GYM LEADER up on the peak. ABRAMS.\l"
	.string "It can't wait any longer.\p"
	.string "Be safe. The mountain doesn't care\n"
	.string "how good you are.$"

GenevieveMtn_ForestTrail_ARHU_Text_VictoriaFallBack:
	.string "VICTORIA: Fall back! Get your team\n"
	.string "patched up and try again.\p"
	.string "I'll hold them here.$"

GenevieveMtn_ForestTrail_ARHU_Text_WestinArrives:
	.string "WESTIN: Hey.\p"
	.string "...Took me a second to get here.\p"
	.string "Mira should've made it through\n"
	.string "already.\p"
	.string "...\p"
	.string "Hope she's alright.$"

GenevieveMtn_ForestTrail_ARHU_EventScript_Brady::
	trainerbattle_single TRAINER_GENEVIEVE_FOREST_BRADY, GenevieveMtn_ForestTrail_ARHU_Text_BradyIntro, GenevieveMtn_ForestTrail_ARHU_Text_BradyDefeat
	msgbox GenevieveMtn_ForestTrail_ARHU_Text_BradyPost, MSGBOX_AUTOCLOSE
	end

GenevieveMtn_ForestTrail_ARHU_Text_BradyIntro:
	.string "VICTORIA's badge, baby! The mountain\n"
	.string "is ours!\p"
	.string "You too? Prove it!$"

GenevieveMtn_ForestTrail_ARHU_Text_BradyDefeat:
	.string "Okay! The mountain is a little bit\n"
	.string "less ours!$"

GenevieveMtn_ForestTrail_ARHU_Text_BradyPost:
	.string "Everyone says the crossing's brutal.\n"
	.string "Looks like a nice walk to me!$"

GenevieveMtn_ForestTrail_ARHU_EventScript_Nadia::
	trainerbattle_single TRAINER_GENEVIEVE_FOREST_NADIA, GenevieveMtn_ForestTrail_ARHU_Text_NadiaIntro, GenevieveMtn_ForestTrail_ARHU_Text_NadiaDefeat
	msgbox GenevieveMtn_ForestTrail_ARHU_Text_NadiaPost, MSGBOX_AUTOCLOSE
	end

GenevieveMtn_ForestTrail_ARHU_Text_NadiaIntro:
	.string "This forest's crawling with Trainers!\n"
	.string "I'll take all of you!$"

GenevieveMtn_ForestTrail_ARHU_Text_NadiaDefeat:
	.string "Hmph. I'll take MOST of you.$"

GenevieveMtn_ForestTrail_ARHU_Text_NadiaPost:
	.string "With this many people on the trail,\n"
	.string "how lost could anyone really get?$"

GenevieveMtn_ForestTrail_ARHU_EventScript_Koji::
	trainerbattle_single TRAINER_GENEVIEVE_FOREST_KOJI, GenevieveMtn_ForestTrail_ARHU_Text_KojiIntro, GenevieveMtn_ForestTrail_ARHU_Text_KojiDefeat
	msgbox GenevieveMtn_ForestTrail_ARHU_Text_KojiPost, MSGBOX_AUTOCLOSE
	end

GenevieveMtn_ForestTrail_ARHU_Text_KojiIntro:
	.string "JOLTIK love this forest. So do I.\n"
	.string "Let's battle in it!$"

GenevieveMtn_ForestTrail_ARHU_Text_KojiDefeat:
	.string "Static everywhere. My hair's going\n"
	.string "to stand up all day.$"

GenevieveMtn_ForestTrail_ARHU_Text_KojiPost:
	.string "Past the forest the bugs thin out.\n"
	.string "Then it's rocks... then nothing.$"

GenevieveMtn_ForestTrail_ARHU_EventScript_Lena::
	trainerbattle_single TRAINER_GENEVIEVE_FOREST_LENA, GenevieveMtn_ForestTrail_ARHU_Text_LenaIntro, GenevieveMtn_ForestTrail_ARHU_Text_LenaDefeat
	msgbox GenevieveMtn_ForestTrail_ARHU_Text_LenaPost, MSGBOX_AUTOCLOSE
	end

GenevieveMtn_ForestTrail_ARHU_Text_LenaIntro:
	.string "I'll be on the peak by sundown.\n"
	.string "You'll be eating my dust!$"

GenevieveMtn_ForestTrail_ARHU_Text_LenaDefeat:
	.string "Fine. I'll be there by sundown\n"
	.string "TOMORROW.$"

GenevieveMtn_ForestTrail_ARHU_Text_LenaPost:
	.string "Did you hear some kid got lost in the\n"
	.string "split last week? Rookie stuff.$"

GenevieveMtn_ForestTrail_ARHU_EventScript_Youngster::
	msgbox GenevieveMtn_ForestTrail_ARHU_Text_Youngster, MSGBOX_NPC
	end

GenevieveMtn_ForestTrail_ARHU_Text_Youngster:
	.string "This is the busiest the trail's been\n"
	.string "all year! Everybody wants up the\lmountain now!$"

GenevieveMtn_ForestTrail_ARHU_EventScript_Boy::
	msgbox GenevieveMtn_ForestTrail_ARHU_Text_Boy, MSGBOX_NPC
	end

GenevieveMtn_ForestTrail_ARHU_Text_Boy:
	.string "Pfft. The rangers made the climb\n"
	.string "sound scary. It's just a forest!$"

GenevieveMtn_ForestTrail_ARHU_EventScript_Hiker::
	msgbox GenevieveMtn_ForestTrail_ARHU_Text_Hiker, MSGBOX_NPC
	end

GenevieveMtn_ForestTrail_ARHU_Text_Hiker:
	.string "Lost? Not me! I've walked this\n"
	.string "forest a hundred times.\p...The split is a different story.\l"
	.string "Never been past it.$"

GenevieveMtn_ForestTrail_ARHU_EventScript_TrailSign1::
	msgbox GenevieveMtn_ForestTrail_ARHU_Text_TrailSign1, MSGBOX_SIGN
	end

GenevieveMtn_ForestTrail_ARHU_Text_TrailSign1:
	.string "GENEVIEVE MTN. FOREST TRAILS\n"
	.string "SOUTH: IKPEE VALLEY$"

GenevieveMtn_ForestTrail_ARHU_EventScript_TrailSign2::
	msgbox GenevieveMtn_ForestTrail_ARHU_Text_TrailSign2, MSGBOX_SIGN
	end

GenevieveMtn_ForestTrail_ARHU_Text_TrailSign2:
	.string "RANGER TIP!\n"
	.string "Overgrowth blocking the path? A\lPOKéMON that knows CUT can clear it.$"

GenevieveMtn_ForestTrail_ARHU_EventScript_TrailSign3::
	msgbox GenevieveMtn_ForestTrail_ARHU_Text_TrailSign3, MSGBOX_SIGN
	end

GenevieveMtn_ForestTrail_ARHU_Text_TrailSign3:
	.string "RANGER TIP!\n"
	.string "Carry status heals. The higher you\lclimb, the fewer places to rest.$"

GenevieveMtn_ForestTrail_ARHU_EventScript_ExitSign::
	msgbox GenevieveMtn_ForestTrail_ARHU_Text_ExitSign, MSGBOX_SIGN
	end

GenevieveMtn_ForestTrail_ARHU_Text_ExitSign:
	.string "NORTH: THE SPLIT\n"
	.string "SOUTH: IKPEE VALLEY$"

GenevieveMtn_ForestTrail_ARHU_EventScript_TrailSign4::
	msgbox GenevieveMtn_ForestTrail_ARHU_Text_TrailSign4, MSGBOX_SIGN
	end

GenevieveMtn_ForestTrail_ARHU_Text_TrailSign4:
	.string "RANGER TIP!\n"
	.string "The split has more than one way up.\lNot all of them go up.$"

GenevieveMtn_ForestTrail_ARHU_EventScript_TrailSign5::
	msgbox GenevieveMtn_ForestTrail_ARHU_Text_TrailSign5, MSGBOX_SIGN
	end

GenevieveMtn_ForestTrail_ARHU_Text_TrailSign5:
	.string "Report suspicious equipment on the\n"
	.string "trail to the RANGER LODGE.$"
