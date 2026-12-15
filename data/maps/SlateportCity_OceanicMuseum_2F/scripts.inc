SlateportCity_OceanicMuseum_2F_MapScripts::
	.byte 0

SlateportCity_OceanicMuseum_2F_EventScript_CaptStern::
	lock
	faceplayer
	msgbox SlateportCity_OceanicMuseum_2F_Text_ThankYouForTheParts, MSGBOX_DEFAULT
	closemessage
	playbgm MUS_ENCOUNTER_AQUA, TRUE
	addobject LOCALID_OCEANIC_MUSEUM_2F_GRUNT_1
	applywaitmovement LOCALID_OCEANIC_MUSEUM_2F_GRUNT_1, SlateportCity_OceanicMuseum_2F_Movement_FirstGruntEnter
	addobject LOCALID_OCEANIC_MUSEUM_2F_GRUNT_2
	applywaitmovement LOCALID_OCEANIC_MUSEUM_2F_GRUNT_2, SlateportCity_OceanicMuseum_2F_Movement_SecondGruntEnter
	applymovement LOCALID_OCEANIC_MUSEUM_2F_GRUNT_1, SlateportCity_OceanicMuseum_2F_Movement_FirstGruntApproach
	applymovement LOCALID_OCEANIC_MUSEUM_2F_GRUNT_2, SlateportCity_OceanicMuseum_2F_Movement_SecondGruntApproach
	waitmovement 0
	call_if_eq VAR_FACING, DIR_SOUTH, SlateportCity_OceanicMuseum_2F_EventScript_PlayerFaceGrunts
	call_if_eq VAR_FACING, DIR_EAST, SlateportCity_OceanicMuseum_2F_EventScript_PlayerFaceGrunts
	msgbox SlateportCity_OceanicMuseum_2F_Text_WellTakeThoseParts, MSGBOX_DEFAULT
	call_if_ne VAR_FACING, DIR_EAST, SlateportCity_OceanicMuseum_2F_EventScript_SternFaceGrunts
	msgbox SlateportCity_OceanicMuseum_2F_Text_SternWhoAreYou, MSGBOX_DEFAULT
	msgbox SlateportCity_OceanicMuseum_2F_Text_WereTeamAqua, MSGBOX_DEFAULT
	closemessage
	applywaitmovement LOCALID_OCEANIC_MUSEUM_2F_GRUNT_2, SlateportCity_OceanicMuseum_2F_Movement_GruntApproachToBattle
	call_if_eq VAR_FACING, DIR_SOUTH, SlateportCity_OceanicMuseum_2F_EventScript_PlayerApproachGruntSouth
	call_if_eq VAR_FACING, DIR_WEST, SlateportCity_OceanicMuseum_2F_EventScript_PlayerApproachGruntWest
	trainerbattle_no_intro TRAINER_GRUNT_MUSEUM_1, SlateportCity_OceanicMuseum_2F_Text_Grunt1Defeat
	msgbox SlateportCity_OceanicMuseum_2F_Text_BossGoingToBeFurious, MSGBOX_DEFAULT
	closemessage
	applywaitmovement LOCALID_OCEANIC_MUSEUM_2F_GRUNT_2, SlateportCity_OceanicMuseum_2F_Movement_GruntDefeated
	applywaitmovement LOCALID_OCEANIC_MUSEUM_2F_GRUNT_1, SlateportCity_OceanicMuseum_2F_Movement_GruntApproachToBattle
	msgbox SlateportCity_OceanicMuseum_2F_Text_LetMeTakeCareOfThis, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_GRUNT_MUSEUM_2, SlateportCity_OceanicMuseum_2F_Text_Grunt2Defeat
	applywaitmovement LOCALID_OCEANIC_MUSEUM_2F_GRUNT_1, SlateportCity_OceanicMuseum_2F_Movement_GruntDefeated
	applymovement LOCALID_OCEANIC_MUSEUM_2F_GRUNT_1, Common_Movement_WalkInPlaceFasterDown
	applymovement LOCALID_OCEANIC_MUSEUM_2F_GRUNT_2, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	msgbox SlateportCity_OceanicMuseum_2F_Text_MeddlingKid, MSGBOX_DEFAULT
	closemessage
	delay 35
	addobject LOCALID_OCEANIC_MUSEUM_2F_ARCHIE
	applymovement LOCALID_OCEANIC_MUSEUM_2F_ARCHIE, SlateportCity_OceanicMuseum_2F_Movement_ArchieEnter
	applymovement LOCALID_OCEANIC_MUSEUM_2F_GRUNT_2, SlateportCity_OceanicMuseum_2F_Movement_GruntMoveForArchie
	waitmovement 0
	msgbox SlateportCity_OceanicMuseum_2F_Text_CameToSeeWhatsTakingSoLong, MSGBOX_DEFAULT
	closemessage
	applywaitmovement LOCALID_OCEANIC_MUSEUM_2F_ARCHIE, SlateportCity_OceanicMuseum_2F_Movement_ArchieApproachPlayer
	msgbox SlateportCity_OceanicMuseum_2F_Text_ArchieWarning, MSGBOX_DEFAULT
	closemessage
	savebgm MUS_DUMMY
	fadedefaultbgm
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_OCEANIC_MUSEUM_2F_ARCHIE
	removeobject LOCALID_OCEANIC_MUSEUM_2F_GRUNT_1
	removeobject LOCALID_OCEANIC_MUSEUM_2F_GRUNT_2
	fadescreen FADE_FROM_BLACK
	delay 30
	setflag FLAG_HIDE_SLATEPORT_CITY_OCEANIC_MUSEUM_AQUA_GRUNTS
	applywaitmovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	msgbox SlateportCity_OceanicMuseum_2F_Text_SternThankYouForSavingUs, MSGBOX_DEFAULT
	setvar VAR_0x8004, ITEM_DEVON_GOODS
	call Common_EventScript_PlayerHandedOverTheItem
	msgbox SlateportCity_OceanicMuseum_2F_Text_SternIveGotToGo, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	playfanfare MUS_HEAL
	waitfanfare
	special HealPlayerParty
	removeobject LOCALID_OCEANIC_MUSEUM_2F_CAPT_STERN
	setflag FLAG_HIDE_ROUTE_110_TEAM_AQUA
	call_if_eq VAR_REGISTER_BIRCH_STATE, 0, SlateportCity_OceanicMuseum_2F_EventScript_ReadyRegisterBirch
	setflag FLAG_DELIVERED_DEVON_GOODS
	clearflag FLAG_HIDE_ROUTE_116_DEVON_EMPLOYEE
	setflag FLAG_HIDE_RUSTBORO_CITY_DEVON_CORP_3F_EMPLOYEE
	setvar VAR_SLATEPORT_OUTSIDE_MUSEUM_STATE, 1
	fadescreen FADE_FROM_BLACK
	release
	end

