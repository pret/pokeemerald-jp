MossdeepCity_House3_MapScripts::
	.byte 0

MossdeepCity_House3_EventScript_SuperRodFisherman::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_SUPER_ROD, MossdeepCity_House3_EventScript_ReceivedSuperRod
	msgbox MossdeepCity_House3_Text_YouWantSuperRod, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, MossdeepCity_House3_EventScript_DeclineSuperRod
	msgbox MossdeepCity_House3_Text_SuperRodIsSuper, MSGBOX_DEFAULT
	giveitem ITEM_SUPER_ROD
	setflag FLAG_RECEIVED_SUPER_ROD
	msgbox MossdeepCity_House3_Text_TryDroppingRodInWater, MSGBOX_DEFAULT
	release
	end

MossdeepCity_House3_EventScript_ReceivedSuperRod::
	msgbox MossdeepCity_House3_Text_GoAfterSeafloorPokemon, MSGBOX_DEFAULT
	release
	end

MossdeepCity_House3_EventScript_DeclineSuperRod::
	msgbox MossdeepCity_House3_Text_DontYouLikeToFish, MSGBOX_DEFAULT
	release
	end

MossdeepCity_House3_Text_YouWantSuperRod:
	.string "おーい！　トレーナーよお！\n"
	.string "すごいつりざおは　ほんとうに　すごいぞお\p"
	.string "なんたって　かいていに　いる\n"
	.string "ポケモンも　つりあげられる　からのお！\p"
	.string "どお？　ほしく　なった？$"

MossdeepCity_House3_Text_SuperRodIsSuper:
	.string "そうだろ　そうだろ！　すごいつりざおは\n"
	.string "ほんとうに　すごい　からのお！$"

MossdeepCity_House3_Text_TryDroppingRodInWater:
	.string "みずの　ある　ところなら\n"
	.string "どこでも　つりざお　つかうと　いいぞお！$"

MossdeepCity_House3_Text_DontYouLikeToFish:
	.string "あら？\n"
	.string "つりは　きらい　なのかね？$"

MossdeepCity_House3_Text_GoAfterSeafloorPokemon:
	.string "すごいつりざおで\n"
	.string "かいていの　ポケモンも　つりあげろお！$"
