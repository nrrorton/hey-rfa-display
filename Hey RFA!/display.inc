/*
 * display.inc
 *
*/ 

; ================================================
; Display clear
; Simply turning off all LEDs. Rows are active
; HIGH and col are active LOW.
; ================================================


display_clear:

	; R25 represents row selection byte.
	; R24 is for the col. 
	LDI R25, 0x00
	LDI R24, 0xFF

	CALL shift_word

	RET

; =================================================
; Display row
; Purpose is to display a pixel pattern on a row.
; 1 will indicate illuminated.
; =================================================

display_row:

	COM R24
	CALL shift_word

	RET


; =================================================
; Row illumination delay
; Delaying execution for roughly 1 ms
; =================================================

display_delay:

	LDI R18, 21

display_delay_outer:

	LDI R19, 250

display_delay_inner:

	DEC R19
	BRNE display_delay_inner             ; 250 iterations per inner loop

	DEC R18
	BRNE display_delay_outer             ; 21 iterations per outer

	RET


; =================================================
; Display refresh
; Performing one complete eight row scan
; of a character bitmap
; =================================================

display_refresh:

	LDI R25, 0x01

display_refresh_loop:

	LPM R24, Z+

	CALL display_row
	CALL display_delay

	LSL R25
	BRNE display_refresh_loop

	RET
