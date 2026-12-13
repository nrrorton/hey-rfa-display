/*
 * variables.inc
 *
 */ 


; ====================================
; Application state variables
; ====================================

.dseg

character_pending:
	.BYTE 1

button_stable_state:
	.BYTE 1

button_debounce_count:
	.BYTE 1

button_press_pending:
	.BYTE 1

melody_active:
	.BYTE 1

note_index:
	.BYTE 1

note_time_remaining:
	.BYTE 1

