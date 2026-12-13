.include "sound/MPlayDef.s"

	.section .rodata

se_ledge_1: @ 0x08868554
	.byte	KEYSH, 0
	.byte	TEMPO, 60
	.byte	VOICE, 85
	.byte	VOL, 100
	.byte	BEND, 58
	.byte	N02, Ds2, v080
	.byte	W02
	.byte	VOICE, 86
	.byte	N06, Gn3, v127
	.byte	W01
	.byte	W03
	.byte	W03
	.byte	FINE

	.align 2, 0
	.globl se_ledge
se_ledge: @ 0x0886856C
	.byte 0x01, 0x00, 0x04, 0xB2  @ trackCount, blockCount, priority, reverb
	.4byte voicegroup_rs_sfx_1  @ tone
	.4byte se_ledge_1  @ parts
