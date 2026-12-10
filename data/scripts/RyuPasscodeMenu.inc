
MC_GC_GiftCodeNPC::
	lock
	msgbox MC_GC_GiftIntro MSGBOX_DEFAULT
	waitmessage
	closemessage
	setvar VAR_TEMP_0, 0
	goto MC_GC_MENU

MC_GC_MENU::
	numberentry 0, 9, 3
	switch VAR_RESULT
	case 649, MasterBallReward
	case 622, KoutaMawileReward
	case 550, OldCoinReward
	case 120, SketchMewReward
	goto MC_GC_NOREWARDSCCR

MC_GC_NOREWARDSCCR::
	msgbox MC_GC_NOREWARD MSGBOX_DEFAULT
	closemessage
	release
	end

MC_GC_PrepareReward::
	special RyuGenerateReward
	setvar VAR_TEMP_0, 0
	msgbox MC_GC_RewardReceived MSGBOX_DEFAULT
	goto MC_GC_GetReward

MC_GC_GetReward::
	switch VAR_RESULT
	case 649, MasterBallReward
	case 622, KoutaMawileReward
	msgbox MC_GC_NOREWARD MSGBOX_DEFAULT
	closemessage
	release
	end
	
MasterBallReward::
	goto_if_set FLAG_RYU_PASSCODE_MASTERBALL, MC_GC_Received
	msgbox MasterBallRewardMsg MSGBOX_DEFAULT
	playfanfare MUS_ME_BACHI
	waitfanfare
	closemessage
	additem ITEM_MASTER_BALL, 1
	setflag FLAG_RYU_PASSCODE_MASTERBALL
	release
	end
	
KoutaMawileReward::
	goto_if_set FLAG_RYU_PASSCODE_KOUTA, MC_GC_Received
	getpartysize
	compare VAR_RESULT, PARTY_SIZE
	goto_if_eq MC_GC_NoPartySpace
	special RyuGiveKoutaMawile
	setmonmove VAR_TEMP_3, 0, MOVE_CRUNCH
	setmonmove VAR_TEMP_3, 1, MOVE_BRICK_BREAK
	setmonmove VAR_TEMP_3, 2, MOVE_IRON_HEAD
	setmonmove VAR_TEMP_3, 3, MOVE_PLAY_ROUGH
	additem ITEM_EXPERT_BELT, 1
	addvar VAR_TEMP_3, 1
	buffernumberstring 0, VAR_TEMP_3
	msgbox MSG_KOUTA_GIFT MSGBOX_DEFAULT
	setflag FLAG_RYU_PASSCODE_KOUTA
	release
	end

OldCoinReward::
	goto_if_set FLAG_RYU_OLDCOIN_PASSCODE, MC_GC_Received
	additem ITEM_ANCIENT_COIN, 1
	msgbox MC_GC_OldCoinMsg
	setflag FLAG_RYU_OLDCOIN_PASSCODE
	release
	end

SketchMewReward::
	call_if_unset FLAG_SYS_GAME_CLEAR, MC_GC_NotChampion
	goto_if_set FLAG_TOBY_PASSCODE_MEW, MC_GC_Received
	getpartysize
	compare VAR_RESULT, PARTY_SIZE
	goto_if_eq MC_GC_NoPartySpace
	special TobyGiveSketchMew
	setmonmove VAR_TEMP_3, 0, MOVE_SKETCH
	setmonmove VAR_TEMP_3, 1, MOVE_METRONOME
	setmonmove VAR_TEMP_3, 2, MOVE_NONE
	setmonmove VAR_TEMP_3, 3, MOVE_NONE
	additem ITEM_ANCIENT_COIN, 1
	buffernumberstring 0, VAR_TEMP_3
	msgbox MSG_MEW_GIFT MSGBOX_DEFAULT
	setflag FLAG_TOBY_PASSCODE_MEW
	release
	end

MC_GC_NoPartySpace::
	msgbox MC_GC_NoPartySpaceMsg MSGBOX_DEFAULT
	release
	end

MSG_KOUTA_GIFT:
	.string "A level 80 Adamant Mawile with\ncustom moves, as well as an Expert Belt.\pIt's in slot {STR_VAR_1} of your party!\nCongrats on doing the contest challenge!\pThere's a message attached:\nRyuhouji: Thanks for playing\l{COLOR LIGHT_GREEN}{SHADOW GREEN}Emerald Enhanced!$"

MSG_MEW_GIFT:
	.string "A Mew with Sketch!\pChoose wisely, as Sketch can not\nbe relearned.\pI've also given you an Old Coin, in\ncase you wish to change its nature!$"

MC_GC_NoPartySpaceMsg:
	.string "Your party is full!$"
	
MC_GC_NotChampion::
	msgbox MC_GC_NotChampionMsg MSGBOX_DEFAULT
	release
	end
	
MC_GC_Received::
	msgbox MC_GC_ReceivedMsg MSGBOX_DEFAULT
	release
	end
	
MC_GC_NOREWARD:
	.string "Nothing!$"
	
MasterBallRewardMsg:
	.string "A Master Ball!$"
	
MC_GC_NotChampionMsg:
	.string "Sorry, this reward is reserved for\n"
	.string "regional champions!$"
	
MC_GC_ReceivedMsg:
	.string "Nothing! because you have already\n"
	.string "redeemed this code!$"
	
MC_GC_RewardReceived:
	.string "You entered {STR_VAR_1}.\pYour Reward is: $"

MC_GC_OldCoinMsg:
	.string "An Old Coin!\pUse this item at the Pokémon\nTemperament trainer on Route 117!$"
	
MC_GC_GiftIntro:
	.string "Welcome to the Redemption Corner.\pEnter the passcode you were given,\nand I'll tell you what you won.$"

