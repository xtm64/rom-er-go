Earnest_Apartment_ARHU_MapScripts::
	.byte 0

Earnest_Apartment_ARHU_EventScript_FrontDesk::
	lock
	faceplayer
	msgbox Earnest_Apartment_ARHU_Text_Welcome, MSGBOX_DEFAULT
	special GetPlayerSecretBaseId
	copyvar VAR_0x8008, VAR_RESULT
	goto Earnest_Apartment_ARHU_EventScript_OfferBasic
	end

Earnest_Apartment_ARHU_EventScript_OfferBasic::
	msgbox Earnest_Apartment_ARHU_Text_OfferBasic, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Earnest_Apartment_ARHU_EventScript_OfferModern
	goto_if_eq VAR_0x8008, SECRET_BASE_APARTMENT_BASIC, Earnest_Apartment_ARHU_EventScript_AlreadyHave
	checkmoney 1000
	goto_if_eq VAR_RESULT, FALSE, Earnest_Apartment_ARHU_EventScript_NotEnoughMoney
	goto_if_ne VAR_0x8008, 0, Earnest_Apartment_ARHU_EventScript_ConfirmMoveBasic
	goto Earnest_Apartment_ARHU_EventScript_BuyBasic
	end

Earnest_Apartment_ARHU_EventScript_ConfirmMoveBasic::
	msgbox Earnest_Apartment_ARHU_Text_ConfirmMove, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Earnest_Apartment_ARHU_EventScript_NoThanks
	special MoveOutOfSecretBaseFromOutside
	goto Earnest_Apartment_ARHU_EventScript_BuyBasic
	end

Earnest_Apartment_ARHU_EventScript_BuyBasic::
	removemoney 1000
	playse SE_SHOP
	setvar VAR_0x8004, SECRET_BASE_APARTMENT_BASIC
	special SetPlayerApartmentBase
	setvar VAR_0x8004, 0
	msgbox Earnest_Apartment_ARHU_Text_BoughtBasic, MSGBOX_DEFAULT
	release
	end

Earnest_Apartment_ARHU_EventScript_OfferModern::
	msgbox Earnest_Apartment_ARHU_Text_OfferModern, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Earnest_Apartment_ARHU_EventScript_OfferGirly
	goto_if_eq VAR_0x8008, SECRET_BASE_APARTMENT_MODERN, Earnest_Apartment_ARHU_EventScript_AlreadyHave
	checkmoney 3000
	goto_if_eq VAR_RESULT, FALSE, Earnest_Apartment_ARHU_EventScript_NotEnoughMoney
	goto_if_ne VAR_0x8008, 0, Earnest_Apartment_ARHU_EventScript_ConfirmMoveModern
	goto Earnest_Apartment_ARHU_EventScript_BuyModern
	end

Earnest_Apartment_ARHU_EventScript_ConfirmMoveModern::
	msgbox Earnest_Apartment_ARHU_Text_ConfirmMove, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Earnest_Apartment_ARHU_EventScript_NoThanks
	special MoveOutOfSecretBaseFromOutside
	goto Earnest_Apartment_ARHU_EventScript_BuyModern
	end

Earnest_Apartment_ARHU_EventScript_BuyModern::
	removemoney 3000
	playse SE_SHOP
	setvar VAR_0x8004, SECRET_BASE_APARTMENT_MODERN
	special SetPlayerApartmentBase
	setvar VAR_0x8004, 0
	msgbox Earnest_Apartment_ARHU_Text_BoughtModern, MSGBOX_DEFAULT
	release
	end

Earnest_Apartment_ARHU_EventScript_OfferGirly::
	msgbox Earnest_Apartment_ARHU_Text_OfferGirly, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Earnest_Apartment_ARHU_EventScript_OfferLuxury
	goto_if_eq VAR_0x8008, SECRET_BASE_APARTMENT_GIRLY, Earnest_Apartment_ARHU_EventScript_AlreadyHave
	checkmoney 3000
	goto_if_eq VAR_RESULT, FALSE, Earnest_Apartment_ARHU_EventScript_NotEnoughMoney
	goto_if_ne VAR_0x8008, 0, Earnest_Apartment_ARHU_EventScript_ConfirmMoveGirly
	goto Earnest_Apartment_ARHU_EventScript_BuyGirly
	end