SlateportCity_OceanicMuseum_2F_EventScript_ReadyRegisterBirch::
	setvar VAR_REGISTER_BIRCH_STATE, 1
	return

SlateportCity_OceanicMuseum_2F_EventScript_PlayerFaceGrunts::
	applywaitmovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
	return

SlateportCity_OceanicMuseum_2F_EventScript_SternFaceGrunts::
	applywaitmovement LOCALID_OCEANIC_MUSEUM_2F_CAPT_STERN, Common_Movement_WalkInPlaceFasterLeft
	return

SlateportCity_OceanicMuseum_2F_EventScript_PlayerApproachGruntSouth::
	applywaitmovement LOCALID_PLAYER, SlateportCity_OceanicMuseum_2F_Movement_PlayerApproachGruntSouth
	return

SlateportCity_OceanicMuseum_2F_EventScript_PlayerApproachGruntWest::
	applywaitmovement LOCALID_PLAYER, SlateportCity_OceanicMuseum_2F_Movement_PlayerApproachGruntWest
	return

SlateportCity_OceanicMuseum_2F_Movement_PlayerApproachGruntSouth:
	walk_left
	walk_down
	walk_in_place_faster_left
	step_end

SlateportCity_OceanicMuseum_2F_Movement_PlayerApproachGruntWest:
	walk_up
	walk_left
	walk_left
	walk_down
	walk_in_place_faster_left
	step_end

SlateportCity_OceanicMuseum_2F_Movement_Unused:
	walk_up
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_up
	walk_up
	walk_left
	walk_left
	walk_up
	walk_up
	delay_8
	step_end

SlateportCity_OceanicMuseum_2F_Movement_ArchieApproachPlayer:
	walk_right
	step_end

SlateportCity_OceanicMuseum_2F_Movement_ArchieEnter:
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_right
	walk_right
	walk_right
	walk_right
	step_end

