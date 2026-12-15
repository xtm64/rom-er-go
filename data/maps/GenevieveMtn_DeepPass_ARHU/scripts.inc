GenevieveMtn_DeepPass_ARHU_MapScripts::
	.byte 0

@ Chance encounter. WESTIN with the ABSOL that ORION is hunting.
GenevieveMtn_DeepPass_ARHU_EventScript_WestinScene::
	lockall
	applymovement LOCALID_PLAYER, Common_Movement_FaceUp
	waitmovement 0
	msgbox GenevieveMtn_DeepPass_ARHU_Text_YouAgain, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, Common_Movement_WalkUp2
	waitmovement 0
	applymovement LOCALID_GENEVIEVE_DEEP_WESTIN, Common_Movement_FaceDown
	waitmovement 0
	msgbox GenevieveMtn_DeepPass_ARHU_Text_YouMadeIt, MSGBOX_DEFAULT
	call_if_set FLAG_GENEVIEVE_FOUND_MIRA, GenevieveMtn_DeepPass_ARHU_EventScript_AskedAboutMira
	applymovement LOCALID_GENEVIEVE_DEEP_WESTIN, Common_Movement_FaceUp
	waitmovement 0
	msgbox GenevieveMtn_DeepPass_ARHU_Text_ShowedUp, MSGBOX_DEFAULT
	delay 30
	msgbox GenevieveMtn_DeepPass_ARHU_Text_GroundGaveOut, MSGBOX_DEFAULT
	applymovement LOCALID_GENEVIEVE_DEEP_WESTIN, Common_Movement_FaceDown
	waitmovement 0
	msgbox GenevieveMtn_DeepPass_ARHU_Text_RangerThought, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_GENEVIEVE_DEEP_WESTIN, Common_Movement_FaceUp
	waitmovement 0
	msgbox GenevieveMtn_DeepPass_ARHU_Text_HoldsOutBall, MSGBOX_DEFAULT
	closemessage
	playmoncry SPECIES_ABSOL, CRY_MODE_ENCOUNTER
	waitmoncry
	playse SE_BALL_OPEN
	removeobject LOCALID_GENEVIEVE_DEEP_ABSOL
	waitse
	delay 20
	applymovement LOCALID_GENEVIEVE_DEEP_WESTIN, Common_Movement_FaceDown
	waitmovement 0
	msgbox GenevieveMtn_DeepPass_ARHU_Text_TogetherNow, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_GENEVIEVE_DEEP_WESTIN, GenevieveMtn_DeepPass_ARHU_Movement_WestinLeaves
	waitmovement 0
	removeobject LOCALID_GENEVIEVE_DEEP_WESTIN
	setflag FLAG_HIDE_GENEVIEVE_DEEP_PASS_WESTIN
	setflag FLAG_GENEVIEVE_FOUND_WESTIN
	addvar VAR_BOND_WESTIN, 1
	setvar VAR_GENEVIEVE_STATE, 2
	releaseall
	end

GenevieveMtn_DeepPass_ARHU_EventScript_AskedAboutMira::
	msgbox GenevieveMtn_DeepPass_ARHU_Text_FoundMira, MSGBOX_DEFAULT
	return

GenevieveMtn_DeepPass_ARHU_Movement_WestinLeaves:
	walk_up
	walk_right
	walk_right
	walk_up
	walk_up
	walk_up
	step_end

GenevieveMtn_DeepPass_ARHU_EventScript_Westin::
	lockall
	goto GenevieveMtn_DeepPass_ARHU_EventScript_WestinScene

@ The peak (GYM 3) isn't built yet: the fog turns the player back at the summit trail.
GenevieveMtn_DeepPass_ARHU_EventScript_FogLine::
	lockall
	msgbox GenevieveMtn_DeepPass_ARHU_Text_FogLine, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, Common_Movement_WalkDown
	waitmovement 0
	releaseall
	end

GenevieveMtn_DeepPass_ARHU_EventScript_Mourner::
	lock
	faceplayer
	msgbox GenevieveMtn_DeepPass_ARHU_Text_Mourner, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_GENEVIEVE_DEEP_MOURNER
	setflag FLAG_GENEVIEVE_DEEP_PASS_GHOST
	fadescreen FADE_FROM_BLACK
	msgbox GenevieveMtn_DeepPass_ARHU_Text_MournerGone, MSGBOX_DEFAULT
	release
	end

GenevieveMtn_DeepPass_ARHU_EventScript_Duskull::
	lock
	playmoncry SPECIES_DUSKULL, CRY_MODE_ENCOUNTER
	waitmoncry
	msgbox GenevieveMtn_DeepPass_ARHU_Text_Duskull, MSGBOX_DEFAULT
	release
	end

GenevieveMtn_DeepPass_ARHU_EventScript_Crate::
	msgbox GenevieveMtn_DeepPass_ARHU_Text_Crate, MSGBOX_SIGN
	end

GenevieveMtn_DeepPass_ARHU_EventScript_Camera::
	msgbox GenevieveMtn_DeepPass_ARHU_Text_Camera, MSGBOX_SIGN
	end

GenevieveMtn_DeepPass_ARHU_EventScript_Tent::
	msgbox GenevieveMtn_DeepPass_ARHU_Text_Tent, MSGBOX_SIGN
	end

