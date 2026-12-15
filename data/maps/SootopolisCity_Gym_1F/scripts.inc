SootopolisCity_Gym_1F_MapScripts::
	map_script MAP_SCRIPT_ON_FRAME_TABLE, SootopolisCity_Gym_1F_OnFrame
	map_script MAP_SCRIPT_ON_RESUME, SootopolisCity_Gym_1F_OnResume
	map_script MAP_SCRIPT_ON_LOAD, SootopolisCity_Gym_1F_OnLoad
	map_script MAP_SCRIPT_ON_TRANSITION, SootopolisCity_Gym_1F_OnTransition
	.byte 0

SootopolisCity_Gym_1F_OnTransition:
	setvar VAR_ICE_STEP_COUNT, 1
	end

SootopolisCity_Gym_1F_OnResume:
	setstepcallback STEP_CB_SOOTOPOLIS_ICE
	end

SootopolisCity_Gym_1F_OnLoad:
	call SootopolisCity_Gym_1F_EventScript_CheckSetStairMetatiles
	special SetSootopolisGymCrackedIceMetatiles
	end

SootopolisCity_Gym_1F_EventScript_CheckSetStairMetatiles::
	goto_if_lt VAR_ICE_STEP_COUNT, 8, SootopolisCity_Gym_1F_EventScript_StopCheckingStairs  @ All stairs ice
	goto_if_lt VAR_ICE_STEP_COUNT, 28, SootopolisCity_Gym_1F_EventScript_OpenFirstStairs
	goto_if_lt VAR_ICE_STEP_COUNT, 67, SootopolisCity_Gym_1F_EventScript_OpenFirstAndSecondStairs
	setmetatile 8, 4, METATILE_SootopolisGym_Stairs, FALSE
	setmetatile 8, 5, METATILE_SootopolisGym_Stairs, FALSE

SootopolisCity_Gym_1F_EventScript_OpenFirstAndSecondStairs::
	setmetatile 8, 10, METATILE_SootopolisGym_Stairs, FALSE
	setmetatile 8, 11, METATILE_SootopolisGym_Stairs, FALSE

SootopolisCity_Gym_1F_EventScript_OpenFirstStairs::
	setmetatile 8, 15, METATILE_SootopolisGym_Stairs, FALSE
	setmetatile 8, 16, METATILE_SootopolisGym_Stairs, FALSE

SootopolisCity_Gym_1F_EventScript_StopCheckingStairs::
	return

SootopolisCity_Gym_1F_OnFrame:
	map_script_2 VAR_ICE_STEP_COUNT, 8, SootopolisCity_Gym_1F_EventScript_UnlockFirstStairs
	map_script_2 VAR_ICE_STEP_COUNT, 28, SootopolisCity_Gym_1F_EventScript_UnlockSecondStairs
	map_script_2 VAR_ICE_STEP_COUNT, 67, SootopolisCity_Gym_1F_EventScript_UnlockThirdStairs
	map_script_2 VAR_ICE_STEP_COUNT, 0, SootopolisCity_Gym_1F_EventScript_FallThroughIce
	.2byte 0

SootopolisCity_Gym_1F_EventScript_UnlockFirstStairs::
	addvar VAR_ICE_STEP_COUNT, 1
	delay 40
	playse SE_ICE_STAIRS
	call SootopolisCity_Gym_1F_EventScript_CheckSetStairMetatiles
	special DrawWholeMapView
	end

SootopolisCity_Gym_1F_EventScript_UnlockSecondStairs::
	addvar VAR_ICE_STEP_COUNT, 1
	delay 40
	playse SE_ICE_STAIRS
	call SootopolisCity_Gym_1F_EventScript_CheckSetStairMetatiles
	special DrawWholeMapView
	end

SootopolisCity_Gym_1F_EventScript_UnlockThirdStairs::
	addvar VAR_ICE_STEP_COUNT, 1
	delay 40
	playse SE_ICE_STAIRS
	call SootopolisCity_Gym_1F_EventScript_CheckSetStairMetatiles
	special DrawWholeMapView
	end

SootopolisCity_Gym_1F_EventScript_FallThroughIce::
	lockall
	delay 20
	applywaitmovement LOCALID_PLAYER, SootopolisCity_Gym_1F_Movement_FallThroughIce
	playse SE_FALL
	delay 60
	warphole MAP_SOOTOPOLIS_CITY_GYM_B1F
	waitstate
	end

