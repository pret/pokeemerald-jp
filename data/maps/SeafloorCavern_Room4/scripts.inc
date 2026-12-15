SeafloorCavern_Room4_MapScripts::
	.byte 0

SeafloorCavern_Room4_EventScript_Grunt3::
	trainerbattle_single TRAINER_GRUNT_SEAFLOOR_CAVERN_3, SeafloorCavern_Room4_Text_Grunt3Intro, SeafloorCavern_Room4_Text_Grunt3Defeat
	msgbox SeafloorCavern_Room4_Text_Grunt3PostBattle, MSGBOX_AUTOCLOSE
	end

SeafloorCavern_Room4_EventScript_Grunt4::
	trainerbattle_single TRAINER_GRUNT_SEAFLOOR_CAVERN_4, SeafloorCavern_Room4_Text_Grunt4Intro, SeafloorCavern_Room4_Text_Grunt4Defeat
	msgbox SeafloorCavern_Room4_Text_Grunt4PostBattle, MSGBOX_AUTOCLOSE
	end

SeafloorCavern_Room4_Text_Grunt3Intro:
	.string "だれだ　おまえ？\n"
	.string "どこから　はいってきた？$"

SeafloorCavern_Room4_Text_Grunt3Defeat:
	.string "まけた⋯⋯！$"

SeafloorCavern_Room4_Text_Grunt3PostBattle:
	.string "でぐちが　わかんねーんだよ\p"
	.string "こわがってる　わけじゃ　ねーぞ\n"
	.string "かんちがい　すんなよ！$"

SeafloorCavern_Room4_Text_Grunt4Intro:
	.string "あなた　だれ？\n"
	.string "どこへ　いこうってのよ！？$"

SeafloorCavern_Room4_Text_Grunt4Defeat:
	.string "かてなかった⋯⋯！$"

SeafloorCavern_Room4_Text_Grunt4PostBattle:
	.string "このひとったら　せんすいていに\n"
	.string "ちずを　わすれて　きちゃったの！\p"
	.string "まったく　たよりに　なんないんだから！$"
