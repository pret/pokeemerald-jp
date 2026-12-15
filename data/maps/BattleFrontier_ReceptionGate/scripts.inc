BattleFrontier_ReceptionGate_MapScripts::
	map_script MAP_SCRIPT_ON_FRAME_TABLE, BattleFrontier_ReceptionGate_OnFrame
	map_script MAP_SCRIPT_ON_TRANSITION, BattleFrontier_ReceptionGate_OnTransition
	.byte 0

BattleFrontier_ReceptionGate_OnTransition:
	setflag FLAG_LANDMARK_BATTLE_FRONTIER
	end

BattleFrontier_ReceptionGate_OnFrame:
	map_script_2 VAR_HAS_ENTERED_BATTLE_FRONTIER, 0, BattleFrontier_ReceptionGate_EventScript_FirstTimeEntering
	.2byte 0

BattleFrontier_ReceptionGate_EventScript_FirstTimeEntering::
	lockall
	setvar VAR_HAS_ENTERED_BATTLE_FRONTIER, 1
	playse SE_PIN
	applywaitmovement LOCALID_FRONTIER_RECEPTION_GREETER, Common_Movement_ExclamationMark
	applywaitmovement LOCALID_FRONTIER_RECEPTION_GREETER, Common_Movement_Delay48
	msgbox BattleFrontier_ReceptionGate_Text_FirstTimeHereThisWay, MSGBOX_DEFAULT
	closemessage
	applywaitmovement LOCALID_PLAYER, BattleFrontier_ReceptionGate_Movement_PlayerApproachCounter
	goto BattleFrontier_ReceptionGate_EventScript_ScottScene
	end

BattleFrontier_ReceptionGate_EventScript_ScottScene::
	msgbox BattleFrontier_ReceptionGate_Text_WelcomeToBattleFrontier, MSGBOX_DEFAULT
	msgbox BattleFrontier_ReceptionGate_Text_IssueFrontierPass, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message BattleFrontier_ReceptionGate_Text_ObtainedFrontierPass
	waitfanfare
	waitmessage
	msgbox BattleFrontier_ReceptionGate_Text_PlacedTrainerCardInFrontierPass, MSGBOX_DEFAULT
	setflag FLAG_SYS_FRONTIER_PASS
	msgbox BattleFrontier_ReceptionGate_Text_EnjoyBattleFrontier, MSGBOX_DEFAULT
	msgbox BattleFrontier_ReceptionGate_Text_IfItIsntPlayerYouCame, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_FRONTIER_RECEPTION_GREETER, Common_Movement_WalkInPlaceFasterUp
	applymovement LOCALID_FRONTIER_RECEPTION_GUIDE, Common_Movement_WalkInPlaceFasterUp
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_FRONTIER_RECEPTION_GREETER, Common_Movement_ExclamationMark
	applymovement LOCALID_FRONTIER_RECEPTION_GUIDE, Common_Movement_ExclamationMark
	applymovement LOCALID_PLAYER, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox BattleFrontier_ReceptionGate_Text_OhMrScottGoodDay, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_FRONTIER_RECEPTION_GREETER, BattleFrontier_ReceptionGate_Movement_GreeterFaceScott
	applymovement LOCALID_FRONTIER_RECEPTION_GUIDE, BattleFrontier_ReceptionGate_Movement_FacilityGuideFaceScott
	applymovement LOCALID_PLAYER, BattleFrontier_ReceptionGate_Movement_PlayerFaceScott
	applymovement LOCALID_FRONTIER_RECEPTION_SCOTT, BattleFrontier_ReceptionGate_Movement_ScottEnter
	waitmovement 0
	msgbox BattleFrontier_ReceptionGate_Text_ScottGreatToSeeYouHere, MSGBOX_DEFAULT
	closemessage
	applywaitmovement LOCALID_FRONTIER_RECEPTION_SCOTT, BattleFrontier_ReceptionGate_Movement_ScottExit
	removeobject LOCALID_FRONTIER_RECEPTION_SCOTT
	releaseall
	end

BattleFrontier_ReceptionGate_Movement_PlayerApproachCounter:
	walk_up
	walk_up
	walk_left
	walk_left
	step_end

BattleFrontier_ReceptionGate_Movement_PlayerFaceScott:
	delay_16
	delay_16
	delay_16
	delay_8
	walk_in_place_faster_right
	step_end

