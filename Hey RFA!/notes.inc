/*
 * notes.inc
 *
 */ 


; ====================================
; Our little victory tune melody data
; Each note consists of two bytes:
; byte 0 - Timer0 compare value
; byte 1 - duration in display refresh cycles
; ====================================


victory_melody:

C4:
	.DB 0x76, 0x0F

E4:
	.DB 0x5E, 0x0F

G4:
	.DB 0x4F, 0x0F

C5:
	.DB 0x3B, 0x0F

G5:
	.DB 0x27, 0x2D

