.ORIG x3000

; your code here
GETP
AND R5, R5, #0
ADD R5, R5, #0
ADD R1, R1, #-1
BRnzp LOOP

LOOP
GETB
ADD R3, R3, #0
BRz AFTER_LOOP
ADD R0, R0, #1
ADD R5, R5, #1
BRnzp LOOP

AFTER_LOOP


REG ; Do not remove
HALT

; your code here

.END