@ Unused
BattleFrontier_ReceptionGate_Movement_WalkDown:
	walk_down
	walk_down
	step_end

BattleFrontier_ReceptionGate_Movement_ScottEnter:
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_left
	step_end

BattleFrontier_ReceptionGate_Movement_ScottExit:
	walk_right
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

BattleFrontier_ReceptionGate_Movement_GreeterFaceScott:
	delay_16
	delay_16
	delay_16
	delay_8
	walk_in_place_faster_right
	step_end

BattleFrontier_ReceptionGate_Movement_FacilityGuideFaceScott:
	delay_16
	delay_16
	delay_16
	delay_8
	walk_in_place_faster_left
	step_end

BattleFrontier_ReceptionGate_EventScript_Greeter::
	lock
	faceplayer
	msgbox BattleFrontier_ReceptionGate_Text_WelcomeToBattleFrontier, MSGBOX_DEFAULT
	msgbox BattleFrontier_ReceptionGate_Text_EnjoyBattleFrontier, MSGBOX_DEFAULT
	release
	end

BattleFrontier_ReceptionGate_EventScript_FacilityGuide::
	lock
	faceplayer
	msgbox BattleFrontier_ReceptionGate_Text_YourGuideToFacilities, MSGBOX_DEFAULT
	goto BattleFrontier_ReceptionGate_EventScript_ChooseFacilityToLearnAbout
	end

BattleFrontier_ReceptionGate_EventScript_ChooseFacilityToLearnAbout::
	message BattleFrontier_ReceptionGate_Text_LearnAboutWhich2
	waitmessage
	setvar VAR_0x8004, SCROLL_MULTI_BF_RECEPTIONIST
	special ShowScrollableMultichoice
	switch VAR_RESULT
	case 0, BattleFrontier_ReceptionGate_EventScript_BattleTower
	case 1, BattleFrontier_ReceptionGate_EventScript_BattleDome
	case 2, BattleFrontier_ReceptionGate_EventScript_BattlePalace
	case 3, BattleFrontier_ReceptionGate_EventScript_BattleArena
	case 4, BattleFrontier_ReceptionGate_EventScript_BattleFactory
	case 5, BattleFrontier_ReceptionGate_EventScript_BattlePike
	case 6, BattleFrontier_ReceptionGate_EventScript_BattlePyramid
	case 7, BattleFrontier_ReceptionGate_EventScript_RankingHall
	case 8, BattleFrontier_ReceptionGate_EventScript_ExchangeCorner
	case 9, BattleFrontier_ReceptionGate_EventScript_ExitFacilityGuide
	case MULTI_B_PRESSED, BattleFrontier_ReceptionGate_EventScript_ExitFacilityGuide
	end

BattleFrontier_ReceptionGate_EventScript_BattleTower::
	msgbox BattleFrontier_ReceptionGate_Text_BattleTowerInfo, MSGBOX_DEFAULT
	goto BattleFrontier_ReceptionGate_EventScript_ChooseFacilityToLearnAbout
	end

BattleFrontier_ReceptionGate_EventScript_BattleDome::
	msgbox BattleFrontier_ReceptionGate_Text_BattleDomeInfo, MSGBOX_DEFAULT
	goto BattleFrontier_ReceptionGate_EventScript_ChooseFacilityToLearnAbout
	end

BattleFrontier_ReceptionGate_EventScript_BattlePalace::
	msgbox BattleFrontier_ReceptionGate_Text_BattlePalaceInfo, MSGBOX_DEFAULT
	goto BattleFrontier_ReceptionGate_EventScript_ChooseFacilityToLearnAbout
	end

BattleFrontier_ReceptionGate_EventScript_BattleArena::
	msgbox BattleFrontier_ReceptionGate_Text_BattleArenaInfo, MSGBOX_DEFAULT
	goto BattleFrontier_ReceptionGate_EventScript_ChooseFacilityToLearnAbout
	end

BattleFrontier_ReceptionGate_EventScript_BattleFactory::
	msgbox BattleFrontier_ReceptionGate_Text_BattleFactoryInfo, MSGBOX_DEFAULT
	goto BattleFrontier_ReceptionGate_EventScript_ChooseFacilityToLearnAbout
	end

BattleFrontier_ReceptionGate_EventScript_BattlePike::
	msgbox BattleFrontier_ReceptionGate_Text_BattlePikeInfo, MSGBOX_DEFAULT
	goto BattleFrontier_ReceptionGate_EventScript_ChooseFacilityToLearnAbout
	end

