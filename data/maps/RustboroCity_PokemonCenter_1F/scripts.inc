RustboroCity_PokemonCenter_1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, RustboroCity_PokemonCenter_1F_OnTransition
	map_script MAP_SCRIPT_ON_RESUME, CableClub_OnResume
	.byte 0

RustboroCity_PokemonCenter_1F_OnTransition:
	setrespawn HEAL_LOCATION_RUSTBORO_CITY
	call Common_EventScript_UpdateBrineyLocation
	end

RustboroCity_PokemonCenter_1F_EventScript_Nurse::
	setvar VAR_0x800B, LOCALID_RUSTBORO_NURSE
	call Common_EventScript_PkmnCenterNurse
	waitmessage
	waitbuttonpress
	release
	end

RustboroCity_PokemonCenter_1F_EventScript_Man::
	msgbox RustboroCity_PokemonCenter_1F_Text_PokemonHavePersonalities, MSGBOX_NPC
	end

RustboroCity_PokemonCenter_1F_EventScript_Boy::
	msgbox RustboroCity_PokemonCenter_1F_Text_MaleAndFemalePokemon, MSGBOX_NPC
	end

RustboroCity_PokemonCenter_1F_EventScript_Girl::
	msgbox RustboroCity_PokemonCenter_1F_Text_HMCutNextDoor, MSGBOX_NPC
	end

RustboroCity_PokemonCenter_1F_Text_PokemonHavePersonalities:
	.string "わしの　ポケモンは　むじゃき　で\n"
	.string "ともだちの　ポケモンは　ようき　なんだよ\p"
	.string "ポケモンにも　せいかくが　ある　というのは\n"
	.string "なかなか　おもしろい　もんだねー！$"

RustboroCity_PokemonCenter_1F_Text_MaleAndFemalePokemon:
	.string "にんげんと　おなじで\n"
	.string "ポケモンにも　オスと　メスが　いるんだけど\l"
	.string "だから　なにが　ちがうのかは\l"
	.string "さっぱり　わかっていない　らしいよ$"

RustboroCity_PokemonCenter_1F_Text_HMCutNextDoor:
	.string "となりの　いえの　おじさんが　くれた\n"
	.string "ひでんマシンで　あたしの　ポケモン\l"
	.string "ほそい　きを　きることが　できるんだ！$"