SootopolisCity_Gym_1F_Movement_FallThroughIce:
	set_invisible
	step_end

SootopolisCity_Gym_1F_EventScript_Juan::
	trainerbattle_single TRAINER_JUAN_1, SootopolisCity_Gym_1F_Text_JuanIntro, SootopolisCity_Gym_1F_Text_JuanDefeat, SootopolisCity_Gym_1F_EventScript_JuanDefeated, NO_MUSIC
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, SootopolisCity_Gym_1F_EventScript_JuanRematch
	goto_if_unset FLAG_RECEIVED_TM_WATER_PULSE, SootopolisCity_Gym_1F_EventScript_GiveWaterPulse2
	goto_if_unset FLAG_BADGE06_GET, SootopolisCity_Gym_1F_EventScript_GoGetFortreeBadge
	msgbox SootopolisCity_Gym_1F_Text_JuanPostBattle, MSGBOX_DEFAULT
	release
	end

SootopolisCity_Gym_1F_EventScript_JuanDefeated::
	message SootopolisCity_Gym_1F_Text_ReceivedRainBadge
	waitmessage
	call Common_EventScript_PlayGymBadgeFanfare
	msgbox SootopolisCity_Gym_1F_Text_ExplainRainBadgeTakeThis, MSGBOX_DEFAULT
	setflag FLAG_DEFEATED_SOOTOPOLIS_GYM
	setflag FLAG_BADGE08_GET
	setflag FLAG_HIDE_SOOTOPOLIS_CITY_RESIDENTS
	setflag FLAG_HIDE_SOOTOPOLIS_CITY_STEVEN
	setflag FLAG_HIDE_SOOTOPOLIS_CITY_WALLACE
	setvar VAR_SOOTOPOLIS_CITY_STATE, 6
	clearflag FLAG_HIDE_SOOTOPOLIS_CITY_MAN_1
	setvar VAR_0x8008, 8
	call Common_EventScript_SetGymTrainers
	call SootopolisCity_Gym_1F_EventScript_GiveWaterPulse
	closemessage
	delay 30
	playfanfare MUS_REGISTER_MATCH_CALL
	msgbox SootopolisCity_Gym_1F_Text_RegisteredJuan, MSGBOX_DEFAULT
	waitfanfare
	closemessage
	delay 30
	setflag FLAG_ENABLE_JUAN_MATCH_CALL
	release
	end

SootopolisCity_Gym_1F_EventScript_GiveWaterPulse::
	giveitem ITEM_TM_WATER_PULSE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_BagIsFull
	msgbox SootopolisCity_Gym_1F_Text_ExplainWaterPulse, MSGBOX_DEFAULT
	setflag FLAG_RECEIVED_TM_WATER_PULSE
	return

SootopolisCity_Gym_1F_EventScript_GiveWaterPulse2::
	giveitem ITEM_TM_WATER_PULSE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	msgbox SootopolisCity_Gym_1F_Text_ExplainWaterPulse, MSGBOX_DEFAULT
	setflag FLAG_RECEIVED_TM_WATER_PULSE
	release
	end

SootopolisCity_Gym_1F_EventScript_GoGetFortreeBadge::
	msgbox SootopolisCity_Gym_1F_Text_GoGetFortreeBadge, MSGBOX_DEFAULT
	release
	end

SootopolisCity_Gym_1F_EventScript_JuanRematch::
	trainerbattle_rematch_double TRAINER_JUAN_1, SootopolisCity_Gym_1F_Text_JuanPreRematch, SootopolisCity_Gym_1F_Text_JuanRematchDefeat, SootopolisCity_Gym_1F_Text_JuanRematchNeedTwoMons
	msgbox SootopolisCity_Gym_1F_Text_JuanPostRematch, MSGBOX_AUTOCLOSE
	end

SootopolisCity_Gym_1F_EventScript_GymGuide::
	lock
	faceplayer
	goto_if_set FLAG_DEFEATED_SOOTOPOLIS_GYM, SootopolisCity_Gym_1F_EventScript_GymGuidePostVictory
	msgbox SootopolisCity_Gym_1F_Text_GymGuideAdvice, MSGBOX_DEFAULT
	release
	end

