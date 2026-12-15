MeteorFalls_1F_2R_MapScripts::
	.byte 0

MeteorFalls_1F_2R_EventScript_Nicolas::
	trainerbattle_single TRAINER_NICOLAS_1, MeteorFalls_1F_2R_Text_NicolasIntro, MeteorFalls_1F_2R_Text_NicolasDefeat, MeteorFalls_1F_2R_EventScript_RegisterNicolas
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, MeteorFalls_1F_2R_EventScript_RematchNicolas
	msgbox MeteorFalls_1F_2R_Text_NicolasPostBattle, MSGBOX_DEFAULT
	release
	end

MeteorFalls_1F_2R_EventScript_RegisterNicolas::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox MeteorFalls_1F_2R_Text_NicolasRegister, MSGBOX_DEFAULT
	register_matchcall TRAINER_NICOLAS_1
	release
	end

MeteorFalls_1F_2R_EventScript_RematchNicolas::
	trainerbattle_rematch TRAINER_NICOLAS_1, MeteorFalls_1F_2R_Text_NicolasRematchIntro, MeteorFalls_1F_2R_Text_NicolasRematchDefeat
	msgbox MeteorFalls_1F_2R_Text_NicolasPostRematch, MSGBOX_AUTOCLOSE
	end

MeteorFalls_1F_2R_EventScript_John::
	trainerbattle_double TRAINER_JOHN_AND_JAY_1, MeteorFalls_1F_2R_Text_JohnIntro, MeteorFalls_1F_2R_Text_JohnDefeat, MeteorFalls_1F_2R_Text_JohnNotEnoughMons, MeteorFalls_1F_2R_EventScript_RegisterJohn
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, MeteorFalls_1F_2R_EventScript_RematchJohn
	msgbox MeteorFalls_1F_2R_Text_JohnPostBattle, MSGBOX_DEFAULT
	release
	end

MeteorFalls_1F_2R_EventScript_RegisterJohn::
	msgbox MeteorFalls_1F_2R_Text_JohnRegister, MSGBOX_DEFAULT
	register_matchcall TRAINER_JOHN_AND_JAY_1
	release
	end

MeteorFalls_1F_2R_EventScript_RematchJohn::
	trainerbattle_rematch_double TRAINER_JOHN_AND_JAY_1, MeteorFalls_1F_2R_Text_JohnRematchIntro, MeteorFalls_1F_2R_Text_JohnRematchDefeat, MeteorFalls_1F_2R_Text_JohnRematchNotEnoughMons
	msgbox MeteorFalls_1F_2R_Text_JohnPostRematch, MSGBOX_AUTOCLOSE
	end

MeteorFalls_1F_2R_EventScript_Jay::
	trainerbattle_double TRAINER_JOHN_AND_JAY_1, MeteorFalls_1F_2R_Text_JayIntro, MeteorFalls_1F_2R_Text_JayDefeat, MeteorFalls_1F_2R_Text_JayNotEnoughMons, MeteorFalls_1F_2R_EventScript_RegisterJay
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, MeteorFalls_1F_2R_EventScript_RematchJay
	msgbox MeteorFalls_1F_2R_Text_JayPostBattle, MSGBOX_DEFAULT
	release
	end

MeteorFalls_1F_2R_EventScript_RegisterJay::
	msgbox MeteorFalls_1F_2R_Text_JohnRegister, MSGBOX_DEFAULT  @ John speaks for both during register
	register_matchcall TRAINER_JOHN_AND_JAY_1
	release
	end

MeteorFalls_1F_2R_EventScript_RematchJay::
	trainerbattle_rematch_double TRAINER_JOHN_AND_JAY_1, MeteorFalls_1F_2R_Text_JayRematchIntro, MeteorFalls_1F_2R_Text_JayRematchDefeat, MeteorFalls_1F_2R_Text_JayRematchNotEnoughMons
	msgbox MeteorFalls_1F_2R_Text_JayPostRematch, MSGBOX_AUTOCLOSE
	end

MeteorFalls_1F_2R_Text_NicolasIntro:
	.string "ここは　オレたち\n"
	.string "ドラゴンつかいの　しゅぎょうの　ばしょ！\p"
	.string "チャンピオンも　くる　ばしょ　といったら\n"
	.string "その　すごさ　わかるだろうか！？$"

MeteorFalls_1F_2R_Text_NicolasDefeat:
	.string "くっ！\n"
	.string "これほど　つよいとは⋯⋯！$"

MeteorFalls_1F_2R_Text_NicolasPostBattle:
	.string "まだまだ　みちは　ながく　けわしい\p"
	.string "オレと　オレの　ポケモンが\n"
	.string "いちばんに　なれるのは　いつだろう⋯⋯$"

MeteorFalls_1F_2R_Text_NicolasRegister:
	.string "きみの　つよさを　もっと　しりたい\n"
	.string "ポケナビに　とうろく　させてくれ！$"

