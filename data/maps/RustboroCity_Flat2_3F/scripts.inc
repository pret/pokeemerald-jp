RustboroCity_Flat2_3F_MapScripts::
	.byte 0

RustboroCity_Flat2_3F_EventScript_DevonEmployee::
	msgbox RustboroCity_Flat2_3F_Text_PresidentCollectsRareStones, MSGBOX_NPC
	end

RustboroCity_Flat2_3F_EventScript_Woman::
	msgbox RustboroCity_Flat2_3F_Text_PresidentsSonAlsoCollectsRareStones, MSGBOX_NPC
	end

RustboroCity_Flat2_3F_Text_PresidentCollectsRareStones:
	.string "デボンの　しゃちょうは\n"
	.string "めずらしい　いしを　あつめるのが\l"
	.string "しゅみ　なんだよ$"

RustboroCity_Flat2_3F_Text_PresidentsSonAlsoCollectsRareStones:
	.string "たしか　むすこさんも\n"
	.string "めずらしい　いしを　あつめるのが\l"
	.string "しゅみ　だったっけ⋯⋯？$"
