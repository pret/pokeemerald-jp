.include "sound/MPlayDef.s"

	.section .rodata

se_contest_place_1: @ 0x088688AC
	.byte	KEYSH, 0
	.byte	TEMPO, 72
	.byte	VOICE, 80
	.byte	VOL, 110
	.byte	PAN, 64
	.byte	W06
	.byte	N06, Cn3, v112
	.byte	W06
	.byte	N15, Gn3
	.byte	W12
	.byte	W03
	.byte	PAN, 16
	.byte	N09, Gn3, v024
	.byte	W09
	.byte	FINE

se_contest_place_2: @ 0x088688C6
	.byte	KEYSH, 0
	.byte	VOICE, 81
	.byte	VOL, 110
	.byte	PAN, 64
	.byte	W06
	.byte	N06, Gn2, v112
	.byte	W06
	.byte	N15, Cn3
	.byte	W12
	.byte	W03
	.byte	PAN, 112
	.byte	N09, Cn3, v024
	.byte	W09
	.byte	FINE

se_contest_place_3: @ 0x088688DE
	.byte	KEYSH, 0
	.byte	VOICE, 47
	.byte	VOL, 110
	.byte	N06, Cn3, v024
	.byte	W06
	.byte	Cn2, v127
	.byte	W06
	.byte	N15, Gn2
	.byte	W12
	.byte	W12
	.byte	FINE

	.align 2, 0
	.globl se_contest_place
se_contest_place: @ 0x088688F0
	.byte 0x03, 0x00, 0x04, 0xB2  @ trackCount, blockCount, priority, reverb
	.4byte voicegroup_rs_sfx_1  @ tone
	.4byte se_contest_place_1, se_contest_place_2, se_contest_place_3  @ parts