Earnest_Apartment_ARHU_EventScript_ConfirmMoveGirly::
	msgbox Earnest_Apartment_ARHU_Text_ConfirmMove, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Earnest_Apartment_ARHU_EventScript_NoThanks
	special MoveOutOfSecretBaseFromOutside
	goto Earnest_Apartment_ARHU_EventScript_BuyGirly
	end

Earnest_Apartment_ARHU_EventScript_BuyGirly::
	removemoney 3000
	playse SE_SHOP
	setvar VAR_0x8004, SECRET_BASE_APARTMENT_GIRLY
	special SetPlayerApartmentBase
	setvar VAR_0x8004, 0
	msgbox Earnest_Apartment_ARHU_Text_BoughtGirly, MSGBOX_DEFAULT
	release
	end

Earnest_Apartment_ARHU_EventScript_OfferLuxury::
	msgbox Earnest_Apartment_ARHU_Text_OfferLuxury, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Earnest_Apartment_ARHU_EventScript_NoThanks
	goto_if_eq VAR_0x8008, SECRET_BASE_APARTMENT_LUXURY, Earnest_Apartment_ARHU_EventScript_AlreadyHave
	checkmoney 10000
	goto_if_eq VAR_RESULT, FALSE, Earnest_Apartment_ARHU_EventScript_NotEnoughMoney
	goto_if_ne VAR_0x8008, 0, Earnest_Apartment_ARHU_EventScript_ConfirmMoveLuxury
	goto Earnest_Apartment_ARHU_EventScript_BuyLuxury
	end

Earnest_Apartment_ARHU_EventScript_ConfirmMoveLuxury::
	msgbox Earnest_Apartment_ARHU_Text_ConfirmMove, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Earnest_Apartment_ARHU_EventScript_NoThanks
	special MoveOutOfSecretBaseFromOutside
	goto Earnest_Apartment_ARHU_EventScript_BuyLuxury
	end

Earnest_Apartment_ARHU_EventScript_BuyLuxury::
	removemoney 10000
	playse SE_SHOP
	setvar VAR_0x8004, SECRET_BASE_APARTMENT_LUXURY
	special SetPlayerApartmentBase
	setvar VAR_0x8004, 0
	msgbox Earnest_Apartment_ARHU_Text_BoughtLuxury, MSGBOX_DEFAULT
	release
	end

Earnest_Apartment_ARHU_EventScript_AlreadyHave::
	msgbox Earnest_Apartment_ARHU_Text_AlreadyHave, MSGBOX_DEFAULT
	release
	end

Earnest_Apartment_ARHU_EventScript_NotEnoughMoney::
	msgbox Earnest_Apartment_ARHU_Text_NotEnoughMoney, MSGBOX_DEFAULT
	release
	end

Earnest_Apartment_ARHU_EventScript_NoThanks::
	msgbox Earnest_Apartment_ARHU_Text_NoThanks, MSGBOX_DEFAULT
	release
	end

Earnest_Apartment_ARHU_EventScript_Doorman::
	lock
	faceplayer
	special GetPlayerSecretBaseId
	goto_if_eq VAR_RESULT, 0, Earnest_Apartment_ARHU_EventScript_DoormanNoRoom
	goto_if_lt VAR_RESULT, SECRET_BASE_APARTMENT_BASIC, Earnest_Apartment_ARHU_EventScript_DoormanOtherBase
	msgbox Earnest_Apartment_ARHU_Text_DoormanWelcome, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Earnest_Apartment_ARHU_EventScript_DoormanCancel
	closemessage
	setvar VAR_INIT_SECRET_BASE, 1
	playse SE_EXIT
	setflag FLAG_HIDE_SECRET_BASE_TRAINER
	special EnterApartmentBase
	setvar VAR_SECRET_BASE_INITIALIZED, 0
	waitstate
	end

Earnest_Apartment_ARHU_EventScript_DoormanNoRoom::
	msgbox Earnest_Apartment_ARHU_Text_DoormanNoRoom, MSGBOX_DEFAULT
	release
	end

Earnest_Apartment_ARHU_EventScript_DoormanOtherBase::
	msgbox Earnest_Apartment_ARHU_Text_DoormanOtherBase, MSGBOX_DEFAULT
	release
	end

Earnest_Apartment_ARHU_EventScript_DoormanCancel::
	release
	end

