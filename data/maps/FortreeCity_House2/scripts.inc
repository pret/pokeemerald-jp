FortreeCity_House2_MapScripts::
	.byte 0

FortreeCity_House2_EventScript_HiddenPowerGiver::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_TM_HIDDEN_POWER, FortreeCity_House2_EventScript_ExplainHiddenPower
	call_if_unset FLAG_MET_HIDDEN_POWER_GIVER, FortreeCity_House2_EventScript_Greeting
	msgbox FortreeCity_House2_Text_CoinInWhichHand, MSGBOX_DEFAULT
	multichoice 21, 8, MULTI_RIGHTLEFT, TRUE
	switch VAR_RESULT
	case 1, FortreeCity_House2_EventScript_WrongGuess
	msgbox FortreeCity_House2_Text_CorrectTryAgainWhichHand, MSGBOX_DEFAULT
	multichoice 21, 8, MULTI_RIGHTLEFT, TRUE
	switch VAR_RESULT
	case 1, FortreeCity_House2_EventScript_WrongGuess
	msgbox FortreeCity_House2_Text_CorrectTryAgainWhichHand2, MSGBOX_DEFAULT
	multichoice 21, 8, MULTI_RIGHTLEFT, TRUE
	switch VAR_RESULT
	case 0, FortreeCity_House2_EventScript_WrongGuess
	msgbox FortreeCity_House2_Text_YourHiddenPowerHasAwoken, MSGBOX_DEFAULT
	giveitem ITEM_TM_HIDDEN_POWER
	goto_if_eq VAR_RESULT, 0, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_TM_HIDDEN_POWER
	msgbox FortreeCity_House2_Text_ExplainHiddenPower, MSGBOX_DEFAULT
	release
	end

FortreeCity_House2_EventScript_Greeting::
	msgbox FortreeCity_House2_Text_HiddenPowersArousedByNature, MSGBOX_DEFAULT
	setflag FLAG_MET_HIDDEN_POWER_GIVER
	return

FortreeCity_House2_EventScript_ExplainHiddenPower::
	msgbox FortreeCity_House2_Text_ExplainHiddenPower, MSGBOX_DEFAULT
	release
	end

FortreeCity_House2_EventScript_WrongGuess::
	msgbox FortreeCity_House2_Text_YouGuessedWrong, MSGBOX_DEFAULT
	release
	end

FortreeCity_House2_Text_HiddenPowersArousedByNature:
	.string "ひとも　ポケモンも\n"
	.string "しぜんの　なかで　くらすことで\l"
	.string "もともとの　パワーが　めざめる⋯⋯$"

FortreeCity_House2_Text_CoinInWhichHand:
	.string "おぬしの　パワーが　めざめているか\n"
	.string "たしかめると　するかの⋯⋯\p"
	.string "どれ⋯⋯　わしの　みぎてと　ひだりて\n"
	.string "どちらに　コインが　はいっておるか\l"
	.string "ちょっかんで　えらんで　みなさい$"

FortreeCity_House2_Text_CorrectTryAgainWhichHand:
	.string "おお！　せいかい　じゃ！\p"
	.string "つぎは　みぎてと　ひだりて\n"
	.string "どちらに　コインが　はいっておるか\l"
	.string "ちょっかんで　えらんで　みなさい$"

FortreeCity_House2_Text_CorrectTryAgainWhichHand2:
	.string "おお！　せいかい　じゃ！\p"
	.string "つぎは　みぎてと　ひだりて\n"
	.string "どちらに　コインが　はいっておるか\l"
	.string "ちょっかんで　えらんで　みなさい$"

FortreeCity_House2_Text_YourHiddenPowerHasAwoken:
	.string "おお！　みごと　じゃ！\n"
	.string "おぬしの　パワーは　めざめているの！\p"
	.string "これを　あげるから\n"
	.string "おぬしの　ポケモンも　パワーを\l"
	.string "めざめさせて　やると　ええぞ！$"

FortreeCity_House2_Text_ExplainHiddenPower:
	.string "めざめるパワーは　ポケモンによって\n"
	.string "いりょくが　かわる　わざ　なんじゃよ！$"

FortreeCity_House2_Text_YouGuessedWrong:
	.string "ざんねん⋯⋯\n"
	.string "はずれ　じゃ⋯⋯$"
