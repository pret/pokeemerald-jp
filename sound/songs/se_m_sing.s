.include "sound/MPlayDef.s"

	.section .rodata

se_m_sing_1: @ 0x0886BD18
	.byte	KEYSH, 0
	.byte	TEMPO, 50
	.byte	VOICE, 73
	.byte	BENDR, 12
	.byte	LFOS, 40
	.byte	PAN, 64
	.byte	VOL, 95
	.byte	BEND, 64
	.byte	N44, Gn4, v112
	.byte	W15
	.byte	MOD, 7
	.byte	W06
	.byte	VOL, 83
	.byte	W06
	.byte	69
	.byte	W06
	.byte	50
	.byte	W06
	.byte	24
	.byte	W06
	.byte	MOD, 0
	.byte	W03
	.byte	VOL, 95
	.byte	N21, Fn5
	.byte	W12
	.byte	VOL, 86
	.byte	MOD, 7
	.byte	W03
	.byte	VOL, 75
	.byte	W03
	.byte	55
	.byte	W03
	.byte	26
	.byte	MOD, 0
	.byte	W03
	.byte	VOL, 95
	.byte	N21, Ds5
	.byte	W12
	.byte	VOL, 86
	.byte	MOD, 7
	.byte	W03
	.byte	VOL, 75
	.byte	W03
	.byte	55
	.byte	W03
	.byte	26
	.byte	MOD, 0
	.byte	W03
	.byte	VOL, 95
	.byte	N66, Gn4
	.byte	W24
	.byte	MOD, 7
	.byte	W18
	.byte	VOL, 83
	.byte	W06
	.byte	69
	.byte	W06
	.byte	50
	.byte	W06
	.byte	24
	.byte	W06
	.byte	MOD, 0
	.byte	W30
	.byte	FINE

se_m_sing_2: @ 0x0886BD76
	.byte	KEYSH, 0
	.byte	VOICE, 73
	.byte	LFOS, 40
	.byte	VOL, 95
	.byte	BEND, 73
	.byte	W12
	.byte	PAN, 76
	.byte	N44, Gn4, v060
	.byte	W15
	.byte	MOD, 7
	.byte	W06
	.byte	VOL, 83
	.byte	W06
	.byte	69
	.byte	W06
	.byte	50
	.byte	W03
	.byte	W03
	.byte	24
	.byte	W06
	.byte	MOD, 0
	.byte	W03
	.byte	VOL, 95
	.byte	PAN, 52
	.byte	N21, Fn5
	.byte	W12
	.byte	VOL, 86
	.byte	MOD, 7
	.byte	W03
	.byte	VOL, 75
	.byte	W03
	.byte	55
	.byte	W03
	.byte	26
	.byte	MOD, 0
	.byte	W03
	.byte	VOL, 95
	.byte	PAN, 76
	.byte	N21, Ds5
	.byte	W12
	.byte	VOL, 86
	.byte	MOD, 7
	.byte	W03
	.byte	VOL, 75
	.byte	W03
	.byte	55
	.byte	W03
	.byte	26
	.byte	MOD, 0
	.byte	W03
	.byte	VOL, 95
	.byte	PAN, 52
	.byte	N66, Gn4
	.byte	W24
	.byte	MOD, 7
	.byte	W12
	.byte	W06
	.byte	VOL, 83
	.byte	W06
	.byte	69
	.byte	W06
	.byte	50
	.byte	W06
	.byte	24
	.byte	W06
	.byte	MOD, 0
	.byte	W18
	.byte	FINE

se_m_sing_3: @ 0x0886BDD9
	.byte	KEYSH, 0
	.byte	VOICE, 73
	.byte	LFOS, 40
	.byte	VOL, 95
	.byte	BEND, 56
	.byte	W24
	.byte	PAN, 47
	.byte	N44, Gn4, v040
	.byte	W15
	.byte	MOD, 7
	.byte	W06
	.byte	VOL, 83
	.byte	W03
	.byte	W03
	.byte	69
	.byte	W06
	.byte	50
	.byte	W06
	.byte	24
	.byte	W06
	.byte	MOD, 0
	.byte	W03
	.byte	VOL, 95
	.byte	PAN, 81
	.byte	N21, Fn5
	.byte	W12
	.byte	VOL, 86
	.byte	MOD, 7
	.byte	W03
	.byte	VOL, 75
	.byte	W03
	.byte	55
	.byte	W03
	.byte	26
	.byte	MOD, 0
	.byte	W03
	.byte	VOL, 95
	.byte	PAN, 47
	.byte	N21, Ds5
	.byte	W12
	.byte	VOL, 86
	.byte	MOD, 7
	.byte	W03
	.byte	VOL, 75
	.byte	W03
	.byte	55
	.byte	W03
	.byte	26
	.byte	MOD, 0
	.byte	W03
	.byte	VOL, 95
	.byte	PAN, 81
	.byte	N66, Gn4
	.byte	W24
	.byte	MOD, 7
	.byte	W18
	.byte	VOL, 83
	.byte	W06
	.byte	69
	.byte	W06
	.byte	50
	.byte	W06
	.byte	24
	.byte	W06
	.byte	MOD, 0
	.byte	W06
	.byte	FINE

	.align 2, 0
	.globl se_m_sing
se_m_sing: @ 0x0886BE3C
	.byte 0x03, 0x00, 0x04, 0xB2  @ trackCount, blockCount, priority, reverb
	.4byte voicegroup_rs_sfx_2  @ tone
	.4byte se_m_sing_1, se_m_sing_2, se_m_sing_3  @ parts
