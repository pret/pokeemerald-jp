SeafloorCavern_Room1_MapScripts::
	.byte 0

SeafloorCavern_Room1_EventScript_Grunt1::
	trainerbattle_single TRAINER_GRUNT_SEAFLOOR_CAVERN_1, SeafloorCavern_Room1_Text_Grunt1Intro, SeafloorCavern_Room1_Text_Grunt1Defeat
	msgbox SeafloorCavern_Room1_Text_Grunt1PostBattle, MSGBOX_AUTOCLOSE
	end

SeafloorCavern_Room1_EventScript_Grunt2::
	trainerbattle_single TRAINER_GRUNT_SEAFLOOR_CAVERN_2, SeafloorCavern_Room1_Text_Grunt2Intro, SeafloorCavern_Room1_Text_Grunt2Defeat
	msgbox SeafloorCavern_Room1_Text_Grunt2PostBattle, MSGBOX_AUTOCLOSE
	end

SeafloorCavern_Room1_Text_Grunt1Intro:
	.string "こどもに　ようは　ねーんだ\n"
	.string "ほら　さっさと　かえれよ！$"

SeafloorCavern_Room1_Text_Grunt1Defeat:
	.string "おれが　かえりたいよー！$"

SeafloorCavern_Room1_Text_Grunt1PostBattle:
	.string "はやく　かんぶに　なって\n"
	.string "したっぱを　しごいて　やりたい⋯⋯$"

SeafloorCavern_Room1_Text_Grunt2Intro:
	.string "せんすいてい　ちっちゃいからよー\n"
	.string "からだの　あちこちが　いたい　じゃねーか！$"

SeafloorCavern_Room1_Text_Grunt2Defeat:
	.string "まけたら\n"
	.string "いたい　じゃねーか！$"

SeafloorCavern_Room1_Text_Grunt2PostBattle:
	.string "うばった　せんすいていの　のりごこち\n"
	.string "ありゃ　さいあく　だな！\l"
	.string "とにかく　せますぎ　じゃねーか！$"
