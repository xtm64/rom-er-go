Ridgeholt_Gym_ARHU_MapScripts::
	.byte 0

@ THE TIMBER YARD (GYM 3, ABRAMS).
@ A felling yard: CUT trees block the lanes. ABRAMS' rule is "fell only what you need": every challenger
@ gets three felling permits, and the shortest way to the far end needs exactly three cuts.
@ Two side lanes are tempting (an item and a trainer behind each). Spend a permit on one and the
@ last tree before ABRAMS can't be felled: the foreman resets the yard.
@ Each tree uses FLAG_TEMP_1-6, which removeobject sets and every map load clears, so the trees grow
@ back and the tally starts fresh whenever the yard is re-entered. The tally counts those flags, so a CUT
@ used from the party menu is counted too; the check in front of ABRAMS catches anyone over three.

Ridgeholt_Gym_ARHU_EventScript_CountFelled::
	setvar VAR_TEMP_3, 0
	call_if_set FLAG_TEMP_1, Ridgeholt_Gym_ARHU_EventScript_AddFelled
	call_if_set FLAG_TEMP_2, Ridgeholt_Gym_ARHU_EventScript_AddFelled
	call_if_set FLAG_TEMP_3, Ridgeholt_Gym_ARHU_EventScript_AddFelled
	call_if_set FLAG_TEMP_4, Ridgeholt_Gym_ARHU_EventScript_AddFelled
	call_if_set FLAG_TEMP_5, Ridgeholt_Gym_ARHU_EventScript_AddFelled
	call_if_set FLAG_TEMP_6, Ridgeholt_Gym_ARHU_EventScript_AddFelled
	return

Ridgeholt_Gym_ARHU_EventScript_AddFelled::
	addvar VAR_TEMP_3, 1
	return

Ridgeholt_Gym_ARHU_EventScript_Tree::
	lockall
	goto_if_set FLAG_BADGE03_GET, Ridgeholt_Gym_ARHU_EventScript_TreeFreeCut
	call Ridgeholt_Gym_ARHU_EventScript_CountFelled
	goto_if_ge VAR_TEMP_3, 3, Ridgeholt_Gym_ARHU_EventScript_NoPermits
	checkfieldmove FIELD_MOVE_CUT, TRUE
	goto_if_eq VAR_RESULT, PARTY_SIZE, Ridgeholt_Gym_ARHU_EventScript_TreeNoCut
	setfieldeffectargument 0, VAR_RESULT
	bufferpartymonnick STR_VAR_1, VAR_RESULT
	buffermovename STR_VAR_2, MOVE_CUT
	setvar VAR_TEMP_4, 3
	subvar VAR_TEMP_4, VAR_TEMP_3
	buffernumberstring STR_VAR_3, VAR_TEMP_4
	msgbox Ridgeholt_Gym_ARHU_Text_FellThisTree, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Ridgeholt_Gym_ARHU_EventScript_TreeLeave
	msgbox Text_MonUsedFieldMove, MSGBOX_DEFAULT
	closemessage
	goto EventScript_CutTreeCommon

@ After the badge the yard is just a yard: the standard CUT prompt, no permits.
Ridgeholt_Gym_ARHU_EventScript_TreeFreeCut::
	releaseall
	goto EventScript_CutTree

Ridgeholt_Gym_ARHU_EventScript_TreeNoCut::
	msgbox Ridgeholt_Gym_ARHU_Text_TreeNoCut, MSGBOX_DEFAULT
	releaseall
	end

Ridgeholt_Gym_ARHU_EventScript_TreeLeave::
	closemessage
	releaseall
	end

Ridgeholt_Gym_ARHU_EventScript_NoPermits::
	msgbox Ridgeholt_Gym_ARHU_Text_NoPermits, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, Ridgeholt_Gym_ARHU_EventScript_ResetYard
	msgbox Ridgeholt_Gym_ARHU_Text_NoPermitsLater, MSGBOX_DEFAULT
	releaseall
	end