BattleFrontier_ReceptionGate_EventScript_BattlePyramid::
	msgbox BattleFrontier_ReceptionGate_Text_BattlePyramidInfo, MSGBOX_DEFAULT
	goto BattleFrontier_ReceptionGate_EventScript_ChooseFacilityToLearnAbout
	end

BattleFrontier_ReceptionGate_EventScript_RankingHall::
	msgbox BattleFrontier_ReceptionGate_Text_RankingHallInfo, MSGBOX_DEFAULT
	goto BattleFrontier_ReceptionGate_EventScript_ChooseFacilityToLearnAbout
	end

BattleFrontier_ReceptionGate_EventScript_ExchangeCorner::
	msgbox BattleFrontier_ReceptionGate_Text_ExchangeCornerInfo, MSGBOX_DEFAULT
	goto BattleFrontier_ReceptionGate_EventScript_ChooseFacilityToLearnAbout
	end

BattleFrontier_ReceptionGate_EventScript_ExitFacilityGuide::
	msgbox BattleFrontier_ReceptionGate_Text_EnjoyBattleFrontier, MSGBOX_DEFAULT
	release
	end

BattleFrontier_ReceptionGate_EventScript_RulesGuide::
	lock
	faceplayer
	msgbox BattleFrontier_ReceptionGate_Text_YourGuideToRules, MSGBOX_DEFAULT
	goto BattleFrontier_ReceptionGate_EventScript_ChooseRuleToLearnAbout
	end

BattleFrontier_ReceptionGate_EventScript_ChooseRuleToLearnAbout::
	message BattleFrontier_ReceptionGate_Text_LearnAboutWhat
	waitmessage
	multichoice 15, 0, MULTI_FRONTIER_RULES, FALSE
	switch VAR_RESULT
	case 0, BattleFrontier_ReceptionGate_EventScript_LevelMode
	case 1, BattleFrontier_ReceptionGate_EventScript_Level50
	case 2, BattleFrontier_ReceptionGate_EventScript_OpenLevel
	case 3, BattleFrontier_ReceptionGate_EventScript_MonEntry
	case 4, BattleFrontier_ReceptionGate_EventScript_HoldItems
	case 5, BattleFrontier_ReceptionGate_EventScript_ExitRulesGuide
	case MULTI_B_PRESSED, BattleFrontier_ReceptionGate_EventScript_ExitRulesGuide
	end

BattleFrontier_ReceptionGate_EventScript_LevelMode::
	msgbox BattleFrontier_ReceptionGate_Text_LevelModeInfo, MSGBOX_DEFAULT
	goto BattleFrontier_ReceptionGate_EventScript_ChooseRuleToLearnAbout
	end

BattleFrontier_ReceptionGate_EventScript_Level50::
	msgbox BattleFrontier_ReceptionGate_Text_Level50Info, MSGBOX_DEFAULT
	goto BattleFrontier_ReceptionGate_EventScript_ChooseRuleToLearnAbout
	end

BattleFrontier_ReceptionGate_EventScript_OpenLevel::
	msgbox BattleFrontier_ReceptionGate_Text_OpenLevelInfo, MSGBOX_DEFAULT
	goto BattleFrontier_ReceptionGate_EventScript_ChooseRuleToLearnAbout
	end

BattleFrontier_ReceptionGate_EventScript_MonEntry::
	msgbox BattleFrontier_ReceptionGate_Text_MonEntryInfo, MSGBOX_DEFAULT
	goto BattleFrontier_ReceptionGate_EventScript_ChooseRuleToLearnAbout
	end

BattleFrontier_ReceptionGate_EventScript_HoldItems::
	msgbox BattleFrontier_ReceptionGate_Text_HoldItemsInfo, MSGBOX_DEFAULT
	goto BattleFrontier_ReceptionGate_EventScript_ChooseRuleToLearnAbout
	end

BattleFrontier_ReceptionGate_EventScript_ExitRulesGuide::
	msgbox BattleFrontier_ReceptionGate_Text_EnjoyBattleFrontier, MSGBOX_DEFAULT
	release
	end

BattleFrontier_ReceptionGate_EventScript_FrontierPassGuide::
	lock
	faceplayer
	msgbox BattleFrontier_ReceptionGate_Text_YourGuideToFrontierPass, MSGBOX_DEFAULT
	goto BattleFrontier_ReceptionGate_EventScript_ChooseFrontierPassInfoToLearnAbout
	end

