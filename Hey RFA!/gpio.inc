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

	; C equivalent: PORTB &= ~matrix_pin_mask;
	LDI R16, matrix_pin_mask
	IN R17, PORTB
	COM R16
	AND R16, R17
	OUT PORTB, R16

	; C equivalent: DDRB |= matrix_pin_mask;
	LDI R16, matrix_pin_mask
	IN R17, DDRB
	OR R16, R17
	OUT DDRB, R16

	RET