MeteorFalls_1F_2R_Text_NicolasRematchIntro:
	.string "あれから　いちばん　めざして\n"
	.string "かなり　じぶんたちを　きたえた⋯⋯\p"
	.string "どれほど　つよくなったか\n"
	.string "きみで　たしかめさせて　もらおうッ！$"

MeteorFalls_1F_2R_Text_NicolasRematchDefeat:
	.string "くっ！\n"
	.string "これほど　つよいとは⋯⋯！$"

MeteorFalls_1F_2R_Text_NicolasPostRematch:
	.string "あいかわらず　ポケモンを　きたえてるな\p"
	.string "きみが　その　つよさで　あるかぎり\n"
	.string "オレも　つよくなれるよ！$"

MeteorFalls_1F_2R_Text_JohnIntro:
	.string "ゲン“わしらは　いつも　ふうふで\n"
	.string "ポケモンを　しておるからのう\l"
	.string "しょうぶにも　じしんが　あるんじゃよ$"

MeteorFalls_1F_2R_Text_JohnDefeat:
	.string "ゲン“おやおや\n"
	.string "まけたよ　ばあさん$"

MeteorFalls_1F_2R_Text_JohnPostBattle:
	.string "ゲン“けっこんして　50ねん⋯⋯\n"
	.string "そういや　いちども　ばあさんに\l"
	.string "ポケモンしょうぶで　かってないのう$"

MeteorFalls_1F_2R_Text_JohnNotEnoughMons:
	.string "ゲン“おやおや\n"
	.string "わかい　トレーナー　じゃな！\p"
	.string "わしらと　しょうぶ　してくれるのなら\n"
	.string "ポケモンを　もっと　つれてきなされ$"

MeteorFalls_1F_2R_Text_JohnRegister:
	.string "ゲン“わかい　トレーナーさん⋯⋯\n"
	.string "また　きかいが　あれば\l"
	.string "わしらと　たたかって　くれんかのう$"

MeteorFalls_1F_2R_Text_JayIntro:
	.string "ハツ“けっこんして　50ねん⋯⋯\n"
	.string "わたしら　ふうふの　きずなは\l"
	.string "どんな　ものでも　きれませんよ$"

MeteorFalls_1F_2R_Text_JayDefeat:
	.string "ハツ“おやおや\n"
	.string "まけましたよ　じいさん$"

MeteorFalls_1F_2R_Text_JayPostBattle:
	.string "ハツ“けっこんして　50ねん⋯⋯\n"
	.string "ふうふげんかに　なるたび\l"
	.string "ポケモンしょうぶを　していましたねえ$"

MeteorFalls_1F_2R_Text_JayNotEnoughMons:
	.string "ハツ“おやおや\n"
	.string "わかい　トレーナーさん　ですねえ\p"
	.string "わしらと　しょうぶ　してくれるのなら\n"
	.string "ポケモンを　もっと　つれておいで$"

MeteorFalls_1F_2R_Text_JohnRematchIntro:
	.string "ゲン“わしらは　いつも　ふうふで\n"
	.string "ポケモンを　たのしんでおる　からのう\l"
	.string "しょうぶにも　じしんが　あるんじゃよ$"

MeteorFalls_1F_2R_Text_JohnRematchDefeat:
	.string "ゲン“おやおや\n"
	.string "まけたよ　ばあさん$"

MeteorFalls_1F_2R_Text_JohnPostRematch:
	.string "ゲン“けっこんして　50ねん⋯⋯\n"
	.string "そういや　まいにち　まいにち\l"
	.string "ばあさんと　しょうぶ　していたのう$"

MeteorFalls_1F_2R_Text_JohnRematchNotEnoughMons:
	.string "ゲン“おやおや\n"
	.string "わかい　トレーナー　じゃな！\p"
	.string "わしらと　しょうぶ　してくれるのなら\n"
	.string "ポケモンを　もっと　つれてきなされ$"

MeteorFalls_1F_2R_Text_JayRematchIntro:
	.string "ハツ“けっこんして　50ねん⋯⋯\n"
	.string "おたがいを　ささえあってきた\l"
	.string "わたしら　ふうふは　つよいですよ$"

MeteorFalls_1F_2R_Text_JayRematchDefeat:
	.string "ハツ“おやおや\n"
	.string "まけましたよ　じいさん$"

MeteorFalls_1F_2R_Text_JayPostRematch:
	.string "ハツ“けっこんして　50ねん⋯⋯\n"
	.string "いろんなことが　ありましたねえ\p"
	.string "これからも　じいさんと　いっしょに\n"
	.string "たのしいことが　つづくと　いいですわねえ$"

MeteorFalls_1F_2R_Text_JayRematchNotEnoughMons:
	.string "ハツ“おやおや\n"
	.string "わかい　トレーナーさん　ですねえ\p"
	.string "わしらと　しょうぶ　してくれるのなら\n"
	.string "ポケモンを　もっと　つれておいで$"