Earnest_Apartment_ARHU_EventScript_Resident::
	msgbox Earnest_Apartment_ARHU_Text_Resident, MSGBOX_NPC
	end

Earnest_Apartment_ARHU_Text_OfferBasic:
	.string "A simple, tidy room. Plenty of\n"
	.string "space to start your collection.\p"
	.string "The BASIC ROOM is ¥1,000.\n"
	.string "Shall I put it on your account?$"

Earnest_Apartment_ARHU_Text_BoughtBasic:
	.string "Thank you! Your BASIC ROOM is ready.\p"
	.string "Use the RESIDENTS' DOOR over there.\n"
	.string "Your PC inside holds your\l"
	.string "DECORATIONS and TOYS.$"

Earnest_Apartment_ARHU_Text_OfferModern:
	.string "A sleek, upgraded room with clean\n"
	.string "lines and room to grow.\p"
	.string "The MODERN ROOM is ¥3,000.\n"
	.string "Shall I put it on your account?$"

Earnest_Apartment_ARHU_Text_BoughtModern:
	.string "Thank you! Your MODERN ROOM is ready.\p"
	.string "Use the RESIDENTS' DOOR over there.\n"
	.string "Your PC inside holds your\l"
	.string "DECORATIONS and TOYS.$"

Earnest_Apartment_ARHU_Text_OfferGirly:
	.string "A bright, cute room, great for\n"
	.string "MATS and plush TOYS.\p"
	.string "The GIRLY ROOM is ¥3,000.\n"
	.string "Shall I put it on your account?$"

Earnest_Apartment_ARHU_Text_BoughtGirly:
	.string "Thank you! Your GIRLY ROOM is ready.\p"
	.string "Use the RESIDENTS' DOOR over there.\n"
	.string "Your PC inside holds your\l"
	.string "DECORATIONS and TOYS.$"

Earnest_Apartment_ARHU_Text_OfferLuxury:
	.string "Our finest suite. Spacious, grand,\n"
	.string "and made for a true champion.\p"
	.string "The LUXURY ROOM is ¥10,000.\n"
	.string "Shall I put it on your account?$"

Earnest_Apartment_ARHU_Text_BoughtLuxury:
	.string "Thank you! Your LUXURY ROOM is ready.\p"
	.string "Use the RESIDENTS' DOOR over there.\n"
	.string "Your PC inside holds your\l"
	.string "DECORATIONS and TOYS.$"

Earnest_Apartment_ARHU_Text_Welcome:
	.string "Welcome to EARNEST APARTMENTS!\p"
	.string "Every room is a blank canvas for\n"
	.string "your TOYS, MATS and DECORATIONS.\p"
	.string "Perfect for a contest champion.\n"
	.string "Let me show you our floor plans.$"

Earnest_Apartment_ARHU_Text_AlreadyHave:
	.string "You already live in that room.\n"
	.string "Visit the RESIDENTS' DOOR.$"

Earnest_Apartment_ARHU_Text_NotEnoughMoney:
	.string "I'm sorry, but you don't have\n"
	.string "enough money for that plan.$"

Earnest_Apartment_ARHU_Text_NoThanks:
	.string "Come back any time. Our rooms are\n"
	.string "always open to champions.$"

Earnest_Apartment_ARHU_Text_ConfirmMove:
	.string "You already have a SECRET BASE.\p"
	.string "Moving here returns all your\n"
	.string "DECORATIONS to your PC.\p"
	.string "Is that all right?$"

Earnest_Apartment_ARHU_Text_DoormanWelcome:
	.string "Welcome home.\n"
	.string "Would you like to go up to your room?$"

Earnest_Apartment_ARHU_Text_DoormanNoRoom:
	.string "You haven't picked a floor plan yet.\n"
	.string "See the front desk, on the left.$"

Earnest_Apartment_ARHU_Text_DoormanOtherBase:
	.string "Your SECRET BASE is somewhere out\n"
	.string "in the wild.\p"
	.string "The front desk can move you in\n"
	.string "here, if you like.$"

Earnest_Apartment_ARHU_Text_Resident:
	.string "They built this place for the new\n"
	.string "SAFARI rookies and contest winners.\p"
	.string "My room has a JIGGLYPUFF DOLL on the\n"
	.string "shelf. Isn't it cute?$"
