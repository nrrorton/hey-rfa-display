/*
 * timer.inc
 *
 */ 

; =================================================
; Initializing our timer using 16-bit Timer1
; =================================================

initialize_timer1:

	; Stopping Timer1 and clearing configuration
	LDI R16, 0
	STS TCCR1B, R16
	STS TCCR1A, R16
	STS TCNT1H, R16
	STS TCNT1L, R16

	; OCR1A holds our compare threshold. We'll compare
	; this value (23,437) with the current timer. Once there, 
	; our interrupt will trigger.
	LDI R16, HIGH(timer_1_compare_value)
	STS OCR1AH, R16
	LDI R16, LOW(timer_1_compare_value)
	STS OCR1AL, R16

	; Clearing any pending Timer1 compare match flag
	LDI R16, (1<<OCF1A)
	OUT TIFR1, R16

	; Enable OCIE1A timer events to request interrupt.
	LDI R16, (1<<OCIE1A)
	STS TIMSK1, R16

	; This selects CTC mode and starts Timer1 with
	; prescaler = 1024.
	LDI R16, timer_1_config
	STS TCCR1B, R16

	RET


; =================================================
; Timer1 Compare Interrupt Service Routine
; Purpose here is to notify main that a character
; advancement event is pending.
; =================================================

timer_1_compare_isr:

	; Need to safely preserve the state of R16
	PUSH R16

	LDI R16, 1
	STS character_pending, R16

	POP R16

	RETI

