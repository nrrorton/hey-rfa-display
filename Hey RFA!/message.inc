/*
 * message.inc
 *
 */ 


 ; =================================================
 ; Responsible for advancing to the next character.
 ; =================================================

 advance_character:

	INC R20

	; Return if the incremented character index
	; is still within the valid range (0-7)
	CPI R20, character_count
	BRLO advance_character_done

	LDI R20, 0

advance_character_done:
	
	RET


