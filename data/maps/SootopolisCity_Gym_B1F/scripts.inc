SootopolisCity_Gym_B1F_MapScripts::
	.byte 0

SootopolisCity_Gym_B1F_EventScript_Andrea::
	trainerbattle_single TRAINER_ANDREA, SootopolisCity_Gym_B1F_Text_AndreaIntro, SootopolisCity_Gym_B1F_Text_AndreaDefeat
	msgbox SootopolisCity_Gym_B1F_Text_AndreaPostBattle, MSGBOX_AUTOCLOSE
	end

SootopolisCity_Gym_B1F_EventScript_Crissy::
	trainerbattle_single TRAINER_CRISSY, SootopolisCity_Gym_B1F_Text_CrissyIntro, SootopolisCity_Gym_B1F_Text_CrissyDefeat
	msgbox SootopolisCity_Gym_B1F_Text_CrissyPostBattle, MSGBOX_AUTOCLOSE
	end

SootopolisCity_Gym_B1F_EventScript_Brianna::
	trainerbattle_single TRAINER_BRIANNA, SootopolisCity_Gym_B1F_Text_BriannaIntro, SootopolisCity_Gym_B1F_Text_BriannaDefeat
	msgbox SootopolisCity_Gym_B1F_Text_BriannaPostBattle, MSGBOX_AUTOCLOSE
	end

SootopolisCity_Gym_B1F_EventScript_Connie::
	trainerbattle_single TRAINER_CONNIE, SootopolisCity_Gym_B1F_Text_ConnieIntro, SootopolisCity_Gym_B1F_Text_ConnieDefeat
	msgbox SootopolisCity_Gym_B1F_Text_ConniePostBattle, MSGBOX_AUTOCLOSE
	end

SootopolisCity_Gym_B1F_EventScript_Bridget::
	trainerbattle_single TRAINER_BRIDGET, SootopolisCity_Gym_B1F_Text_BridgetIntro, SootopolisCity_Gym_B1F_Text_BridgetDefeat
	msgbox SootopolisCity_Gym_B1F_Text_BridgetPostBattle, MSGBOX_AUTOCLOSE
	end

SootopolisCity_Gym_B1F_EventScript_Olivia::
	trainerbattle_single TRAINER_OLIVIA, SootopolisCity_Gym_B1F_Text_OliviaIntro, SootopolisCity_Gym_B1F_Text_OliviaDefeat
	msgbox SootopolisCity_Gym_B1F_Text_OliviaPostBattle, MSGBOX_AUTOCLOSE
	end

SootopolisCity_Gym_B1F_EventScript_Tiffany::
	trainerbattle_single TRAINER_TIFFANY, SootopolisCity_Gym_B1F_Text_TiffanyIntro, SootopolisCity_Gym_B1F_Text_TiffanyDefeat
	msgbox SootopolisCity_Gym_B1F_Text_TiffanyPostBattle, MSGBOX_AUTOCLOSE
	end

SootopolisCity_Gym_B1F_EventScript_Bethany::
	trainerbattle_single TRAINER_BETHANY, SootopolisCity_Gym_B1F_Text_BethanyIntro, SootopolisCity_Gym_B1F_Text_BethanyDefeat
	msgbox SootopolisCity_Gym_B1F_Text_BethanyPostBattle, MSGBOX_AUTOCLOSE
	end

SootopolisCity_Gym_B1F_EventScript_Annika::
	trainerbattle_single TRAINER_ANNIKA, SootopolisCity_Gym_B1F_Text_AnnikaIntro, SootopolisCity_Gym_B1F_Text_AnnikaDefeat
	msgbox SootopolisCity_Gym_B1F_Text_AnnikaPostBattle, MSGBOX_AUTOCLOSE
	end

SootopolisCity_Gym_B1F_EventScript_Daphne::
	trainerbattle_single TRAINER_DAPHNE, SootopolisCity_Gym_B1F_Text_DaphneIntro, SootopolisCity_Gym_B1F_Text_DaphneDefeat
	msgbox SootopolisCity_Gym_B1F_Text_DaphnePostBattle, MSGBOX_AUTOCLOSE
	end

SootopolisCity_Gym_B1F_Text_AndreaIntro:
	.string "ジムリーダー　アダンさまに　おしえてもらった\n"
	.string "かれいな　テクニックを　みせたげる！$"

SootopolisCity_Gym_B1F_Text_AndreaDefeat:
	.string "アダンさま　ごめんね⋯⋯$"

SootopolisCity_Gym_B1F_Text_AndreaPostBattle:
	.string "すべての　ゆかに　ヒビを　いれると\n"
	.string "なにかが　おこるわよ$"

SootopolisCity_Gym_B1F_Text_CrissyIntro:
	.string "せっかく　ここまで　これたのに\n"
	.string "あたしに　まけるから\l"
	.string "アダンさまに　あえないわね！$"

SootopolisCity_Gym_B1F_Text_CrissyDefeat:
	.string "つよい　じゃない！！\n"
	.string "かわいい　みために　だまされたわ$"

SootopolisCity_Gym_B1F_Text_CrissyPostBattle:
	.string "あなたなら　アダンさまと　たたかっても\n"
	.string "いちげきで　やられなくて　すむかもね$"

