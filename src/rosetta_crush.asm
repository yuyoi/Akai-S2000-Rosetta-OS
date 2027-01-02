; CRUSH (0.50, the user 12-22: "Decimator, Bit Crush, usual sampler suspects"). Included by rosetta_hi.asm, run
; from rev_run when the FX preset's rev_tab byte is 2 (tools/fxbank.py crush()).
;
; The delay line records the voices' send, as for REVERSE. Every CSL new samples are copied out (the OS's
; sample-RAM DMA), their low bits masked off (BITS) and held at a lower rate (sample-and-hold: the decimator), and
; written to a 16K-word ring at the top of sample RAM. Voice REV_V0 loops that ring at the line's own rate (both run
; on the chip's clock, so it never drifts), cr_lat samples behind the line. dry_out keeps the voices' dry off
; while it plays: all you hear is crushed, cr_lat late (hw 12-22: main-loop gaps up to ~15 ms, so ~25 ms).
;   rev_tab: db 2, bits, rate (x 44.1 kHz / 256; 0 = every sample), 0
;   TIME 25-200 % scales the rate (200 % of 26 kHz = every sample), RATE 10-400 % the bits (100 = the preset's)
;   WET = how hard the notes hit it (the bits are steps of full scale)
; It uses REVERSE's voices and buffer bank, so it never runs together with it (rev_run picks one).
CSL       equ 256             ; samples per slice
CRING     equ 0x4000          ; ring, words (FE0000-FE3FFF; the chip's loop length is signed: < 8000h)
CR_BANK   equ 0xFE
CR_LVL    equ 0x7FFF          ; the ring voice's level: 16 bit at every sample = the dry's level (hw 12-22: 0x3200 was -8.4 dB)

crush_run:
        cmp byte [cs:rv_act], 0
        je .a
        call rev_stop
.a:     call rev_reserve
        call 0x2345:0x3294    ; ax = the line's write position
        mov [cs:rv_w], ax
        cmp byte [cs:cr_act], 0
        jne .lp
        inc byte [cs:cr_act]  ; start: slices from here on, the voice once cr_lat of them are in the ring
        and ax, ~(CSL - 1)
        mov [cs:rv_cap], ax
        mov [cs:cr_cap0], ax
.lp:    mov ax, [cs:rv_w]
        sub ax, [cs:rv_cap]
        cmp ax, CSL
        jb .v
        cmp ax, CRING / 2     ; far behind (a disk load held the main loop): start over
        jae cr_stop
        cmp ax, [cs:cr_lat]   ; (lab) the voice is past this slice's place already: it played old ring samples
        jbe .s
        inc word [cs:cr_late]
.s:     call cr_slice
        add word [cs:rv_cap], CSL
        jmp .lp
.v:     cmp byte [cs:dry_off], 0
        jne .r
        mov ax, [cs:rv_w]
        sub ax, [cs:cr_cap0]
        cmp ax, [cs:cr_lat]
        jae cr_voice
.r:     ret

; the ring voice starts cr_lat behind the line (16-sample steps: the chip's start address)
cr_voice:
        push ds
        push es
        push cs
        pop ds
        push cs
        pop es
        mov si, cr_tpl
        mov di, vs_hi
        mov cx, cr_tpe - cr_tpl
        rep movsb
        pop es
        pop ds
        mov ax, [cs:rv_w]
        sub ax, [cs:cr_lat]
        and ax, (CRING - 1) & ~15
        mov cl, 4
        shr ax, cl
        mov [cs:vs_off], ax
        neg ax
        add ax, CRING >> 4
        shl ax, cl
        mov [cs:vs_len], ax   ; to the ring's end (vstart adds vs_off), then round from its start (vs_loop)
        mov bl, REV_V0
        call vstart
        inc byte [cs:dry_off]
        ret

; far, from the OS's dry write (patches), si = the voice: ZF = 1 the stock gate says no dry; CRUSH plays: no dry either. It used to
; be zeroed a moment after the OS wrote it (from kfx_send): that let a sample of dry out every voice update = needles, hw 12-22.
; A DRY key (KEY FX) sends nothing into the effect, so its dry stays: up to 0.53 it was silent here (0.54)
dry_out:
        jnz .k
        xor ax, ax
.k:     cmp byte [cs:dry_off], 0
        je .o
        push bx
        mov bl, [si + 0x0B]       ; its key
        and bx, 0x7F
        cmp byte [cs:kfx + bx], 1
        pop bx
        je .o
        xor ax, ax
.o:     out 0x82, ax
        retf

cr_stop:
        mov byte [cs:cr_act], 0
        cmp byte [cs:dry_off], 0
        je .u
        mov byte [cs:dry_off], 0  ; the OS puts the dry back with its next voice update (~2 ms)
        mov bl, REV_V0
        call vfade
.u:     jmp rev_free

; line[rv_cap, +CSL) -> LABBUF, crushed + held, -> ring[rv_cap & (CRING - 1)]
cr_slice:
        mov ax, [cs:rv_cap]
        mov cx, CSL
        call dma_in
        push ds
        mov ax, LABBUF
        mov ds, ax
        xor si, si
        mov cx, CSL
        mov bx, [cs:cr_mask]
        mov dx, [cs:cr_ph]    ; dl = phase, dh = step (0 = every sample)
        or dh, dh
        jnz .d
.m:     and [si], bx          ; bits only
        add si, 2
        loop .m
        jmp .w
.d:     mov ax, [cs:cr_hold]
.dl:    add dl, dh            ; the phase wraps = a new sample; else the last one again
        jnc .h
        mov ax, [si]
        and ax, bx
.h:     mov [si], ax
        add si, 2
        loop .dl
        mov [cs:cr_hold], ax
        mov [cs:cr_ph], dl
.w:     pop ds
        mov bx, [cs:rv_cap]
        and bx, CRING - 1
        mov al, CR_BANK
        mov cx, CSL
        jmp dma_out           ; -> the ring

; rev_params for a CRUSH preset: bx = its line in rev_tab, es = MENU_SEG
cr_params:
        mov al, [cs:rev_tab + bx + 2]
        mov si, LO_ptime          ; TIME 25-200 % x the rate
        call cr_pct
        cmp ax, 255
        jb .c1
        xor ax, ax                ; past 255: every sample
.c1:    mov [cs:cr_ph + 1], al
        mov al, [cs:rev_tab + bx + 1]
        mov si, LO_prate          ; RATE 10-400 % x the bits, 1-16
        call cr_pct
        cmp ax, 16
        jbe .c2
        mov al, 16
.c2:    or al, al
        jnz .c3
        inc ax
.c3:    mov cl, 16
        sub cl, al
        mov ax, 0xFFFF
        shl ax, cl
        mov [cs:cr_mask], ax
        ret
cr_pct: xor ah, ah                ; ax = al x [es:si] / 100
        mul word [es:si]
        mov cx, 100
        div cx
        ret

cr_tpl:   db CR_BANK          ; vs_hi .. vs_lr for the ring voice
          dw 0, 0, CRING, 0x1000, CR_LVL, 0, 0x7D7E
cr_tpe:
cr_act:   db 0
dry_off:  db 0                ; the ring voice plays, so dry_out keeps the voices' dry off
cr_cap0:  dw 0
cr_mask:  dw 0xFFFF
cr_ph:    db 0, 0             ; phase, step
cr_hold:  dw 0
cr_lat:   dw 1088             ; samples behind the line (24.7 ms; lab: pokable)
cr_late:  dw 0                ; lab: slices written after the voice had passed their place
