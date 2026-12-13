.include "sound/MPlayDef.s"

	.section .rodata

se_m_icy_wind_1: @ 0x0886AC2C
	.byte	KEYSH, 0
	.byte	TEMPO, 75
	.byte	VOICE, 3
	.byte	VOL, 100
	.byte	PAN, 64
	.byte	N01, Ds4, v112
	.byte	W04
	.byte	PAN, 70
	.byte	N01, Bn4, v040
	.byte	W04
	.byte	PAN, 59
	.byte	N01, Ds4, v112
	.byte	W01
	.byte	PAN, 64
	.byte	N01, Bn4
	.byte	W15
	.byte	FINE

se_m_icy_wind_2: @ 0x0886AC4C
	.byte	KEYSH, 0
	.byte	VOICE, 5
	.byte	VOL, 100
	.byte	PAN, 64
	.byte	N01, Dn4, v040
	.byte	W04
	.byte	Bn3
	.byte	W02
	.byte	PAN, 57
	.byte	W02
	.byte	73
	.byte	W01
	.byte	N01, Dn4
	.byte	W01
	.byte	PAN, 57
	.byte	W14
	.byte	FINE

	.align 2, 0
	.globl se_m_icy_wind
se_m_icy_wind: @ 0x0886AC68
	.byte 0x02, 0x00, 0x04, 0xB2  @ trackCount, blockCount, priority, reverb
	.4byte voicegroup_rs_sfx_2  @ tone
	.4byte se_m_icy_wind_1, se_m_icy_wind_2  @ parts
