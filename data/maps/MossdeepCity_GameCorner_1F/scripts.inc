MossdeepCity_GameCorner_1F_MapScripts::
	map_script MAP_SCRIPT_ON_FRAME_TABLE, MossdeepCity_GameCorner_1F_OnFrame
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, MossdeepCity_GameCorner_1F_OnWarp
	map_script MAP_SCRIPT_ON_LOAD, CableClub_OnLoad
	.byte 0

MossdeepCity_GameCorner_1F_OnWarp:
	map_script_2 VAR_CABLE_CLUB_STATE, USING_MINIGAME, CableClub_EventScript_CheckTurnAttendant
	.2byte 0

MossdeepCity_GameCorner_1F_OnFrame:
	map_script_2 VAR_CABLE_CLUB_STATE, USING_MINIGAME, CableClub_EventScript_ExitMinigameRoom
	.2byte 0

@ Script is redundant, the label in the goto also does lock and faceplayer
MossdeepCity_GameCorner_1F_EventScript_InfoMan::
	lock
	faceplayer
	goto MossdeepCity_GameCorner_1F_EventScript_InfoMan2
	release
	end

@ Script is redundant, the label in the goto also does lock and faceplayer
MossdeepCity_GameCorner_1F_EventScript_OldMan::
	lock
	faceplayer
	goto MossdeepCity_GameCorner_1F_EventScript_OldMan2
	release
	end


@ Everything below is leftover from RS
@ The house that was here in RS was moved to Sootopolis and replaced by the Game Corner
@ The text below is unused and duplicated in its replacement in Sootopolis City
@ And the BG Door event was moved inaccessibly into a wall

RS_MysteryEventsHouse_EventScript_Door::
	msgbox RS_MysteryEventsHouse_Text_DoorIsLocked, MSGBOX_SIGN
	end

RS_MysteryEventsHouse_Text_OldManGreeting:
	.string "わしも　わかいころは\n"
	.string "ポケモン　トレーナーとして\l"
	.string "せかいじゅうを　たび　していたのじゃ\p"
	.string "ジジイとなった　いまでは\n"
	.string "わかい　トレーナーの　しょうぶを　みるのが\l"
	.string "ゆいいつの　たのしみ　じゃ$"

RS_MysteryEventsHouse_Text_DoorIsLocked:
	.string "とびらには　かぎが　かかって　いるようだ！$"

RS_MysteryEventsHouse_Text_ChallengeVisitingTrainer:
	.string "いまは　{STR_VAR_1}　という　トレーナーが\n"
	.string "わしの　いえに　きておる！\p"
	.string "{STR_VAR_1}と　しょうぶ　してみたいのじゃな？$"

RS_MysteryEventsHouse_Text_YouWontBattle:
	.string "しょうぶ　せんのか⋯⋯\n"
	.string "しょうぶを　みられなくて　ガッカリ⋯⋯$"

RS_MysteryEventsHouse_Text_KeepItToA3On3:
	.string "おお　そうか　そうか！\p"
	.string "じゃが　この　いえは\n"
	.string "あんまり　がんじょう　じゃないから\p"
	.string "せめて　3たい3の\n"
	.string "しょうぶに　して　くれんかのう？$"

RS_MysteryEventsHouse_Text_SaveYourProgress:
	.string "じゃあ　しょうぶの　まえに\n"
	.string "レポートを　かいて　おいたほうが　よいぞ$"

RS_MysteryEventsHouse_Text_HopeToSeeAGoodMatch:
	.string "よい　しょうぶを　きたい　しておるぞ！$"

RS_MysteryEventsHouse_Text_BattleTie:
	.string "ひきわけ　じゃったか！\p"
	.string "おたがい　いっぽも　ゆずらぬ\n"
	.string "すばらしい　しょうぶ　じゃったぞ！$"

RS_MysteryEventsHouse_Text_BattleWon:
	.string "みごと　じゃったぞ！\p"
	.string "まるで　わしの　わかい　ころを\n"
	.string "みている　ようじゃわい！$"

RS_MysteryEventsHouse_Text_BattleLost:
	.string "ざんねん　じゃったのう\n"
	.string "じゃが　よい　しょうぶ　じゃったぞ！\l"
	.string "つぎこそは　かてると　よいのう$"
