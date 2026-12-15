MtPyre_3F_MapScripts::
	.byte 0

MtPyre_3F_EventScript_William::
	trainerbattle_single TRAINER_WILLIAM, MtPyre_3F_Text_WilliamIntro, MtPyre_3F_Text_WilliamDefeat
	msgbox MtPyre_3F_Text_WilliamPostBattle, MSGBOX_AUTOCLOSE
	end

MtPyre_3F_EventScript_Kayla::
	trainerbattle_single TRAINER_KAYLA, MtPyre_3F_Text_KaylaIntro, MtPyre_3F_Text_KaylaDefeat
	msgbox MtPyre_3F_Text_KaylaPostBattle, MSGBOX_AUTOCLOSE
	end

MtPyre_3F_EventScript_Gabrielle::
	trainerbattle_single TRAINER_GABRIELLE_1, MtPyre_3F_Text_GabrielleIntro, MtPyre_3F_Text_GabrielleDefeat, MtPyre_3F_EventScript_RegisterGabrielle
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, MtPyre_3F_EventScript_RematchGabrielle
	msgbox MtPyre_3F_Text_GabriellePostBattle, MSGBOX_DEFAULT
	release
	end

MtPyre_3F_EventScript_RegisterGabrielle::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox MtPyre_3F_Text_GabrielleRegister, MSGBOX_DEFAULT
	register_matchcall TRAINER_GABRIELLE_1
	release
	end

MtPyre_3F_EventScript_RematchGabrielle::
	trainerbattle_rematch TRAINER_GABRIELLE_1, MtPyre_3F_Text_GabrielleRematchIntro, MtPyre_3F_Text_GabrielleRematchDefeat
	msgbox MtPyre_3F_Text_GabriellePostRematch, MSGBOX_AUTOCLOSE
	end

MtPyre_3F_Text_WilliamIntro:
	.string "れいげん　あらたかな　やまの　ちからで\n"
	.string "サイコパワーの　アップした　わたしに\l"
	.string "こどもの　おまえが　かてるかな！？$"

MtPyre_3F_Text_WilliamDefeat:
	.string "アップ　アップ⋯⋯$"

MtPyre_3F_Text_WilliamPostBattle:
	.string "わたしの　サイコパワーは　かくじつに\n"
	.string "つよく　なっている　はずなのに⋯⋯$"

MtPyre_3F_Text_KaylaIntro:
	.string "おほほほほっ！\p"
	.string "ここは　あなたの　ような　こどもが\n"
	.string "くる　ばしょ　では　ないのよっ！$"

MtPyre_3F_Text_KaylaDefeat:
	.string "あっさり　まけたわっ⋯⋯！$"

MtPyre_3F_Text_KaylaPostBattle:
	.string "まだまだ　しゅぎょうが　たりないのね⋯⋯\n"
	.string "さんちょうを　めざすわよ⋯⋯！\p"
	.string "ファイト！　わたし！$"

MtPyre_3F_Text_GabrielleIntro:
	.string "あなたは　なぜ　ここへ⋯⋯？$"

MtPyre_3F_Text_GabrielleDefeat:
	.string "すごいわ！\n"
	.string "あなたは　すてきな　トレーナーさんね$"

MtPyre_3F_Text_GabriellePostBattle:
	.string "いまはもう　いない　ポケモン\n"
	.string "いま　いっしょに　いる　ポケモン\p"
	.string "それに\n"
	.string "これから　であう　ポケモン⋯⋯\p"
	.string "すべて　たいせつな　ポケモン　なのよ\n"
	.string "おぼえて　おいて　くださいね$"

MtPyre_3F_Text_GabrielleRegister:
	.string "あなたの　ポケモンが　そだったら\n"
	.string "みてみたいわ⋯⋯\l"
	.string "さあ　ポケナビを　だして$"

MtPyre_3F_Text_GabrielleRematchIntro:
	.string "あら　あなたは⋯⋯\n"
	.string "そだてた　ポケモン　みせてくれるの？$"

MtPyre_3F_Text_GabrielleRematchDefeat:
	.string "ほんとうに　すごいわ！\n"
	.string "あなたは　すてきね$"

MtPyre_3F_Text_GabriellePostRematch:
	.string "いまはもう　いない　ポケモン\n"
	.string "いま　いっしょに　いる　ポケモン\p"
	.string "それに\n"
	.string "これから　であう　ポケモン⋯⋯\p"
	.string "すべて　たいせつな　ポケモン　なのよ\n"
	.string "おぼえて　くれて　いたのね$"
