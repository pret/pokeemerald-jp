MysteryGiftScript_BattleCard::
	setvaddress MysteryGiftScript_BattleCard
	vgoto_if_set FLAG_MYSTERY_GIFT_DONE, MysteryGiftScript_BattleCardInfo
	setorcopyvar VAR_RESULT, GET_CARD_BATTLES_WON
	specialvar VAR_0x8008, GetMysteryGiftCardStat
	vgoto_if_ne VAR_0x8008, REQUIRED_CARD_BATTLES, MysteryGiftScript_BattleCardInfo
	lock
	faceplayer
	vmessage sText_MysteryGiftBattleCountCard_WonPrize
	waitmessage
	waitbuttonpress
	giveitem ITEM_POTION
	release
	setflag FLAG_MYSTERY_GIFT_DONE
	end

MysteryGiftScript_BattleCardInfo:
	lock
	faceplayer
	vmessage sText_MysteryGiftBattleCountCard
	waitmessage
	waitbuttonpress
	release
	end

sText_MysteryGiftBattleCountCard:
	.string "ふしぎなおくりもの　を　ごりよう\n"
	.string "いただき　ありがとう　ございます\p"
	.string "あなたの　もっている\n"
	.string "たいせん　カウント　カード　は\p"
	.string "おなじ　カードを　もっている\n"
	.string "トレーナーと　たいせん　することで\l"
	.string "せいせきが　きろくされて　いきます\p"
	.string "ぜひ　おなじ　カードをもつ\n"
	.string "トレーナーと　たいせん　してください\p"
	.string "また　ニュースを　よみこむことで\n"
	.string "ランキングを　みれますので\l"
	.string "ぜひ　ごりよう　ください！$"

sText_MysteryGiftBattleCountCard_WonPrize:
	.string "ふしぎなおくりもの　を　ごりよう\n"
	.string "いただき　ありがとう　ございます\p"
	.string "おめでとう　ございます！\p"
	.string "ただいま　たいせんで　3しょうした\n"
	.string "トレーナーには　プレゼントを\l"
	.string "さしあげて　います！\p"
	.string "これからも　どんどん\n"
	.string "たいせんを　たのしんで　ください！$"

