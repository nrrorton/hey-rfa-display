/*
 * shift_register.inc
 *
 */ 

; ==========================================
; Shift byte
;
; Transmitting eight bits, MSB first.
; Latch pin is unaffected. 
; ==========================================

shift_byte:

	LDI R17, 8

shift_byte_loop:

	; R16 contains the bits we want to transfer.
	LSL R16

	BRCC data_low

	SBI PORTB, data_pin
	RJMP pulse_clock

data_low:
	CBI PORTB, data_pin

pulse_clock:
	SBI PORTB, clock_pin
	CBI PORTB, clock_pin


	DEC R17
	BRNE shift_byte_loop

	RET


; ==========================================
; Shift word
; Transmitting 16 bits, MSB first, then update the shift register ouputs.
; ==========================================

shift_word:

	MOV R16, R25
	CALL shift_byte

	MOV R16, R24
	CALL shift_byte

	SBI PORTB, latch_pin
	CBI PORTB, latch_pin

	RET