GenevieveMtn_DeepPass_ARHU_EventScript_Graffiti::
	msgbox GenevieveMtn_DeepPass_ARHU_Text_Graffiti, MSGBOX_SIGN
	end

GenevieveMtn_DeepPass_ARHU_EventScript_Collar::
	msgbox GenevieveMtn_DeepPass_ARHU_Text_Collar, MSGBOX_SIGN
	end

GenevieveMtn_DeepPass_ARHU_Text_YouAgain:
	.string "WESTIN: ...You again.$"

GenevieveMtn_DeepPass_ARHU_Text_YouMadeIt:
	.string "WESTIN: Hey. You made it.\p"
	.string "...$"

GenevieveMtn_DeepPass_ARHU_Text_FoundMira:
	.string "Found Mira?\p"
	.string "...\p"
	.string "Good.$"

GenevieveMtn_DeepPass_ARHU_Text_ShowedUp:
	.string "This thing showed up earlier and\n"
	.string "wouldn't leave.$"

GenevieveMtn_DeepPass_ARHU_Text_GroundGaveOut:
	.string "...Then the ground gave out up ahead.$"

GenevieveMtn_DeepPass_ARHU_Text_RangerThought:
	.string "There were people up here. Silver\n"
	.string "jackets. A star on the sleeve.\p"
	.string "Nets. Collars. A camera on a tripod.\p"
	.string "It walked me away from them. Twice.\n"
	.string "Like it knew where they'd be.\p"
	.string "TANGLEWOOD said rangers stand between\n"
	.string "people and the harm they do.\p"
	.string "...I thought that was just a speech.$"

GenevieveMtn_DeepPass_ARHU_Text_HoldsOutBall:
	.string "WESTIN held out an empty POKé BALL.\p"
	.string "ABSOL looked at it for a long time...\n"
	.string "then touched it with its horn.$"

GenevieveMtn_DeepPass_ARHU_Text_TogetherNow:
	.string "WESTIN: ...Guess we're in this\n"
	.string "together now.\p"
	.string "Go on, {PLAYER}. I'll find another way\n"
	.string "up. See you at the top.$"

GenevieveMtn_DeepPass_ARHU_Text_FogLine:
	.string "The fog swallows the trail ahead.\p"
	.string "Somewhere above, an axe rings against\n"
	.string "wood. Steady. Patient.\p"
	.string "It's too thick to go on right now.$"

GenevieveMtn_DeepPass_ARHU_Text_Mourner:
	.string "My grandson came up this pass a long\n"
	.string "time ago. He said he'd be right\l"
	.string "back.\p"
	.string "I come every year to wait for him.\n"
	.string "Don't worry about me, dear.$"

GenevieveMtn_DeepPass_ARHU_Text_MournerGone:
	.string "...There's no one there. Only fog,\n"
	.string "and the cold.$"

GenevieveMtn_DeepPass_ARHU_Text_Duskull:
	.string "DUSKULL watches you with one red eye.\n"
	.string "It doesn't blink.$"

GenevieveMtn_DeepPass_ARHU_Text_Crate:
	.string "A supply crate stamped with a silver\n"
	.string "star.\p"
	.string "ORION FIELD REGULATION\n"
	.string "TRACKING COLLARS x12\l"
	.string "CONTAINMENT NETS x4$"

GenevieveMtn_DeepPass_ARHU_Text_Camera:
	.string "A camera on a bent tripod. The lens\n"
	.string "is cracked.\p"
	.string "The last photo on the screen: a white\n"
	.string "shape on a ridge, looking straight\l"
	.string "into the lens.$"

GenevieveMtn_DeepPass_ARHU_Text_Tent:
	.string "A torn tent. Inside, a soaked\n"
	.string "clipboard:\p"
	.string "TARGET 0359 - ABSOL. ELUSIVE.\n"
	.string "APPROACH DOWNWIND. COLLAR ON SIGHT.\p"
	.string "UNIT 4 LOST CONTACT 0300.$"

GenevieveMtn_DeepPass_ARHU_Text_Graffiti:
	.string "Scratched into the rock:\p"
	.string "IT KNOWS BEFORE WE DO. - U4$"

GenevieveMtn_DeepPass_ARHU_Text_Collar:
	.string "A tracking collar lies in the mud,\n"
	.string "snapped clean through.\p"
	.string "Its light still blinks. Someone,\n"
	.string "somewhere, is still watching it.$"

GenevieveMtn_DeepPass_ARHU_EventScript_Silas::
	trainerbattle_single TRAINER_GENEVIEVE_DEEP_SILAS, GenevieveMtn_DeepPass_ARHU_Text_SilasIntro, GenevieveMtn_DeepPass_ARHU_Text_SilasDefeat
	msgbox GenevieveMtn_DeepPass_ARHU_Text_SilasPost, MSGBOX_AUTOCLOSE
	end

GenevieveMtn_DeepPass_ARHU_Text_SilasIntro:
	.string "Who's there?! ...Oh. A person. A real\n"
	.string "person. Sorry. I keep hearing\lfootsteps.$"

GenevieveMtn_DeepPass_ARHU_Text_SilasDefeat:
	.string "Okay. Okay. I'm calmer now.$"

GenevieveMtn_DeepPass_ARHU_Text_SilasPost:
	.string "There were people with lights up\n"
	.string "here last night. Calling a number\linstead of a name.\pI don't think they found what they\l"
	.string "were looking for.$"