Ridgeholt_Gym_ARHU_EventScript_ResetYard::
	msgbox Ridgeholt_Gym_ARHU_Text_ResetYard, MSGBOX_DEFAULT
	closemessage
	warp MAP_RIDGEHOLT_GYM_ARHU, 5, 26
	waitstate
	releaseall
	end

@ First lane into the yard: the foreman calls out the rule.
Ridgeholt_Gym_ARHU_EventScript_ForemanRules::
	lockall
	setvar VAR_TEMP_5, 1
	goto_if_set FLAG_BADGE03_GET, Ridgeholt_Gym_ARHU_EventScript_ForemanRulesDone
	applymovement LOCALID_RIDGEHOLT_GYM_FOREMAN, Common_Movement_FaceRight
	waitmovement 0
	msgbox Ridgeholt_Gym_ARHU_Text_ForemanRules, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_RIDGEHOLT_GYM_FOREMAN, Common_Movement_FaceDown
	waitmovement 0
Ridgeholt_Gym_ARHU_EventScript_ForemanRulesDone::
	releaseall
	end

Ridgeholt_Gym_ARHU_EventScript_Foreman::
	lock
	faceplayer
	goto_if_set FLAG_BADGE03_GET, Ridgeholt_Gym_ARHU_EventScript_ForemanPostVictory
	call Ridgeholt_Gym_ARHU_EventScript_CountFelled
	setvar VAR_TEMP_4, 3
	subvar VAR_TEMP_4, VAR_TEMP_3
	buffernumberstring STR_VAR_1, VAR_TEMP_4
	msgbox Ridgeholt_Gym_ARHU_Text_ForemanAdvice, MSGBOX_DEFAULT
	goto_if_eq VAR_TEMP_3, 0, Ridgeholt_Gym_ARHU_EventScript_ForemanEnd
	msgbox Ridgeholt_Gym_ARHU_Text_ForemanOfferReset, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, Ridgeholt_Gym_ARHU_EventScript_ResetYard
Ridgeholt_Gym_ARHU_EventScript_ForemanEnd::
	release
	end

Ridgeholt_Gym_ARHU_EventScript_ForemanPostVictory::
	msgbox Ridgeholt_Gym_ARHU_Text_ForemanPostVictory, MSGBOX_DEFAULT
	release
	end

@ The last lane before ABRAMS. He counts the stumps.
Ridgeholt_Gym_ARHU_EventScript_TallyCheck::
	lockall
	setvar VAR_TEMP_2, 1
	goto_if_set FLAG_BADGE03_GET, Ridgeholt_Gym_ARHU_EventScript_TallyDone
	call Ridgeholt_Gym_ARHU_EventScript_CountFelled
	goto_if_gt VAR_TEMP_3, 3, Ridgeholt_Gym_ARHU_EventScript_TallyOver
Ridgeholt_Gym_ARHU_EventScript_TallyDone::
	releaseall
	end

Ridgeholt_Gym_ARHU_EventScript_TallyOver::
	applymovement LOCALID_RIDGEHOLT_GYM_ABRAMS, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox Ridgeholt_Gym_ARHU_Text_TallyOver, MSGBOX_DEFAULT
	goto Ridgeholt_Gym_ARHU_EventScript_ResetYard

Ridgeholt_Gym_ARHU_EventScript_Statue::
	lockall
	goto_if_set FLAG_BADGE03_GET, Ridgeholt_Gym_ARHU_EventScript_StatueCertified
	msgbox Ridgeholt_Gym_ARHU_Text_Statue, MSGBOX_DEFAULT
	releaseall
	end

Ridgeholt_Gym_ARHU_EventScript_StatueCertified::
	msgbox Ridgeholt_Gym_ARHU_Text_StatueCertified, MSGBOX_DEFAULT
	releaseall
	end