SootopolisCity_Gym_B1F_Text_DaphneIntro:
	.string "アダンさまの　たたかう　すがた⋯⋯\p"
	.string "その　うつくしさに　こころ　うばわれ\n"
	.string "わたくしも　ポケモンを　はじめましてよ$"

SootopolisCity_Gym_B1F_Text_DaphneDefeat:
	.string "たたかう　すがたの\n"
	.string "うつくしさで　まけましたわ⋯⋯$"

SootopolisCity_Gym_B1F_Text_DaphnePostBattle:
	.string "あなたさまの　たたかう　すがたも\n"
	.string "すばらしくってよ\p"
	.string "ああっ⋯⋯！\n"
	.string "ポケモンに　であえて　よかったですわ$"

SootopolisCity_Gym_B1F_Text_ConnieIntro:
	.string "おねえさんが　しょうぶの　きびしさ\n"
	.string "いろいろと　おしえて　あげちゃおっかな$"

SootopolisCity_Gym_B1F_Text_ConnieDefeat:
	.string "なんだ\n"
	.string "つよいんだ$"

SootopolisCity_Gym_B1F_Text_ConniePostBattle:
	.string "いいこと　おしえて　あげるね\p"
	.string "アダンさまに　あいたいのなら\n"
	.string "すべての　ゆかを　1かいずつ\l"
	.string "あるいて　いけば　いいの$"

SootopolisCity_Gym_B1F_Text_BridgetIntro:
	.string "ホウエンちほうで　いちばん\n"
	.string "レベルの　たかい　ポケモンジム⋯⋯\p"
	.string "それが　ここ　ルネジムよ！$"

SootopolisCity_Gym_B1F_Text_BridgetDefeat:
	.string "なんて　レベルの　たかい⋯⋯$"

SootopolisCity_Gym_B1F_Text_BridgetPostBattle:
	.string "レベルの　たかい　ジムに　いることに\n"
	.string "まんぞく　しないで\l"
	.string "ほかにも　しゅぎょうに　いくほうが\l"
	.string "つよくなれそうだし　なにより　たのしそうね$"

SootopolisCity_Gym_B1F_Text_OliviaIntro:
	.string "アダンさまと　いっしょに\n"
	.string "ポケモンを　きたえて　いるの\p"
	.string "かんたんに　たおせると　おもわないでね$"

SootopolisCity_Gym_B1F_Text_OliviaDefeat:
	.string "たおされちゃった⋯⋯$"

SootopolisCity_Gym_B1F_Text_OliviaPostBattle:
	.string "あなた　みどころ　あると　おもうの\n"
	.string "いっしょに　ここで　ポケモン　きたえない？$"

SootopolisCity_Gym_B1F_Text_TiffanyIntro:
	.string "こおりの　うえでの　ひとふでがき\p"
	.string "それが　できる　トレーナーは\n"
	.string "エレガントに　うつくしいのよ！$"

SootopolisCity_Gym_B1F_Text_TiffanyDefeat:
	.string "ちょっとー！？$"

SootopolisCity_Gym_B1F_Text_TiffanyPostBattle:
	.string "あたりまえ　だけど\n"
	.string "ポケモンの　つよさに\l"
	.string "おとなも　こどもも　かんけい　ないよ$"

SootopolisCity_Gym_B1F_Text_BethanyIntro:
	.string "ポケモンと　いっしょに　いると\n"
	.string "じかんが　あっ　というまに　すぎるのよ！$"

SootopolisCity_Gym_B1F_Text_BethanyDefeat:
	.string "あっ！$"

SootopolisCity_Gym_B1F_Text_BethanyPostBattle:
	.string "まけた　しょうぶも\n"
	.string "あっ　というまに　わすれたい⋯⋯$"

SootopolisCity_Gym_B1F_Text_AnnikaIntro:
	.string "すっごく　めずらしい　ポケモンちゃんで\n"
	.string "たたかって　あげても　いいわよー！$"

SootopolisCity_Gym_B1F_Text_AnnikaDefeat:
	.string "ちょっと！\n"
	.string "ポケモンちゃんも　ちゃんと　みてくれた？$"

SootopolisCity_Gym_B1F_Text_AnnikaPostBattle:
	.string "わたしが　このジムに　いるのは\n"
	.string "アダンさんが　わたしの　ポケモンちゃんを\l"
	.string "ほめて　くれたから　なのよぉ\p"
	.string "あーあ　ダンナに　であうまえに\n"
	.string "アダンさんに　であっていれば　いまごろは⋯$"

SootopolisCity_Gym_B1F_Text_BriannaIntro:
	.string "うふふ⋯⋯\n"
	.string "その　ひっしな　おかおが　ステキよ$"

SootopolisCity_Gym_B1F_Text_BriannaDefeat:
	.string "あら\n"
	.string "てかげん　しすぎて　しまいましたわ⋯⋯$"

SootopolisCity_Gym_B1F_Text_BriannaPostBattle:
	.string "あなたでは　アダンさまには\n"
	.string "きっと　はが　たちませんわよ　うふふ⋯⋯$"
