Roulette_EventScript_Table1::
	checkitem ITEM_COIN_CASE
	goto_if_eq VAR_RESULT, FALSE, MauvilleCity_GameCorner_EventScript_NoCoinCase
	setvar VAR_0x8004, 0
	getpokenewsactive POKENEWS_GAME_CORNER
	goto_if_eq VAR_RESULT, FALSE, Roulette_EventScript_Play
	addvar VAR_0x8004, ROULETTE_SPECIAL_RATE
	goto Roulette_EventScript_Play
	end

Roulette_EventScript_Table2::
	checkitem ITEM_COIN_CASE
	goto_if_eq VAR_RESULT, FALSE, MauvilleCity_GameCorner_EventScript_NoCoinCase
	setvar VAR_0x8004, 1
	getpokenewsactive POKENEWS_GAME_CORNER
	goto_if_eq VAR_RESULT, FALSE, Roulette_EventScript_Play
	addvar VAR_0x8004, ROULETTE_SPECIAL_RATE
	goto Roulette_EventScript_Play
	end

Roulette_EventScript_Play::
	special PlayRoulette
	end

Roulette_Text_PlayMinimumWagerIsX::
	.string "ここは　レート{STR_VAR_1}の　ルーレットだい　です\n"
	.string "ルーレットで　あそびますか？$"

Roulette_Text_NotEnoughCoins::
	.string "コインが　たりません$"

Roulette_Text_SpecialRateTable::
	.string "ほんじつ　このだいでは\n"
	.string "レート　アップ　じっしちゅう！$"

Roulette_Text_ControlsInstruction::
	.string "ベットする　わくを　じゅうじボタンで　えらんで\n"
	.string "Aボタンで　けってい　します$"

Roulette_Text_ItsAHit::
	.string "あたりー！$"

Roulette_Text_Jackpot::
	.string "おおあたり！！$"

Roulette_Text_NothingDoing::
	.string "はずれー$"

Roulette_Text_YouveWonXCoins::
	.string "おめでとう　ございます！\n"
	.string "コイン　{STR_VAR_1}まい　はいります！$"

Roulette_Text_NoCoinsLeft::
	.string "コインが　なくなりました$"

Roulette_Text_KeepPlaying::
	.string "つづけて　あそびますか？$"

Roulette_Text_BoardWillBeCleared::
	.string "だいの　うえの　たまを\n"
	.string "クリア　します$"

@ Unused
Roulette_Text_YouDontHaveACoinCase::
	.string "コインケースを　もっていません！$"

Roulette_Text_CoinCaseIsFull::
	.string "コインが　いっぱいです！\n"
	.string "けいひんと　こうかん　して　ください$"