BattleFrontier_ReceptionGate_EventScript_ChooseFrontierPassInfoToLearnAbout::
	message BattleFrontier_ReceptionGate_Text_LearnAboutWhich1
	waitmessage
	multichoice 16, 4, MULTI_FRONTIER_PASS_INFO, FALSE
	switch VAR_RESULT
	case 0, BattleFrontier_ReceptionGate_EventScript_Symbols
	case 1, BattleFrontier_ReceptionGate_EventScript_RecordBattle
	case 2, BattleFrontier_ReceptionGate_EventScript_BattlePoints
	case 3, BattleFrontier_ReceptionGate_EventScript_ExitFrontierPassGuide
	case MULTI_B_PRESSED, BattleFrontier_ReceptionGate_EventScript_ExitFrontierPassGuide
	end

BattleFrontier_ReceptionGate_EventScript_Symbols::
	msgbox BattleFrontier_ReceptionGate_Text_SymbolsInfo, MSGBOX_DEFAULT
	goto BattleFrontier_ReceptionGate_EventScript_ChooseFrontierPassInfoToLearnAbout
	end

BattleFrontier_ReceptionGate_EventScript_RecordBattle::
	msgbox BattleFrontier_ReceptionGate_Text_RecordedBattleInfo, MSGBOX_DEFAULT
	goto BattleFrontier_ReceptionGate_EventScript_ChooseFrontierPassInfoToLearnAbout
	end

BattleFrontier_ReceptionGate_EventScript_BattlePoints::
	msgbox BattleFrontier_ReceptionGate_Text_BattlePointsInfo, MSGBOX_DEFAULT
	goto BattleFrontier_ReceptionGate_EventScript_ChooseFrontierPassInfoToLearnAbout
	end

BattleFrontier_ReceptionGate_EventScript_ExitFrontierPassGuide::
	msgbox BattleFrontier_ReceptionGate_Text_EnjoyBattleFrontier, MSGBOX_DEFAULT
	release
	end

BattleFrontier_ReceptionGate_Text_FirstTimeHereThisWay:
	.string "はじめての　おきゃくさまですね！\n"
	.string "こちらへ　どうぞ！$"

BattleFrontier_ReceptionGate_Text_WelcomeToBattleFrontier:
	.string "ポケモンバトルの　さいぜんせん！\n"
	.string "バトルフロンティアへ　ようこそ！$"

BattleFrontier_ReceptionGate_Text_IssueFrontierPass:
	.string "はじめての　おきゃくさまには\n"
	.string "バトルフロンティアの　なかで\l"
	.string "ごりよう　いただける　フロンティアパスを\l"
	.string "はっこうして　おります！\p"
	.string "どうぞ　おうけとり　ください！$"

BattleFrontier_ReceptionGate_Text_ObtainedFrontierPass:
	.string "{PLAYER}は\n"
	.string "フロンティアパスを　もらった！$"

BattleFrontier_ReceptionGate_Text_PlacedTrainerCardInFrontierPass:
	.string "{PLAYER}は　トレーナーカードを\n"
	.string "フロンティアパスに　いれかえた！$"

BattleFrontier_ReceptionGate_Text_EnjoyBattleFrontier:
	.string "それでは　バトルフロンティアを\n"
	.string "ぞんぶんに　おたのしみ　ください！$"

BattleFrontier_ReceptionGate_Text_IfItIsntPlayerYouCame:
	.string "？？？“やあ　きて　くれたんだね\n"
	.string "{PLAYER}{KUN}！$"

BattleFrontier_ReceptionGate_Text_OhMrScottGoodDay:
	.string "うけつけ“あっ　エニシダさま！\n"
	.string "おつかれさまです！$"

BattleFrontier_ReceptionGate_Text_ScottGreatToSeeYouHere:
	.string "エニシダ“きみが　きてくれて\n"
	.string "とっても　うれしいよ！\p"
	.string "ぜひ　ゆっくりと　そして　じっくりと\n"
	.string "ポケモンしょうぶの　しんずいを\l"
	.string "あじわって　いって　くれ！\p"
	.string "わたしの　へやも　あるから\n"
	.string "ひまが　あるときに　たずねて　きてくれよ！$"

BattleFrontier_ReceptionGate_Text_YourGuideToFacilities:
	.string "こちらでは　バトルフロンティアに　ある\n"
	.string "さまざまな　しせつの\l"
	.string "ごあんないを　いたします！$"