SlateportCity_OceanicMuseum_2F_Movement_GruntApproachToBattle:
	walk_right
	step_end

SlateportCity_OceanicMuseum_2F_Movement_FirstGruntEnter:
	walk_down
	walk_right
	walk_in_place_faster_down
	step_end

SlateportCity_OceanicMuseum_2F_Movement_FirstGruntApproach:
	walk_down
	walk_down
	walk_down
	walk_right
	walk_right
	walk_right
	step_end

SlateportCity_OceanicMuseum_2F_Movement_GruntDefeated:
	lock_facing_direction
	walk_left
	unlock_facing_direction
	step_end

SlateportCity_OceanicMuseum_2F_Movement_SecondGruntEnter:
	walk_down
	step_end

SlateportCity_OceanicMuseum_2F_Movement_SecondGruntApproach:
	walk_down
	walk_down
	walk_down
	walk_down
	walk_right
	walk_right
	walk_right
	walk_right
	step_end

SlateportCity_OceanicMuseum_2F_Movement_GruntMoveForArchie:
	delay_16
	delay_16
	delay_16
	delay_16
	delay_16
	delay_16
	delay_16
	delay_16
	delay_8
	walk_fast_down
	walk_in_place_faster_up
	step_end

SlateportCity_OceanicMuseum_2F_EventScript_WaterQualitySample1::
	msgbox SlateportCity_OceanicMuseum_2F_Text_WaterQualitySample1, MSGBOX_SIGN
	end

SlateportCity_OceanicMuseum_2F_EventScript_WaterQualitySample2::
	msgbox SlateportCity_OceanicMuseum_2F_Text_WaterQualitySample2, MSGBOX_SIGN
	end

SlateportCity_OceanicMuseum_2F_EventScript_PressureExperiment::
	msgbox SlateportCity_OceanicMuseum_2F_Text_PressureExperiment, MSGBOX_SIGN
	end

SlateportCity_OceanicMuseum_2F_EventScript_HoennModel::
	msgbox SlateportCity_OceanicMuseum_2F_Text_HoennModel, MSGBOX_SIGN
	end

SlateportCity_OceanicMuseum_2F_EventScript_DeepSeawaterDisplay::
	msgbox SlateportCity_OceanicMuseum_2F_Text_DeepSeawaterDisplay, MSGBOX_SIGN
	end

SlateportCity_OceanicMuseum_2F_EventScript_SurfaceSeawaterDisplay::
	msgbox SlateportCity_OceanicMuseum_2F_Text_SurfaceSeawaterDisplay, MSGBOX_SIGN
	end

SlateportCity_OceanicMuseum_2F_EventScript_SSTidalReplica::
	msgbox SlateportCity_OceanicMuseum_2F_Text_SSTidalReplica, MSGBOX_SIGN
	end

SlateportCity_OceanicMuseum_2F_EventScript_SubmarineReplica::
	msgbox SlateportCity_OceanicMuseum_2F_Text_SubmarineReplica, MSGBOX_SIGN
	end

SlateportCity_OceanicMuseum_2F_EventScript_SubmersibleReplica::
	msgbox SlateportCity_OceanicMuseum_2F_Text_SumbersibleReplica, MSGBOX_SIGN
	end

SlateportCity_OceanicMuseum_2F_EventScript_SSAnneReplica::
	msgbox SlateportCity_OceanicMuseum_2F_Text_SSAnneReplica, MSGBOX_SIGN
	end

SlateportCity_OceanicMuseum_2F_EventScript_MuseumPatron1::
	msgbox SlateportCity_OceanicMuseum_2F_Text_RemindsMeOfAbandonedShip, MSGBOX_NPC
	end

SlateportCity_OceanicMuseum_2F_EventScript_MuseumPatron2::
	msgbox SlateportCity_OceanicMuseum_2F_Text_DontRunInMuseum, MSGBOX_NPC
	end

SlateportCity_OceanicMuseum_2F_EventScript_MuseumPatron3::
	lock
	faceplayer
	msgbox SlateportCity_OceanicMuseum_2F_Text_WantToRideSubmarine, MSGBOX_DEFAULT
	closemessage
	applywaitmovement VAR_LAST_TALKED, Common_Movement_FaceOriginalDirection
	release
	end