@ ---------------------------------------------------------------- trainers
Ridgeholt_Gym_ARHU_EventScript_Jeb::
	trainerbattle_single TRAINER_RIDGEHOLT_GYM_JEB, Ridgeholt_Gym_ARHU_Text_JebIntro, Ridgeholt_Gym_ARHU_Text_JebDefeat
	msgbox Ridgeholt_Gym_ARHU_Text_JebPost, MSGBOX_AUTOCLOSE
	end

Ridgeholt_Gym_ARHU_EventScript_Hank::
	trainerbattle_single TRAINER_RIDGEHOLT_GYM_HANK, Ridgeholt_Gym_ARHU_Text_HankIntro, Ridgeholt_Gym_ARHU_Text_HankDefeat
	msgbox Ridgeholt_Gym_ARHU_Text_HankPost, MSGBOX_AUTOCLOSE
	end

Ridgeholt_Gym_ARHU_EventScript_Mae::
	trainerbattle_single TRAINER_RIDGEHOLT_GYM_MAE, Ridgeholt_Gym_ARHU_Text_MaeIntro, Ridgeholt_Gym_ARHU_Text_MaeDefeat
	msgbox Ridgeholt_Gym_ARHU_Text_MaePost, MSGBOX_AUTOCLOSE
	end

Ridgeholt_Gym_ARHU_EventScript_Walt::
	trainerbattle_single TRAINER_RIDGEHOLT_GYM_WALT, Ridgeholt_Gym_ARHU_Text_WaltIntro, Ridgeholt_Gym_ARHU_Text_WaltDefeat
	msgbox Ridgeholt_Gym_ARHU_Text_WaltPost, MSGBOX_AUTOCLOSE
	end

@ ---------------------------------------------------------------- ABRAMS
Ridgeholt_Gym_ARHU_EventScript_Abrams::
	trainerbattle_single TRAINER_GENEVIEVE_PEAK_ABRAMS, Ridgeholt_Gym_ARHU_Text_AbramsIntro, Ridgeholt_Gym_ARHU_Text_AbramsDefeat, Ridgeholt_Gym_ARHU_EventScript_AbramsDefeated, NO_MUSIC
	goto_if_unset FLAG_RECEIVED_HM_FLASH, Ridgeholt_Gym_ARHU_EventScript_GivePrizes
	goto_if_unset FLAG_RECEIVED_RIDGEHOLT_GYM_TM, Ridgeholt_Gym_ARHU_EventScript_GivePrizes
	msgbox Ridgeholt_Gym_ARHU_Text_AbramsPostBattle, MSGBOX_DEFAULT
	release
	end

Ridgeholt_Gym_ARHU_EventScript_AbramsDefeated::
	goto_if_set FLAG_BADGE03_GET, Ridgeholt_Gym_ARHU_EventScript_GivePrizes
	message Ridgeholt_Gym_ARHU_Text_ReceivedBadge
	waitmessage
	call Common_EventScript_PlayGymBadgeFanfare
	msgbox Ridgeholt_Gym_ARHU_Text_BadgeInfo, MSGBOX_DEFAULT
	setflag FLAG_BADGE03_GET
	setvar VAR_RIDGEHOLT_STATE, 2
	goto Ridgeholt_Gym_ARHU_EventScript_GivePrizes
	end

Ridgeholt_Gym_ARHU_EventScript_GivePrizes::
	call_if_unset FLAG_RECEIVED_HM_FLASH, Ridgeholt_Gym_ARHU_EventScript_GiveFlash
	call_if_unset FLAG_RECEIVED_RIDGEHOLT_GYM_TM, Ridgeholt_Gym_ARHU_EventScript_GiveTM
	release
	end

Ridgeholt_Gym_ARHU_EventScript_GiveFlash::
	giveitem ITEM_HM05
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_HM_FLASH
	msgbox Ridgeholt_Gym_ARHU_Text_ExplainFlash, MSGBOX_DEFAULT
	return