BattleFrontier_ReceptionGate_Text_LearnAboutWhich2:
	.string "どの　せつめいが　ききたいですか？$"

BattleFrontier_ReceptionGate_Text_BattleTowerInfo:
	.string "バトルフロンティアの　シンボル　とも\n"
	.string "いえる　きょだいな　とう　です\p"
	.string "こちらの　たてもの　では　シングル\n"
	.string "ダブル　マルチ　つうしんマルチの\l"
	.string "4つの　バトルルームで　たたかいを\l"
	.string "たのしむことが　できます！$"

BattleFrontier_ReceptionGate_Text_BattleDomeInfo:
	.string "バトルドームは　たまごの　ような\n"
	.string "かたちをした　おおきな　たてものです\p"
	.string "こちらでは　バトルトーナメント　という\n"
	.string "イベントが　かいさいされて　います\p"
	.string "なお　バトルトーナメントには\n"
	.string "シングルバトルよう　ダブルバトルようの\l"
	.string "2つの　コースが　あります！$"

BattleFrontier_ReceptionGate_Text_BattlePalaceInfo:
	.string "バトルパレスは　バトルフロンティアの\n"
	.string "みぎはじに　ある　あかい　たてものです\p"
	.string "こちらの　たてもの　では\n"
	.string "シングル　ダブルの　2つの\l"
	.string "バトルホールへの　ちょうせんが　できます$"

BattleFrontier_ReceptionGate_Text_BattleArenaInfo:
	.string "バトルアリーナは　バトルフロンティアの\n"
	.string "ちゅうおう　みぎに　いちする\l"
	.string "どうじょうの　ような　たてものです\p"
	.string "こちらでは　かちぬきチームバトル　という\n"
	.string "イベントを　かいさい　しております！$"

BattleFrontier_ReceptionGate_Text_BattleFactoryInfo:
	.string "バトルファクトリーは　ここをでて　いちばん\n"
	.string "ちかくにある　おおきな　ビルに　なります\p"
	.string "こちらでは　バトルトレード　という\n"
	.string "イベントを　かいさいして　おります\p"
	.string "なお　バトルトレードには\n"
	.string "シングルバトルよう　ダブルバトルようの\l"
	.string "2つの　コースが　ようい　されています！$"

BattleFrontier_ReceptionGate_Text_BattlePikeInfo:
	.string "バトルチューブは　バトルフロンティアの\n"
	.string "ちゅうおう　ひだりに　いちする\l"
	.string "ポケモンの　かたちを　した　たてものです\p"
	.string "こちらでは　バトルゲーム　という\n"
	.string "イベントを　かいさい　しております！$"

BattleFrontier_ReceptionGate_Text_BattlePyramidInfo:
	.string "バトルピラミッドは　きょだいな\n"
	.string "ピラミッドの　かたちをした　たてものです\p"
	.string "こちらでは　バトルアドベンチャー　という\n"
	.string "イベントを　かいさい　しております！$"

BattleFrontier_ReceptionGate_Text_RankingHallInfo:
	.string "ランキングホールは\n"
	.string "バトルタワーの　ちかくに　あります\p"
	.string "こちらは　バトルフロンティアで\n"
	.string "たたかった　トレーナーたちの\l"
	.string "もっとも　すばらしい　きろくを\l"
	.string "みることが　できます$"

BattleFrontier_ReceptionGate_Text_ExchangeCornerInfo:
	.string "ひきかえサービス　コーナーは\n"
	.string "バトルタワーの　ちかくに　あります\p"
	.string "こちらでは　バトルフロンティアの\n"
	.string "なかで　ためた　バトルポイントを\l"
	.string "すてきな　けいひんと\l"
	.string "こうかんする　ことが　できます！$"

BattleFrontier_ReceptionGate_Text_YourGuideToRules:
	.string "こちらでは　バトルフロンティアに　ある\n"
	.string "すべての　しせつに　きょうつう　した\l"
	.string "ちょうせんの　ための　きほんてきな\l"
	.string "ルールを　せつめい　いたします！$"

BattleFrontier_ReceptionGate_Text_LearnAboutWhat:
	.string "どの　せつめいが　ききたいですか？$"

BattleFrontier_ReceptionGate_Text_LevelModeInfo:
	.string "バトルフロンティアに　ある\n"
	.string "すべての　しせつの　ちょうせんは\l"
	.string "おおきく　レベル50の　コースと\l"
	.string "オープンレベルの　コースに　わかれています$"

