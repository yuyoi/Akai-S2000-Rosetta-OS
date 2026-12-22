; The effect's settings for the phone (0.37): INQUIRY with CDB byte 1 = 12h, byte 2 = 4, byte 3 = an effect's number N.
; Far, from the panel code (DS = ES = 0), keeps all registers. Only reads. 36 bytes at 0:81CA:
;   0 'F'   1 effect on now   2 how many there are   3 WET 0-99   4 FB   5 its limit (0 = this effect has none)   6 IN 0-99
;   7 WILD   8-9 TIME 25-200   10-11 RATE 10-400   12-21 CC 20-29 as they came in (0-127)
;   22 N   23-30 its name   31 its FB limit   32 = 1: one of the REVERSE effects   33-35 0
; Setting them = MIDI CC 102-108 and 20-29, through the mailbox.
fx_page:
        pusha
        push ds
        cld
        mov di, 0x81CA
        mov dl, [0x820F]
        mov ax, MENU_SEG
        mov ds, ax
        mov al, 'F'
        stosb
        mov al, [LO_fxon]
        stosb
        call .rec
        mov al, NPRESETS
        stosb
        mov al, [LO_pwet]
        stosb
        mov al, [LO_pfb]
        stosb
        mov al, [cs:si + 8]
        stosb
        mov al, [LO_iwet]
        stosb
        mov al, [LO_wild]
        stosb
        mov ax, [LO_ptime]
        stosw
        mov ax, [LO_prate]
        stosw
        push cs
        pop ds
        mov si, par
        mov cx, 10
        rep movsb
        mov al, dl
        cmp al, NPRESETS
        jb .n
        xor al, al
.n:     stosb
        call .rec
        mov cl, 9                 ; name, limit
        rep movsb
        shl bx, 1
        mov al, [rev_tab + bx]
        and al, 1                 ; 1 = a REVERSE type (2 = CRUSH: plain knobs)
        stosb
        xor ax, ax
        stosw
        stosb
        pop ds
        popa
        retf
.rec:   mov bl, al                ; al = effect -> si = its record here, bx = 2 * al
        xor bh, bh
        shl bx, 1
        mov si, [cs:preset_ptrs + bx]
        sub si, LOREL
        ret
