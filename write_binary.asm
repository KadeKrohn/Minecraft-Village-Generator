.ORIG x3000

GETP
REG 
LD R4, LOOP_COUNT
LD R6, NUMBER_TO_CONVERT

LOOP
AND R5, R6, #1
BRz EVEN 
AND R3, R3, #0        ; R3 = 0
ADD R3, R3, #1        ; R3 = 2
SETB
BRnzp AFTER_WRITE   ; skip even case

EVEN
AND R3, R3, #0
SETB

AFTER_WRITE
ADD R2, R2, #1
JSR SHIFT_RIGHT
ADD R4, R4, #-1
BRp LOOP

HALT

SHIFT_RIGHT
    AND R3, R3, #0      ; clear R3
    ADD R3, R3, R6      ; copy R6 into R3
    AND R6, R6, #0      ; clear R6
    ADD R6, R6, R3
    ; Now R6 = original, R3 = copy

    ; divide by 2 = arithmetic shift right
    ; repeatedly: R6 = R6 / 2
    ; method: multiply counter by 2 until >= original
    ; instead: just do loop
    AND R3, R3, #0
SR_LOOP
    ADD R6, R6, #-2
    BRn SR_DONE
    ADD R3, R3, #1
    BRnzp SR_LOOP
SR_DONE
    ADD R6, R3, #0
    RET


; your code here
NUMBER_TO_CONVERT .FILL #237
LOOP_COUNT .FILL #16
.END