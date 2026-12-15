GenevieveMtn_Hollow_ARHU_MapScripts::
	.byte 0

@ Chance encounter. MIRA follows the player (NPC follower) and fights beside them until the Split.
GenevieveMtn_Hollow_ARHU_EventScript_Mira::
	lock
	faceplayer
	msgbox GenevieveMtn_Hollow_ARHU_Text_MiraFound, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_GENEVIEVE_FOUND_MIRA
	addvar VAR_BOND_MIRA, 1
	setvar VAR_GENEVIEVE_MIRA_STATE, 1
	setfollowernpc LOCALID_GENEVIEVE_HOLLOW_MIRA, FNPC_WHITE_OUT, GenevieveMtn_Hollow_ARHU_EventScript_MiraFollower, PARTNER_GENEVIEVE_MIRA
	msgbox GenevieveMtn_Hollow_ARHU_Text_MiraJoins, MSGBOX_DEFAULT
	release
	end

GenevieveMtn_Hollow_ARHU_EventScript_MiraFollower::
	lock
	msgbox GenevieveMtn_Hollow_ARHU_Text_MiraFollower, MSGBOX_DEFAULT
	release
	end

GenevieveMtn_Hollow_ARHU_EventScript_Ghost::
	lock
	faceplayer
	msgbox GenevieveMtn_Hollow_ARHU_Text_Ghost, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_GENEVIEVE_HOLLOW_GHOST
	setflag FLAG_GENEVIEVE_HOLLOW_GHOST
	fadescreen FADE_FROM_BLACK
	msgbox GenevieveMtn_Hollow_ARHU_Text_GhostGone, MSGBOX_DEFAULT
	release
	end

GenevieveMtn_Hollow_ARHU_Text_MiraFound:
	.string "MIRA: ...Who's there?\p"
	.string "{PLAYER}?! Oh, thank goodness.\p"
	.string "Sorry. I thought I could cut through.\p"
	.string "The floor just... went. And I came\n"
	.string "down wrong on my ankle.\p"
	.string "Agh. Guess I pushed it.\p"
	.string "The ladder's right there, and I\n"
	.string "can't even climb it. It's been dark\l"
	.string "for hours.$"

GenevieveMtn_Hollow_ARHU_Text_MiraJoins:
	.string "MIRA: Mind if I lean on you? Slowly.\p"
	.string "If anyone wants a battle down here,\n"
	.string "they get both of us.$"

GenevieveMtn_Hollow_ARHU_Text_MiraFollower:
	.string "MIRA: I'm fine. I'm fine!\p"
	.string "...Okay, I'm mostly fine. Keep going.$"

GenevieveMtn_Hollow_ARHU_Text_Ghost:
	.string "Are you lost too?\p"
	.string "It's okay. Everybody gets lost here.\n"
	.string "I've been waiting a long time.$"

GenevieveMtn_Hollow_ARHU_Text_GhostGone:
	.string "...No one is there.$"