Ridgeholt_Gym_ARHU_EventScript_GiveTM::
	msgbox Ridgeholt_Gym_ARHU_Text_GiveTM, MSGBOX_DEFAULT
	giveitem ITEM_TM_FACADE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_RIDGEHOLT_GYM_TM
	msgbox Ridgeholt_Gym_ARHU_Text_ExplainTM, MSGBOX_DEFAULT
	return

@ ---------------------------------------------------------------- text
Ridgeholt_Gym_ARHU_Text_FellThisTree:
	.string "A young pine, marked with a notch of\n"
	.string "red paint. Felling permits left: {STR_VAR_3}.\p"
	.string "Have {STR_VAR_1} use {STR_VAR_2} on it?$"

Ridgeholt_Gym_ARHU_Text_TreeNoCut:
	.string "A young pine, marked with a notch of\n"
	.string "red paint.\p"
	.string "A POKéMON could fell it with CUT.$"

Ridgeholt_Gym_ARHU_Text_NoPermits:
	.string "Your felling permits are spent.\p"
	.string "FOREMAN: That's your three, friend!\n"
	.string "Rule's the rule.\p"
	.string "Want me to clear the stumps and give\n"
	.string "you a fresh start at the gate?$"

Ridgeholt_Gym_ARHU_Text_NoPermitsLater:
	.string "FOREMAN: Holler when you're ready.\n"
	.string "Or walk out and back in. Same thing.$"

Ridgeholt_Gym_ARHU_Text_ResetYard:
	.string "FOREMAN: Back to the gate you go.\n"
	.string "This time, count before you swing.$"

Ridgeholt_Gym_ARHU_Text_ForemanRules:
	.string "FOREMAN: Hold up! Welcome to the\n"
	.string "TIMBER YARD.\p"
	.string "ABRAMS' rule: you get three felling\n"
	.string "permits. Three trees. Not one more.\p"
	.string "There's a way to him that takes\n"
	.string "exactly three. Every other cut is\l"
	.string "greed, and greed leaves you stuck.\p"
	.string "Look before you swing.$"

Ridgeholt_Gym_ARHU_Text_ForemanAdvice:
	.string "FOREMAN: Felling permits left:\n"
	.string "{STR_VAR_1}.\p"
	.string "ABRAMS' POKéMON don't mind poison or\n"
	.string "burns. Some of them like it.\p"
	.string "So don't go leaning on status.\n"
	.string "Hit hard and hit honest.$"

Ridgeholt_Gym_ARHU_Text_ForemanOfferReset:
	.string "Want me to reset the yard for you?$"

Ridgeholt_Gym_ARHU_Text_ForemanPostVictory:
	.string "FOREMAN: Haven't seen him grin like\n"
	.string "that since the spring thaw.\p"
	.string "Cut what you like now. It's all\n"
	.string "kindling to a badge-holder.$"

Ridgeholt_Gym_ARHU_Text_TallyOver:
	.string "ABRAMS: Stop.\p"
	.string "Count the stumps behind you.\p"
	.string "More than three. You took what you\n"
	.string "wanted, not what you needed.\p"
	.string "Go back to the gate. Try again.$"

Ridgeholt_Gym_ARHU_Text_Statue:
	.string "RIDGEHOLT POKéMON GYM\n"
	.string "THE TIMBER YARD$"

Ridgeholt_Gym_ARHU_Text_StatueCertified:
	.string "RIDGEHOLT POKéMON GYM\n"
	.string "THE TIMBER YARD\p"
	.string "ABRAMS' CERTIFIED TRAINERS:\n"
	.string "{PLAYER}$"

Ridgeholt_Gym_ARHU_Text_JebIntro:
	.string "Hold it! Nobody walks this lane\n"
	.string "without trading a swing or two!$"

Ridgeholt_Gym_ARHU_Text_JebDefeat:
	.string "Timber-r-r...$"

Ridgeholt_Gym_ARHU_Text_JebPost:
	.string "ABRAMS once felled a tree for every\n"
	.string "trainer that beat him. Ran out of\l"
	.string "trees. Not trainers who tried.$"

