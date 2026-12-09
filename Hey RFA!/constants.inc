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
.EQU timer_1_compare_value = 23437
.EQU timer_1_config = (1<<WGM12)|(1<<CS12)|(1<<CS10)


; ======================================
; Button configuration
; ======================================
.EQU button_pin = 2
.EQU button_debounce_threshold = 3 