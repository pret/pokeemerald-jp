.include "sound/MPlayDef.s"

	.section .rodata

se_repel_1: @ 0x08868D94
	.byte	KEYSH, 0
	.byte	TEMPO, 110
	.byte	VOICE, 123
	.byte	VOL, 90
	.byte	N03, Cn4, v084
	.byte	W03
	.byte	VOL, 62
	.byte	N32, Gs4
	.byte	W03
	.byte	VOL, 68
	.byte	W03
	.byte	72
	.byte	W03
	.byte	78
	.byte	W03
	.byte	85
	.byte	W03
	.byte	90
	.byte	W06
	.byte	W06
	.byte	W06
	.byte	FINE

	.align 2, 0
	.globl se_repel
se_repel: @ 0x08868DB4
	.byte 0x01, 0x00, 0x04, 0xB2  @ trackCount, blockCount, priority, reverb
	.4byte voicegroup_rs_sfx_1  @ tone
	.4byte se_repel_1  @ parts
