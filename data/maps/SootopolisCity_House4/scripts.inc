SootopolisCity_House4_MapScripts::
	.byte 0

SootopolisCity_House4_EventScript_Man::
	msgbox SootopolisCity_House4_Text_AncientTreasuresWaitingInSea, MSGBOX_NPC
	end

SootopolisCity_House4_EventScript_Woman::
	msgbox SootopolisCity_House4_Text_StrollUnderwaterWithPokemon, MSGBOX_NPC
	end

SootopolisCity_House4_EventScript_Azumarill::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_AZUMARILL, CRY_MODE_NORMAL
	msgbox SootopolisCity_House4_Text_Azumarill, MSGBOX_DEFAULT
	waitmoncry
	release
	end

SootopolisCity_House4_Text_AncientTreasuresWaitingInSea:
	.string "いいことを　おしえてやろう\p"
	.string "この　あたりの　うみの　そこには\n"
	.string "こだいの　いせきが　あるそうだ！\p"
	.string "ひょっとしたら　むかしの　おたからが\n"
	.string "ざくざく　みつかるかも　しれないぜ！$"

SootopolisCity_House4_Text_StrollUnderwaterWithPokemon:
	.string "たからもの　かぁ⋯⋯\p"
	.string "あると　いいけど\n"
	.string "そうでなくても　ポケモンと　いっしょに\l"
	.string "かいていを　おさんぽ　なんて　す·て·き！$"

SootopolisCity_House4_Text_Azumarill:
	.string "マリルリ“まるりー$"