Ridgeholt_Gym_ARHU_Text_HankIntro:
	.string "I split two cords before sunrise.\n"
	.string "You're just a warm-up!$"

Ridgeholt_Gym_ARHU_Text_HankDefeat:
	.string "Huh. You swing straight.$"

Ridgeholt_Gym_ARHU_Text_HankPost:
	.string "Up ahead is the boss.\p"
	.string "He trains at dawn, facing the sun,\n"
	.string "until his arms shake. Then he trains\l"
	.string "some more.$"

Ridgeholt_Gym_ARHU_Text_MaeIntro:
	.string "You cut your way back here? For me?\n"
	.string "That'll cost you!$"

Ridgeholt_Gym_ARHU_Text_MaeDefeat:
	.string "Worth it? Maybe!$"

Ridgeholt_Gym_ARHU_Text_MaePost:
	.string "This corner's a trap, you know. Every\n"
	.string "tree you fell to get here is a tree\l"
	.string "you don't get to fell later.$"

Ridgeholt_Gym_ARHU_Text_WaltIntro:
	.string "Forty winters in this yard. Let's see\n"
	.string "what the valley sends us now.$"

Ridgeholt_Gym_ARHU_Text_WaltDefeat:
	.string "Good wood. Good grain.$"

Ridgeholt_Gym_ARHU_Text_WaltPost:
	.string "Burns, poison... ABRAMS' kind just\n"
	.string "gets angrier. I've seen trainers\l"
	.string "make that mistake for forty years.$"

Ridgeholt_Gym_ARHU_Text_AbramsIntro:
	.string "You counted. Good.\p"
	.string "Every morning I face the sun and I\n"
	.string "swing until there is nothing left to\l"
	.string "swing with.\p"
	.string "The body is the only blade that\n"
	.string "doesn't rust if you use it.\p"
	.string "My team learned the same. Pain\n"
	.string "doesn't slow them down. It sharpens\l"
	.string "them.\p"
	.string "I am ABRAMS of RIDGEHOLT.\n"
	.string "Show me what's left of you.$"

Ridgeholt_Gym_ARHU_Text_AbramsDefeat:
	.string "...Ha.\p"
	.string "The tree doesn't fall to the\n"
	.string "strongest swing. It falls to the\l"
	.string "one that keeps coming.$"

Ridgeholt_Gym_ARHU_Text_ReceivedBadge:
	.string "{PLAYER} received the HEARTWOOD BADGE\n"
	.string "from ABRAMS.$"

Ridgeholt_Gym_ARHU_Text_BadgeInfo:
	.string "The HEARTWOOD BADGE. The part of the\n"
	.string "tree that stays standing when the\l"
	.string "rest of it rots.\p"
	.string "It lets you use FLASH outside of\n"
	.string "battle. The mountain has dark places.\l"
	.string "So will the road ahead.$"

Ridgeholt_Gym_ARHU_Text_ExplainFlash:
	.string "That HM is FLASH. It lights the dark\n"
	.string "around you.\p"
	.string "That cave at the split you couldn't\n"
	.string "see through? Go back with this.\l"
	.string "There's more down there than rock.$"

Ridgeholt_Gym_ARHU_Text_GiveTM:
	.string "And take this. It's how my team\n"
	.string "fights.$"

Ridgeholt_Gym_ARHU_Text_ExplainTM:
	.string "That's FACADE. When your POKéMON is\n"
	.string "burned, poisoned or paralyzed, it\l"
	.string "hits twice as hard.\p"
	.string "Let the hurt make you stronger,\n"
	.string "{PLAYER}. Not smaller.$"

Ridgeholt_Gym_ARHU_Text_AbramsPostBattle:
	.string "VICTORIA's waiting in my cabin, I\n"
	.string "expect. Pretending she isn't.\p"
	.string "...Don't tell her I said that.$"
