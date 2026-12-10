;
; Hey RFA!.asm
; Author : nrror
;

.include "constants.inc"
.include "variables.inc"

.cseg

; Reset vector
.org 0x0000
RJMP reset_handler

; Timer1 interrupt vector
.org OC1Aaddr
RJMP timer_1_compare_isr

; Reserve space for the interrupt vector table
.org 0x0034

reset_handler:
	
	CLI

	; Initializing the stack pointer
	; C equivalent: SP = RAMEND;
	LDI R16, HIGH(RAMEND)
	OUT SPH, R16
	LDI R16, LOW(RAMEND)
	OUT SPL, R16
	
	CALL initialize_gpio
	CALL initialize_button
	CALL initialize_buzzer

	CALL display_clear

	LDI R20, 0

	LDI R16, 0
	STS character_pending, R16

	CALL initialize_timer1


	CALL stop_buzzer
	CALL initialize_melody


	; Set global interrupt enable.
	SEI

	




main_loop:


	; Calculating character's byte offset.
	; offset = character_index * 8
	MOV R21, R20
	LSL R21
	LSL R21
	LSL R21

	; Converting the character table's word
	; address into a byte address by multiplying by 2.
	LDI ZH, HIGH(characters<<1)
	LDI ZL, LOW(characters<<1)

	LDI R22, 0

	ADD ZL, R21
	ADC ZH, R22

	CALL display_refresh
	CALL update_melody

	; Button event processing
	CALL update_button
	LDS R16, button_press_pending

	CPI R16, 0

	; If there isn't a pending button event
	; skip to processing character even.
	BREQ process_character_event

	; Clear the flag
	LDI R17, 0
	STS button_press_pending, R17

	CALL start_melody

process_character_event:

	; Critical Section
	CLI

	LDS R16, character_pending
	LDI R17, 0
	STS character_pending, R17

	SEI

	; Processing the character event
	CPI R16, 0
	BREQ main_loop

	CALL advance_character

	RJMP main_loop


; Included files

.include "gpio.inc"
.include "shift_register.inc"
.include "display.inc"
.include "characters.inc"
.include "message.inc"
.include "timer.inc"
.include "button.inc"
.include "buzzer.inc"
.include "notes.inc"
.include "melody.inc"

; End of main.asm
; Took far too long to realize I need a newline
; at the end of the file....