BattleFrontier_ReceptionGate_Text_Level50Info:
	.string "レベル50の　コースでは　なまえの　とおり\n"
	.string "レベル50までの　ポケモンを\l"
	.string "ちょうせん　させることが　できます\p"
	.string "ただし　レベル50より　ひくい　レベルの\n"
	.string "ポケモンを　つれた　トレーナーが\l"
	.string "とうじょう　することは　ありません\l"
	.string "くれぐれも　ごちゅうい　ください\p"
	.string "なお　このコースが　バトルフロンティアの\n"
	.string "たたかいの　きほんと　なって　いますので\l"
	.string "ぜひ　チャレンジして　みてください$"

BattleFrontier_ReceptionGate_Text_OpenLevelInfo:
	.string "オープンレベルの　コースでは\n"
	.string "ちょうせんに　さんかする　ポケモンの\l"
	.string "レベルに　せいげんが　ありません\p"
	.string "あなたの　ポケモンの　レベルに　あわせて\n"
	.string "たいせんする　トレーナーの　ポケモンの\l"
	.string "レベルが　かわります\p"
	.string "ただし　レベル60より　ひくい　レベルの\n"
	.string "ポケモンを　つれた　トレーナーが\l"
	.string "とうじょう　することは　ありません$"

BattleFrontier_ReceptionGate_Text_MonEntryInfo:
	.string "タマゴや　いちぶの　れいがいを\n"
	.string "のぞいて　ほとんどの　ポケモンが\l"
	.string "すべての　しせつに　ちょうせん　できます\p"
	.string "ちょうせんの　ために\n"
	.string "ひつような　ポケモンの　かずは\l"
	.string "しせつに　よって　ちがいます\p"
	.string "ただし　どの　しせつでも\n"
	.string "おなじ　しゅるいの　ポケモンを\l"
	.string "2ひき　いじょう　さんか　させることは\l"
	.string "できませんので　ごちゅうい　ください$"

BattleFrontier_ReceptionGate_Text_HoldItemsInfo:
	.string "バトルフロンティアの　しせつに\n"
	.string "ポケモンを　ちょうせん　させるとき\p"
	.string "それぞれの　ポケモンが\n"
	.string "おなじ　どうぐを　もつことは　できません\p"
	.string "ちょうせん　させる　ポケモンには\n"
	.string "すべて　ちがう　どうぐを\l"
	.string "もたせて　おくように　してください$"

BattleFrontier_ReceptionGate_Text_YourGuideToFrontierPass:
	.string "こちらでは　フロンティアパスの\n"
	.string "せつめいを　いたします！$"

BattleFrontier_ReceptionGate_Text_LearnAboutWhich1:
	.string "どの　せつめいが　ききたいですか？$"

BattleFrontier_ReceptionGate_Text_SymbolsInfo:
	.string "バトルフロンティアの　7つの　しせつで\n"
	.string "つよさを　みとめられた　トレーナーが\l"
	.string "それぞれの　しせつの　シンボルを\l"
	.string "もらえることが　あります\p"
	.string "シンボルを　もらう　ためには\n"
	.string "なんにんも　トレーナーを　かちぬいたり\l"
	.string "なんども　せいは　したり⋯⋯\p"
	.string "なかなか　たいへんな　みちのりですが\n"
	.string "ぜひ　がんばって　くださいね！$"

BattleFrontier_ReceptionGate_Text_RecordedBattleInfo:
	.string "あなたの　たいせんを　ひとつだけ\n"
	.string "パスに　きろくする　ことが　できます\p"
	.string "おともだち　との　たいせんか\n"
	.string "バトルチューブ　バトルピラミッド　いがいの\l"
	.string "バトルフロンティアでの\l"
	.string "たいせんが　きろくできます\p"
	.string "たいせんが　おわった　ときに\n"
	.string "きろく　するか　どうかを　きめられます$"

BattleFrontier_ReceptionGate_Text_BattlePointsInfo:
	.string "バトルポイントは\n"
	.string "バトルフロンティアで　すばらしい\l"
	.string "たたかいを　した　トレーナーに\l"
	.string "あたえられる　ごほうびです\p"
	.string "ためた　ポイントは　ひきかえサービスで\n"
	.string "しょうひんと　ひきかえることが　できます$"
