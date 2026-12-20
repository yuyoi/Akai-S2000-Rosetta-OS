; LFO slot record (the menu code's mslots): a scaled copy of the preset's, the phase runs in place. src/rosetta_fx.asm fills
; it, src/rosetta_tap.asm moves it.
M_FNE     equ 0               ; tap for the even delay
M_FNO     equ 1               ; ... and the odd one
M_ROUTE   equ 2
M_GAIN    equ 3
M_CENTER  equ 5
M_DEPTH   equ 7               ; 1/16 samples (0.38)
M_INC     equ 9
M_PHASE   equ 11
M_TGAIN   equ 13              ; where gain, center and depth are on their way to (slot_slew)
M_TCENTER equ 15
M_TDEPTH  equ 17
M_CFRAC   equ 19              ; center's 1/256 samples, while it glides
MSLOT     equ 20
