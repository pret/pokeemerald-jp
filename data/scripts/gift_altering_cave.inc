MysteryGiftScript_AlteringCave::
	setvaddress MysteryGiftScript_AlteringCave
	addvar VAR_ALTERING_CAVE_WILD_SET, 1
	vgoto_if_ne VAR_ALTERING_CAVE_WILD_SET, (NUM_ALTERING_CAVE_TABLES + 1), MysteryGiftScript_AlteringCave_
	setvar VAR_ALTERING_CAVE_WILD_SET, 0
MysteryGiftScript_AlteringCave_:
	lock
	faceplayer
	vmessage sText_MysteryGiftAlteringCave
	waitmessage
	waitbuttonpress
	release
	end

sText_MysteryGiftAlteringCave:
	.string "ふしぎなおくりもの　を　ごりよう\n"
	.string "いただき　ありがとう　ございます！\p"
	.string "さいきん　103ばんどうろ　にある\n"
	.string "へんげのどうくつ　で\p"
	.string "めずらしい　ポケモンが　でる　という\n"
	.string "うわさが　ながれてる　ようです\p"
	.string "ぜひ　いって　たしかめて　みては\n"
	.string "いかがで　しょうか？$"