SootopolisCity_Gym_1F_EventScript_GymGuidePostVictory::
	msgbox SootopolisCity_Gym_1F_Text_GymGuidePostVictory, MSGBOX_DEFAULT
	release
	end

SootopolisCity_Gym_1F_EventScript_LeftGymStatue::
	lockall
	goto_if_set FLAG_BADGE08_GET, SootopolisCity_Gym_1F_EventScript_GymStatueCertified
	goto SootopolisCity_Gym_1F_EventScript_GymStatue
	end

SootopolisCity_Gym_1F_EventScript_RightGymStatue::
	lockall
	goto_if_set FLAG_BADGE08_GET, SootopolisCity_Gym_1F_EventScript_GymStatueCertified
	goto SootopolisCity_Gym_1F_EventScript_GymStatue
	end

SootopolisCity_Gym_1F_EventScript_GymStatueCertified::
	msgbox SootopolisCity_Gym_1F_Text_GymStatueCertified, MSGBOX_DEFAULT
	releaseall
	end

SootopolisCity_Gym_1F_EventScript_GymStatue::
	msgbox SootopolisCity_Gym_1F_Text_GymStatue, MSGBOX_DEFAULT
	releaseall
	end

SootopolisCity_Gym_1F_Text_GymGuideAdvice:
	.string "げんき　しとぉや！！\n"
	.string "チャンピオンを　めざす　{PLAYER}！！\p"
	.string "ルネシティの　ジムリーダー　アダンは\n"
	.string "みずタイプ　ポケモンを　つかいこなす！\p"
	.string "そして　アダンがいる　ところ　までは\n"
	.string "こおりの　ゆかが　ゆくてを　さえぎる⋯⋯\p"
	.string "ごめんな！　きみに　おしえて\n"
	.string "あげられるのは　ここまで　なんだ⋯⋯！\p"
	.string "あとは　じぶんで　きばってくれッ！$"

SootopolisCity_Gym_1F_Text_GymGuidePostVictory:
	.string "ホウエンで　いちばん　つよいと　いわれる\n"
	.string "アダンに　かったのかあ！！\p"
	.string "よし！　きみの\n"
	.string "トレーナーカードを　みたまえ！\p"
	.string "すべての　バッジが　そろっているなら\n"
	.string "いよいよ　ポケモンリーグ　ちょうせんだ！$"

SootopolisCity_Gym_1F_Text_JuanIntro:
	.string "ユーは　しっていますか？\p"
	.string "ミクリに　ポケモンを　おしえたのは\n"
	.string "なにをかくそう　このアダン⋯⋯\l"
	.string "すなわち　わたくし　だということを\p"
	.string "いちどは　ジムリーダーから　みをひき\n"
	.string "このジムも　かれに　まかせて　いましたが\l"
	.string "ちょっとした　リーズン⋯⋯\l"
	.string "すなわち　りゆうが　できましてね\l"
	.string "もういちど　カムバック　したのです\p"
	.string "⋯⋯おっと\n"
	.string "おしゃべりは　これくらいにして\l"
	.string "そろそろ　しょうぶを　はじめましょう\p"
	.string "さあ　ぞんぶんに　ごらんなさい\n"
	.string "わたしと　ポケモンが　おりなす\l"
	.string "みずの　イリュージョンを！$"

@ NOTE: This defeat text actually causes a buffer overflow. It's about 50 bytes too long for
@ the gDisplayedStringBattle buffer that it's put into, and it stomps all over the gBattleTextBuffs
@ after, as well as the otherwise unused array after that. One wonders if that's the reason for
@ the existence of that unused array of ints.
SootopolisCity_Gym_1F_Text_JuanDefeat:
	.string "たははは！　ユー　アー　ウィナー！\n"
	.string "すなわち　わたくしの　まけです\p"
	.string "ユーには　だれにも　まけない\n"
	.string "さいのうの　きらめきが　かんじられます！\p"
	.string "しかし　わたくしや　ミクリに　くらべると\n"
	.string "ちょっと　はなやかさが　たりませんな！\p"
	.string "わたしの　ふくでも\n"
	.string "かして　あげましょうか？\p"
	.string "⋯⋯　⋯⋯　⋯⋯\n"
	.string "⋯⋯　⋯⋯　⋯⋯\p"
	.string "はっはっは　ジョークですよ！\n"
	.string "ユーには　ふくの　かわりに\l"
	.string "この　レインバッジを　さしあげましょう！$"

