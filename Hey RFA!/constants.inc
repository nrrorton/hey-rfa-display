/*
 * constants.inc
 *
 */
 
 ; ======================================
 ; Hardware configuration
 ; ======================================
.EQU data_pin = 3
.EQU latch_pin = 4
.EQU clock_pin = 5

.EQU matrix_pin_mask = (1<<data_pin)|(1<<latch_pin)|(1<<clock_pin) 


; ======================================
; Character configuration
; ======================================
.EQU bytes_per_character = 8
.EQU character_count = 8


; ======================================
; Timer configuration
; ======================================
; Display timer
.EQU timer_1_compare_value = 23437
.EQU timer_1_config = (1<<WGM12)|(1<<CS12)|(1<<CS10)

; Buzzer timer
.EQU timer_0_mode = (1<<COM0A0)|(1<<WGM01)
.EQU timer_0_config = (1<<CS02)


; ======================================
; Button configuration
; ======================================
.EQU button_pin = 2
.EQU button_debounce_threshold = 3


 ; ======================================
 ; Buzzer configuration
 ; ======================================
 .EQU buzzer_pin = 6
 .EQU melody_note_count = 5
 
 ; A4 = 440 Hz
 ; 62,500/880 (440*2 Squarewave) = approx 71 ticks between compare values.
 ; .EQU buzzer_test_compare_value = 70

 