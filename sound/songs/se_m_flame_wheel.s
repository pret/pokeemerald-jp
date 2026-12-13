.include "sound/MPlayDef.s"

	.section .rodata

se_m_flame_wheel_1: @ 0x0886AF40
	.byte	KEYSH, 0
	.byte	TEMPO, 75
	.byte	VOICE, 29
	.byte	BENDR, 12
	.byte	PAN, 64
	.byte	VOL, 22
	.byte	BEND, 64
	.byte	N30, Dn4, v127
	.byte	W01
	.byte	VOL, 49
	.byte	W01
	.byte	71
	.byte	W01
	.byte	95
	.byte	BEND, 72
	.byte	W01
	.byte	VOL, 110
	.byte	W02
	.byte	PAN, 69
	.byte	BEND, 80
	.byte	W01
	.byte	VOL, 95
	.byte	W02
	.byte	88
	.byte	PAN, 64
	.byte	BEND, 71
	.byte	W01
	.byte	VOL, 93
	.byte	W02
	.byte	110
	.byte	PAN, 59
	.byte	BEND, 64
	.byte	W02
	.byte	VOL, 86
	.byte	W01
	.byte	PAN, 64
	.byte	BEND, 55
	.byte	W01
	.byte	VOL, 63
	.byte	W02
	.byte	37
	.byte	BEND, 40
	.byte	W03
	.byte	VOL, 13
	.byte	BEND, 18
	.byte	W03
	.byte	W24
	.byte	FINE

se_m_flame_wheel_2: @ 0x0886AF8B
	.byte	KEYSH, 0
	.byte	VOICE, 27
	.byte	PAN, 64
	.byte	VOL, 22
	.byte	N30, Gn2, v032
	.byte	W01
	.byte	VOL, 49
	.byte	W01
	.byte	71
	.byte	W01
	.byte	95
	.byte	W01
	.byte	110
	.byte	W03
	.byte	95
	.byte	W02
	.byte	88
	.byte	W01
	.byte	93
	.byte	W02
	.byte	110
	.byte	W02
	.byte	86
	.byte	W02
	.byte	63
	.byte	W02
	.byte	37
	.byte	W03
	.byte	13
	.byte	W03
	.byte	W24
	.byte	FINE

	.align 2, 0
	.globl se_m_flame_wheel
se_m_flame_wheel: @ 0x0886AFB4
	.byte 0x02, 0x00, 0x04, 0xB2  @ trackCount, blockCount, priority, reverb
	.4byte voicegroup_rs_sfx_2  @ tone
	.4byte se_m_flame_wheel_1, se_m_flame_wheel_2  @ parts