SlateportCity_OceanicMuseum_2F_Text_ThankYouForTheParts:
	.string "はい？　クスノキは　わたし　だが⋯⋯？\p"
	.string "おお！　それは　デボンの　ツワブキさんに\n"
	.string "たのんで　おいた　パーツだね！\p"
	.string "いやー　どうも　ごくろうさま！\n"
	.string "おかげで　しゅっぱつ　できそうだ⋯⋯$"

SlateportCity_OceanicMuseum_2F_Text_WellTakeThoseParts:
	.string "へへへ　その　パーツ\n"
	.string "おれたちが　いただくぜ！$"

SlateportCity_OceanicMuseum_2F_Text_SternWhoAreYou:
	.string "クスノキ“だ　だれだ　きみたちは！$"

SlateportCity_OceanicMuseum_2F_Text_WereTeamAqua:
	.string "おれたち　アクアだん！\p"
	.string "リーダーが　そのパーツを　ほしがってるんだ！\n"
	.string "なにも　いわずに　よこせ！$"

SlateportCity_OceanicMuseum_2F_Text_Grunt1Defeat:
	.string "うわー！\n"
	.string "こどもに　やられちまった！$"

SlateportCity_OceanicMuseum_2F_Text_BossGoingToBeFurious:
	.string "やばい⋯⋯\n"
	.string "リーダーに　おこられちまうぞ⋯⋯$"

SlateportCity_OceanicMuseum_2F_Text_LetMeTakeCareOfThis:
	.string "ふん！　だらしない　やつめ！\n"
	.string "ここは　おれに　まかせてもらうぜ！$"

SlateportCity_OceanicMuseum_2F_Text_Grunt2Defeat:
	.string "なんだと！\n"
	.string "おれも　まけてしまった！$"

SlateportCity_OceanicMuseum_2F_Text_MeddlingKid:
	.string "ど　どうしよう⋯⋯\n"
	.string "パーツを　うばえないと　まずくないか？\p"
	.string "うむ⋯⋯\n"
	.string "まさか　こどもに　じゃま　されるなんて\l"
	.string "これっぽっちも　おもってなかったぜ$"

SlateportCity_OceanicMuseum_2F_Text_CameToSeeWhatsTakingSoLong:
	.string "パーツを　うばうのに\n"
	.string "いつまで　かかっているのかと　おもえば\l"
	.string "こんな　こどもに　じゃま　されていたのか？$"

SlateportCity_OceanicMuseum_2F_Text_ArchieWarning:
	.string "われわれは\n"
	.string "うみを　あいする　アクアだん！\p"
	.string "そして　おれは\n"
	.string "アクアだんの　リーダー　アオギリだ\p"
	.string "われわれの　じゃまをする　おまえは⋯⋯\n"
	.string "ま　まさか！\l"
	.string "マグマだんの　なかま　なのか！？\p"
	.string "いや　それにしては\n"
	.string "みにつけている　ふくが　ちがうな\p"
	.string "⋯⋯　⋯⋯　⋯⋯\n"
	.string "⋯⋯　⋯⋯　⋯⋯\p"
	.string "ポケモンも　ひとも　すべての　いのちは\n"
	.string "うみから　うまれた⋯⋯\p"
	.string "だから　アクアだんは\n"
	.string "うみを　ふやそうと　しているのだよ\p"
	.string "どうだい？\n"
	.string "とても　すばらしい　ことだろう？\p"
	.string "まあ　いい⋯⋯\n"
	.string "まだ　わかい　おまえに\l"
	.string "われわれの　りそうなど　わかるまい⋯⋯\p"
	.string "だが　このさきも　われわれの\n"
	.string "かつどうを　じゃまする　つもりなら\l"
	.string "ただでは　すまさない　からな！\p"
	.string "それだけは　おぼえて　おくのだ！$"

SlateportCity_OceanicMuseum_2F_Text_SternThankYouForSavingUs:
	.string "クスノキ“きみは⋯⋯\n"
	.string "そうか　{PLAYER}{KUN}　というのか⋯⋯\p"
	.string "いやあ　あぶない　ところ　だった！\n"
	.string "たすけてくれて　ありがとうよ！\p"
	.string "おっと　そうだった！\n"
	.string "デボンに　たのんでおいた　パーツを\l"
	.string "もってきて　くれたの　わすれていたよ！$"

