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
