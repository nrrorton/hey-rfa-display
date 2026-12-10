/*
 * buzzer.inc
 *
 */ 


; Handling passive buzzer config, tone generation,
; and nonblocking melody playback.


; ================================================
; Initialize buzzer GPIO and Timer0
; ================================================

initialize_buzzer:

	; Initial low output for buzzer_pin
	CBI PORTD, buzzer_pin

	; PD6 set as output
	SBI DDRD, buzzer_pin

	; Stop the timer
	LDI R16, 0
	OUT TCCR0B, R16

	; Configure CTC mode
	LDI R16, timer_0_mode
	OUT TCCR0A, R16

	LDI R16, 0
	OUT TCNT0, R16

	; Set our compare value to achieve 440 Hz
	LDI R16, buzzer_test_compare_value
	OUT OCR0A, R16


	RET


; =================================================
; Start buzzer tone
; =================================================

start_buzzer:

	; Reconnect OC0A and configure CTC mode.
	LDI R16, timer_0_mode
	OUT TCCR0A, R16

	LDI R16, 0
	OUT TCNT0, R16

	LDI R16, timer_0_config
	OUT TCCR0B, R16

	RET


; =================================================
; Stop buzzer tone
; =================================================

stop_buzzer:

	LDI R16, 0
	OUT TCCR0B, R16

	; Disconnect OC0A while maintaining CTC mode.
	LDI R16, (1<<WGM01)
	OUT TCCR0A, R16

	; Driving PD6 low
	CBI PORTD, buzzer_pin

	RET


; =================================================
; Setting buzzer frequency
; =================================================

set_buzzer_frequency:

	; We're passing in a supplied compare value through R16
	; and writing to OCR0A.
	OUT OCR0A, R16

	RET

