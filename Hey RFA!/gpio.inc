/*
 * gpio.inc
 *
 */ 


; ==========================================
; GPIO initialization
;
; Here we're configuring the matrix communication pins.
; ==========================================

initialize_gpio:

	; Clearing the bits selected by our mask
	; while preserving all unselected bits.
	LDI R16, matrix_pin_mask
	IN R17, PORTB
	COM R16
	AND R16, R17
	OUT PORTB, R16

	; Preserving the state of DDRB and while setting
	; our desired pins as outputs.
	LDI R16, matrix_pin_mask
	IN R17, DDRB
	OR R16, R17
	OUT DDRB, R16

	RET

