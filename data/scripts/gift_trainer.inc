MysteryGiftScript_VisitingTrainer::
	setvaddress MysteryGiftScript_VisitingTrainer
	special ValidateEReaderTrainer
	vgoto_if_eq VAR_RESULT, 0, MysteryGiftScript_VisitingTrainerArrived
	lock
	faceplayer
	vmessage sText_MysteryGiftVisitingTrainerInstructions
	waitmessage
	waitbuttonpress
	release
	end

MysteryGiftScript_VisitingTrainerArrived:
	lock
	faceplayer
	vmessage sText_MysteryGiftVisitingTrainerArrived
	waitmessage
	waitbuttonpress
	release
	end

sText_MysteryGiftVisitingTrainerInstructions:
	.string "ふしぎなおくりもの　を　ごりよう\n"
	.string "いただき　ありがとう　ございます\p"
	.string "この　ふしぎなカードを　もっていると\n"
	.string "フレンドリーショップの　アンケートで\p"
	.string "いろいろな　トレーナーを　ルネシティに\n"
	.string "よぶことが　できますよ！\p"
	.string "⋯⋯ないしょで　ひとつ　アンケートの\n"
	.string "あいことばを　おしえて　あげましょう\p"
	.string "‘すごい　トレーナー\n"
	.string "　くれ　くれ’\p"
	.string "このことばを　アンケートに　かいて\n"
	.string "ぜひ　ジョイスポットと\l"
	.string "つうしんして　みてください！$"

sText_MysteryGiftVisitingTrainerArrived:
	.string "ふしぎなおくりもの　を　ごりよう\n"
	.string "いただき　ありがとう　ございます\p"
	.string "ルネシティに　トレーナーが\n"
	.string "きている　ようですよ\p"
	.string "ぜひ　たいせんを\n"
	.string "たのしんで　くださいませ！\p"
	.string "ほかの　あいことば　でも\n"
	.string "べつの　トレーナーが　よべますので\p"
	.string "あいことばを　いろいろと\n"
	.string "さがして　みて　ください$"

