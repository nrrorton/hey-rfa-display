/*
 * button.inc
 *
 */ 


; File serves to handle GPIO config, input handling,
; debouncing, and detecting when pressed.


; ======================================
; Initialize button GPIO
; ======================================

initialize_button:

	; Settings PD2 as an input
	CBI DDRD, button_pin

	; Enabling pull up resistor
	SBI PORTD, button_pin

	LDI R16, 0
	STS button_stable_state, R16
	STS button_debounce_count, R16
	STS button_press_pending, R16
	

	RET


; ======================================
; Read button state
; Converting the acive-LOW representation
; into an active-HIGH representation.
; ======================================

read_button:

	LDI R16, 0

	; Skip next instruction if bit in I/O register is set.
	; Button released means PIND = 1 and we return R16 = 0.
	SBIS PIND, button_pin
	LDI R16, 1

	RET


; ======================================
; Update debounced button state
; ======================================

update_button:

	CALL read_button

	
	LDS R17, button_stable_state

	; Comparing stable state with raw state 
	; returned by read_button
	CP R16, R17

	BRNE button_state_changed

	; Reset the debounce counter if not
	LDI R18, 0
	STS button_debounce_count, R18

	RET


button_state_changed:

	; Debounce counter
	LDS R18, button_debounce_count
	INC R18

	STS button_debounce_count, R18

	; Compare the count against the threshold (3).
	CPI R18, button_debounce_threshold

	BRLO button_update_done

	STS button_stable_state, R16

	; Resetting the debounce counter
	LDI R18, 0
	STS button_debounce_count, R18

	; Generating a button press event
	; R16 represents raw state.
	CPI R16, 0

	; If it's not pressed, we move on without setting event.
	; At this point, it's a validated release.
	BREQ button_update_done

	; If it is, set button_press_pending flag.
	STS button_press_pending, R16


button_update_done:

	RET

