RustboroCity_Flat1_1F_MapScripts::
	.byte 0

RustboroCity_Flat1_1F_EventScript_Man::
	msgbox RustboroCity_Flat1_1F_Text_EveryPokemonHasAbility, MSGBOX_NPC
	end

RustboroCity_Flat1_1F_EventScript_Woman::
	msgbox RustboroCity_Flat1_1F_Text_PokemonStrange, MSGBOX_NPC
	end

RustboroCity_Flat1_1F_Text_EveryPokemonHasAbility:
	.string "ポケモンには　それぞれ\n"
	.string "とくせい　とよばれる　ふしぎな　ちからが\l"
	.string "そなわって　いるんだよな$"

RustboroCity_Flat1_1F_Text_PokemonStrange:
	.string "ほんとうに　ポケモンって\n"
	.string "ふしぎな　いきもの　なのね$"
