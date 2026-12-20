; LFO slot record (the menu code's mslots): a scaled copy of the preset's, the phase runs in place. src/rosetta_fx.asm fills
; it, src/rosetta_tap.asm moves it.
M_FNE     equ 0               ; tap for the even delay
M_FNO     equ 1               ; ... and the odd one
M_ROUTE   equ 2
M_GAIN    equ 3
M_CENTER  equ 5
M_DEPTH   equ 7
M_INC     equ 9
M_PHASE   equ 11
MSLOT     equ 16
