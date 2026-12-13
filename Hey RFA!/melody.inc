/*
 * melody.inc
 *
 */ 


; ====================================
; Initializing melody playback state
; ====================================

initialize_melody:

	; Setting our SRAM variables to 0
	LDI R16, 0
	STS melody_active, R16
	STS note_index, R16
	STS note_time_remaining, R16

	RET


; ====================================
; Loading the current note
; ====================================

load_note:

	; Stopping Timer0 before updating compare value.
	; Calling at the beginning because stop_buzzer modifies R16.
	CALL stop_buzzer

	LDS R16, note_index

	; Calculating the byte offset (index * 2)
	LSL R16

	; Placing the melody base address into Z. The same way
	; I had to convert the characters word address to byte
	; in main, need to do that here. 
	LDI ZH, HIGH(victory_melody<<1)
	LDI ZL, LOW(victory_melody<<1)

	; I'm adding the offset to the 16 bit Z pointer
	; calling for addition of the low byte and ADC of high.
	LDI R17, 0
	ADD ZL, R16
	ADC ZH, R17

	LPM R16, Z+
	LPM R17, Z

	; Storing note duration in SRAM. R17 will be modified elsewhere.
	STS note_time_remaining, R17

	; Routine written specifically to accept OCR0A compare value.
	CALL set_buzzer_frequency

	CALL start_buzzer

	RET


; ====================================
; Start playback
; Choosing to ignore additional requests
; during playback.
; ====================================

start_melody:

	; Checking if melody active.
	LDS R16, melody_active
	CPI R16, 0

	; If active, branche to start melody done.
	BRNE start_melody_done

	; If not, reset note index and set melody active to 1 below.
	LDI R17, 0
	STS note_index, R17

	LDI R16, 1
	STS melody_active, R16

	CALL load_note


start_melody_done:

	RET



; ====================================
; Updating playback
; ====================================

update_melody:

	; Checking if playback is active. If not,
	; branch to update_melody_done.
	LDS R16, melody_active
	CPI R16, 0

	BREQ update_melody_done

	; Decrementing the remaining note duration.
	LDS R16, note_time_remaining
	DEC R16
	STS note_time_remaining, R16

	; If duration remaining is zero, don't branch
	; and instead, change note below.
	BRNE update_melody_done

	; Incrementing note index.
	LDS R16, note_index
	INC R16
	STS note_index, R16

	; Compare the index against note count (5).
	; If it's still valid, branch.
	CPI R16, melody_note_count
	BRLO update_melody_next_note

	CALL stop_buzzer

	LDI R16, 0
	STS melody_active, R16

	RJMP update_melody_done


update_melody_next_note:

	CALL load_note

update_melody_done:

	RET