SlateportCity_OceanicMuseum_2F_Text_SternIveGotToGo:
	.string "クスノキ“おっと！\n"
	.string "こうしちゃ　いられない！\p"
	.string "そろそろ　かいてい　ちょうさに\n"
	.string "しゅっぱつ　する　じかんだ！\p"
	.string "わたしは　これで　しつれい　するけど\n"
	.string "きみは　ゆっくり　かんないを\l"
	.string "けんぶつ　していって　くれたまえ！$"

SlateportCity_OceanicMuseum_2F_Text_RemindsMeOfAbandonedShip:
	.string "ふねの　もけいを　みておると\n"
	.string "ムロの　ちかくに　ある\l"
	.string "すてられぶねを　おもいだすのう⋯⋯$"

SlateportCity_OceanicMuseum_2F_Text_DontRunInMuseum:
	.string "はくぶつかんの　なかを\n"
	.string "はしり　まわるんじゃ　ありませんよッ！$"

SlateportCity_OceanicMuseum_2F_Text_WantToRideSubmarine:
	.string "せんすいてい　かっこいー！\n"
	.string "おれも　のりてーよ！$"

SlateportCity_OceanicMuseum_2F_Text_WaterQualitySample1:
	.string "‘すいしつ　サンプル　1’\n"
	.string "と　かかれた　ラベルが　はってある！\p"
	.string "うみは　みんな　つながって　いるのに\n"
	.string "ちいきに　よって　すこし　ちがうらしい$"

SlateportCity_OceanicMuseum_2F_Text_WaterQualitySample2:
	.string "‘すいしつ　サンプル　2’\n"
	.string "と　かかれた　ラベルが　はってある！\p"
	.string "ちいきが　ちがえば　うみの　みずの\n"
	.string "しょっぱさも　ちがったり　するのかな？$"

SlateportCity_OceanicMuseum_2F_Text_PressureExperiment:
	.string "ゴムで　できた　ボールが\n"
	.string "ふくらんだり　しぼんだり　している！\p"
	.string "‘うみの　そこには　すいあつ　といって\n"
	.string "　みずじたいの　おもさが　かかります’\p"
	.string "‘あさい　ところでは　すいあつも　かるく\n"
	.string "　ふかい　ところでは　なんまんトン　もの\l"
	.string "　すいあつが　かかるのです’$"

SlateportCity_OceanicMuseum_2F_Text_HoennModel:
	.string "‘ホウエン　ちほうの　もけい’\p"
	.string "ホウエンちほう　ぜんたいの　ミニチュアだ！\n"
	.string "ミシロタウンは　どのへん　だろう？$"

SlateportCity_OceanicMuseum_2F_Text_DeepSeawaterDisplay:
	.string "かいすいの　ながれに　ついての　てんじだ！\p"
	.string "‘うみの　そこに　ちかい　ところ　では\n"
	.string "　みずの　おんどや　えんぶんの　ちがいで\l"
	.string "　うみの　みずが　ながれて　いきます’$"

SlateportCity_OceanicMuseum_2F_Text_SurfaceSeawaterDisplay:
	.string "かいすいの　ながれに　ついての　てんじだ！\p"
	.string "‘うみの　ひょうめん　あたり　では\n"
	.string "　かぜの　ちからに　よって\l"
	.string "　うみの　みずが　ながれて　いきます’$"

SlateportCity_OceanicMuseum_2F_Text_SSTidalReplica:
	.string "‘れんらくせん　タイドリップごう’\p"
	.string "これは　げんざい　クスノキ　ぞうせんじょで\n"
	.string "つくられている　ふねの　もけい　です！$"

SlateportCity_OceanicMuseum_2F_Text_SubmarineReplica:
	.string "‘せんすいてい　かいえん　1ごう’\p"
	.string "うみの　そこを　ちょうさ　するための\n"
	.string "こうせいのう　せんすいていの　もけい　です！$"

SlateportCity_OceanicMuseum_2F_Text_SumbersibleReplica:
	.string "‘せんすい　ポッド’\p"
	.string "かいていで　さぎょうを　するための\n"
	.string "むじん　こがたポッドの　もけい　です！$"

SlateportCity_OceanicMuseum_2F_Text_SSAnneReplica:
	.string "‘サント·アンヌ　ごう’\p"
	.string "せかいを　いっしゅう　している\n"
	.string "ごうか　きゃくせんの　もけい　です！$"
