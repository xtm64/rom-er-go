GenevieveMtn_Cave_ARHU_MapScripts::
	map_script MAP_SCRIPT_ON_FRAME_TABLE, CaveHole_CheckFallDownHole
	map_script MAP_SCRIPT_ON_TRANSITION, CaveHole_FixCrackedGround
	map_script MAP_SCRIPT_ON_RESUME, GenevieveMtn_Cave_ARHU_SetHoleWarp
	.byte 0

@ Cracked floors give way into the Hollow below. The right-hand crack drops into MIRA's chamber.
GenevieveMtn_Cave_ARHU_SetHoleWarp:
	setstepcallback STEP_CB_CRACKED_FLOOR
	setholewarp MAP_GENEVIEVE_MTN_HOLLOW_ARHU
	end

GenevieveMtn_Cave_ARHU_EventScript_Otis::
	trainerbattle_single TRAINER_GENEVIEVE_CAVE_OTIS, GenevieveMtn_Cave_ARHU_Text_OtisIntro, GenevieveMtn_Cave_ARHU_Text_OtisDefeat
	msgbox GenevieveMtn_Cave_ARHU_Text_OtisPost, MSGBOX_AUTOCLOSE
	end

GenevieveMtn_Cave_ARHU_Text_OtisIntro:
	.string "Who's there? Show yourself!\n"
	.string "...Oh. Another lost one. Battle me so\lI know you're real.$"

GenevieveMtn_Cave_ARHU_Text_OtisDefeat:
	.string "Real. Definitely real.$"

GenevieveMtn_Cave_ARHU_Text_OtisPost:
	.string "My lamp died an hour ago. I've been\n"
	.string "following the drip of the water.\p...I think it's following me back.$"

GenevieveMtn_Cave_ARHU_EventScript_Maeve::
	trainerbattle_single TRAINER_GENEVIEVE_CAVE_MAEVE, GenevieveMtn_Cave_ARHU_Text_MaeveIntro, GenevieveMtn_Cave_ARHU_Text_MaeveDefeat
	msgbox GenevieveMtn_Cave_ARHU_Text_MaevePost, MSGBOX_AUTOCLOSE
	end

GenevieveMtn_Cave_ARHU_Text_MaeveIntro:
	.string "Fufufu... Do you hear them? They're\n"
	.string "whispering about you.$"

GenevieveMtn_Cave_ARHU_Text_MaeveDefeat:
	.string "Fufu... they stopped whispering.\n"
	.string "They're laughing now.$"

GenevieveMtn_Cave_ARHU_Text_MaevePost:
	.string "The ghosts on this mountain aren't\n"
	.string "angry. They're lonely.\pPeople come up here and never quite\l"
	.string "leave, you know.$"

GenevieveMtn_Cave_ARHU_EventScript_Ribbon::
	msgbox GenevieveMtn_Cave_ARHU_Text_Ribbon, MSGBOX_SIGN
	end

GenevieveMtn_Cave_ARHU_Text_Ribbon:
	.string "A torn hair ribbon is caught on the\n"
	.string "rock.\p"
	.string "There are footprints on the cracked\n"
	.string "floor ahead... and then nothing.$"

GenevieveMtn_Cave_ARHU_EventScript_Whisper::
	msgbox GenevieveMtn_Cave_ARHU_Text_Whisper, MSGBOX_SIGN
	end

GenevieveMtn_Cave_ARHU_Text_Whisper:
	.string "Something brushes past your shoulder.\p"
	.string "...No one is there.$"

GenevieveMtn_Cave_ARHU_EventScript_Footsteps::
	msgbox GenevieveMtn_Cave_ARHU_Text_Footsteps, MSGBOX_SIGN
	end

GenevieveMtn_Cave_ARHU_Text_Footsteps:
	.string "You hear footsteps behind you.\n"
	.string "They stop when you stop.$"