SootopolisCity_Gym_1F_Text_ReceivedRainBadge:
	.string "{PLAYER}は　アダンから\n"
	.string "レインバッジを　もらった！$"

SootopolisCity_Gym_1F_Text_ExplainRainBadgeTakeThis:
	.string "レインバッジを　もっていると\n"
	.string "すべての　ポケモンが\l"
	.string "ユーに　たいして　すなおに　なるでしょう\p"
	.string "はげしく　ながれる　たきも\n"
	.string "ひでんわざ　たきのぼりを　つかって\l"
	.string "のぼれる　ように　してくれます\p"
	.string "それから　わたくしとの　しょうぶを\n"
	.string "わすれないように　これを⋯⋯$"

SootopolisCity_Gym_1F_Text_ExplainWaterPulse:
	.string "ユーに　わたした　その　わざマシン\n"
	.string "なかみは　みずのはどう\p"
	.string "つかうと　ときおり　ちょうおんぱで\n"
	.string "あいてを　こんらん　させるのです！\p"
	.string "⋯⋯　⋯⋯　⋯⋯$"

SootopolisCity_Gym_1F_Text_RegisteredJuan:
	.string "ジムリーダー　アダンを\n"
	.string "ポケナビに　とうろく　した！$"

SootopolisCity_Gym_1F_Text_JuanPostBattle:
	.string "ホウエンで　あつめられる\n"
	.string "すべての　ジムバッジを　てにいれた\l"
	.string "トレーナーが　いくべき　ばしょ\p"
	.string "それが　ポケモンリーグ\p"
	.string "ポケモンリーグに　いくならば\n"
	.string "ホウエンちほうの　さいはて\l"
	.string "サイユウという　しまに　むかうのです$"

SootopolisCity_Gym_1F_Text_GoGetFortreeBadge:
	.string "ホウエンで　あつめられる\n"
	.string "ジムバッジは　あと　ひとつ\p"
	.string "ユーが　ポケモンリーグに　いどむ　つもりなら\n"
	.string "ヒワマキの　ポケモンジムで\l"
	.string "のこりの　バッジを　てにいれるのです$"

SootopolisCity_Gym_1F_Text_GymStatue:
	.string "ルネシティ　ポケモンジム$"

SootopolisCity_Gym_1F_Text_GymStatueCertified:
	.string "ルネシティ　ポケモンジム\p"
	.string "アダン　にんてい　トレーナー！\n"
	.string "{PLAYER}$"

SootopolisCity_Gym_1F_Text_JuanPreRematch:
	.string "アダン“いつもの　サイレンス⋯⋯\n"
	.string "しずけさを　とりもどした　このジムに\p"
	.string "またもや　わかき　タイフーンが\n"
	.string "うでだめしに　あらわれましたね！\p"
	.string "いいですとも！\p"
	.string "なんどでも　ユーの　あいてを\n"
	.string "して　さしあげましょう！$"

SootopolisCity_Gym_1F_Text_JuanRematchDefeat:
	.string "たははは！　ユー　アー　ウィナー！\n"
	.string "またしても　わたくしの　まけです$"

SootopolisCity_Gym_1F_Text_JuanPostRematch:
	.string "アダン“わたしの　でしに　なれと　いっても\n"
	.string "きっと　ユーは　ことわる　でしょうね\p"
	.string "せめて　わたしが　きている　コートを\n"
	.string "プレゼント　したいの　ですが⋯⋯\l"
	.string "おそらく　ユーは　うけとらない　でしょう\p"
	.string "それが　ジェントルマン　というものです\n"
	.string "ほっほっほっほ！$"

SootopolisCity_Gym_1F_Text_JuanRematchNeedTwoMons:
	.string "アダン“いつもの　サイレンス⋯⋯\n"
	.string "しずけさを　とりもどした　このジムに\p"
	.string "またもや　わかき　タイフーンが\n"
	.string "うでだめしに　あらわれましたね！\p"
	.string "いいですとも！\n"
	.string "なんどでも　ユーの　あいてを⋯⋯\p"
	.string "⋯⋯アハン？\n"
	.string "ユーは　たたかえる　ポケモンを\l"
	.string "1ひきしか　もっていない　ようですね\p"
	.string "ねがわくば　2ひき　いじょうの\n"
	.string "ポケモンを　もってきて　プリーズ$"
