.include "sound/MPlayDef.s"

	.section .rodata

se_exp_max_1: @ 0x088698A8
	.byte	KEYSH, 0
	.byte	TEMPO, 75
	.byte	VOICE, 46
	.byte	VOL, 94
	.byte	BENDR, 2
	.byte	LFOS, 40
	.byte	PAN, 64
	.byte	BEND, 79
	.byte	N06, An5, v112
	.byte	W01
	.byte	N15, En6, v104
	.byte	W02
	.byte	W01
	.byte	MOD, 8
	.byte	W02
	.byte	W03
	.byte	W03
	.byte	W03
	.byte	W01
	.byte	0
	.byte	W02
	.byte	FINE

se_exp_max_2: @ 0x088698CB
	.byte	KEYSH, 0
	.byte	VOICE, 53
	.byte	BENDR, 2
	.byte	VOL, 43
	.byte	PAN, 64
	.byte	BEND, 79
	.byte	N06, An4, v108
	.byte	W01
	.byte	N12, Cs6, v104
	.byte	W02
	.byte	W03
	.byte	W03
	.byte	W03
	.byte	W03
	.byte	W03
	.byte	FINE

	.align 2, 0
	.globl se_exp_max
se_exp_max: @ 0x088698E8
	.byte 0x02, 0x00, 0x05, 0xB2  @ trackCount, blockCount, priority, reverb
	.4byte voicegroup_rs_sfx_2  @ tone
	.4byte se_exp_max_1, se_exp_max_2  @ parts
