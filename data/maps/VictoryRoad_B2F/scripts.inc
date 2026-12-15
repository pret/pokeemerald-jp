VictoryRoad_B2F_MapScripts::
	.byte 0

VictoryRoad_B2F_EventScript_Vito::
	trainerbattle_single TRAINER_VITO, VictoryRoad_B2F_Text_VitoIntro, VictoryRoad_B2F_Text_VitoDefeat
	msgbox VictoryRoad_B2F_Text_VitoPostBattle, MSGBOX_AUTOCLOSE
	end

VictoryRoad_B2F_EventScript_Owen::
	trainerbattle_single TRAINER_OWEN, VictoryRoad_B2F_Text_OwenIntro, VictoryRoad_B2F_Text_OwenDefeat
	msgbox VictoryRoad_B2F_Text_OwenPostBattle, MSGBOX_AUTOCLOSE
	end

VictoryRoad_B2F_EventScript_Caroline::
	trainerbattle_single TRAINER_CAROLINE, VictoryRoad_B2F_Text_CarolineIntro, VictoryRoad_B2F_Text_CarolineDefeat
	msgbox VictoryRoad_B2F_Text_CarolinePostBattle, MSGBOX_AUTOCLOSE
	end

VictoryRoad_B2F_EventScript_Julie::
	trainerbattle_single TRAINER_JULIE, VictoryRoad_B2F_Text_JulieIntro, VictoryRoad_B2F_Text_JulieDefeat
	msgbox VictoryRoad_B2F_Text_JuliePostBattle, MSGBOX_AUTOCLOSE
	end

VictoryRoad_B2F_EventScript_Felix::
	trainerbattle_single TRAINER_FELIX, VictoryRoad_B2F_Text_FelixIntro, VictoryRoad_B2F_Text_FelixDefeat
	msgbox VictoryRoad_B2F_Text_FelixPostBattle, MSGBOX_AUTOCLOSE
	end

VictoryRoad_B2F_EventScript_Dianne::
	trainerbattle_single TRAINER_DIANNE, VictoryRoad_B2F_Text_DianneIntro, VictoryRoad_B2F_Text_DianneDefeat
	msgbox VictoryRoad_B2F_Text_DiannePostBattle, MSGBOX_AUTOCLOSE
	end

VictoryRoad_B2F_Text_VitoIntro:
	.string "かぞく　ぜんいんで\n"
	.string "ポケモンの　しゅぎょうを　してたんだ！\l"
	.string "だれにも　まけないぜ！$"

VictoryRoad_B2F_Text_VitoDefeat:
	.string "おれの　かぞく　より　つよい！？\n"
	.string "そんなことって　あるのか！？$"

VictoryRoad_B2F_Text_VitoPostBattle:
	.string "かぞくの　だれよりも　つよかった　おれ⋯⋯\n"
	.string "いままで　だれにも　まけなかった　おれ⋯⋯\p"
	.string "だけど　じしん　なくしちゃったよ\n"
	.string "いえに　かえろうかなあ$"

VictoryRoad_B2F_Text_OwenIntro:
	.string "つよい　こどもが　いるって　ウワサだ！\n"
	.string "それって　きみの　ことかい？$"

VictoryRoad_B2F_Text_OwenDefeat:
	.string "たしかに　つよい！$"

VictoryRoad_B2F_Text_OwenPostBattle:
	.string "おれが　きいた　ウワサだと\n"
	.string "その　つよい　こども　ってのは\l"
	.string "トウカ　しゅっしん　らしいな！$"

VictoryRoad_B2F_Text_CarolineIntro:
	.string "そろそろ　へばって　きたかな？$"

VictoryRoad_B2F_Text_CarolineDefeat:
	.string "ぜんぜん　へばってないわ！$"

VictoryRoad_B2F_Text_CarolinePostBattle:
	.string "この　チャンピオンロードも\n"
	.string "ポケモンリーグも　ながちょうば！\l"
	.string "たいりょくには　ちゅうい　してね！$"

VictoryRoad_B2F_Text_JulieIntro:
	.string "ジムバッジを　たくさん　もってるからって\n"
	.string "ゆだん　しないでよ\l"
	.string "うえには　うえが　いるんだから！$"

VictoryRoad_B2F_Text_JulieDefeat:
	.string "あなたの　ほうが　うえね！$"

VictoryRoad_B2F_Text_JuliePostBattle:
	.string "じぶんの　あつめた　ジムバッジを　みて\n"
	.string "いままでの　トレーナーを　おもいだすのよ$"

VictoryRoad_B2F_Text_FelixIntro:
	.string "ここまで　きて\n"
	.string "きんちょう　して　おなかが　いたいんです！$"

VictoryRoad_B2F_Text_FelixDefeat:
	.string "ああ\n"
	.string "⋯⋯いたい$"

VictoryRoad_B2F_Text_FelixPostBattle:
	.string "もうすぐ　ポケモンリーグと　おもうと\n"
	.string "きんちょう　して　きんちょう　して！\l"
	.string "みため　ごまかすのが　せいいっぱい　です$"

VictoryRoad_B2F_Text_DianneIntro:
	.string "エリート　ちゅうの　エリートが　あつまる\n"
	.string "この　どうくつは　どうかしら？$"

VictoryRoad_B2F_Text_DianneDefeat:
	.string "ぜんぜん　どうじて　いないわ⋯⋯！$"

VictoryRoad_B2F_Text_DiannePostBattle:
	.string "あなた　どきょうが　あるのね\n"
	.string "きにいったわ　がんばって！$"
