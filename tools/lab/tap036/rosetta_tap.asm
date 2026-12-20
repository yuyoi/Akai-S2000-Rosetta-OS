; A frozen copy for tools/lab/taplive.py: src/rosetta_tap.asm as it fits a running 0.36C (no TIME glide; that needs new menu code).
; The moving taps of CHORUS, FLANGER, JUNO, TAPE and the combos (0.37; was lfo_run in the menu code).
;
; Per slot: phase += inc * ticks; delay = center + depth * sin(phase) (8.8 fixed); whole part n and fraction f -> the
; even-delay tap and the odd-delay tap get g * (1-f) and g * f, so a tap only moves (by 2) while its gain is ~0.
; Three things made it click up to 0.36 (docs/crackle_hunt.md):
;  - a sample of the chip fell between the two gain writes of a pair (3.4 us apart, a sample is 22.7 us): one new gain, one
;    old. Now both are written right after the chip's sample clock moved.
;  - it ran once per pass of the OS's wait loop (2-4 ms). Now it also gets a turn between the OS's small jobs in that loop
;    (0FE4:019C, 31 times a pass), so every 0.511 ms tick. Still main loop: nothing else talks to the chip meanwhile.
;  - the sine table has 256 steps, up to 2 samples apart at JUNO's depth. Now the values between them are filled in.
; Lab: CC 31 = 1-126 waits that many short steps after the sample clock (0 = none), 127 = written like 0.36 was, steps and all;
; CC 30 = n: at least n ticks between two moves (0 = every tick).
%include "rosetta_tapdefs.inc"

; far; cl = ticks since the last call (0 = write them where they are); DS = 0 not needed; clobbers all but ds / es
tap_run:
        or cl, cl
        jz .now
        add cl, [cs:tap_acc]
        jnc .a
        mov cl, 255
.a:     cmp cl, [cs:par + 10]
        jae .now
        mov [cs:tap_acc], cl
        retf
.now:   mov byte [cs:tap_acc], 0
        push ds
        mov ax, MENU_SEG
        mov ds, ax
        mov ch, [LO_nmods]
        mov si, LO_mslots
.sl:    or ch, ch
        jnz .go
        pop ds
        retf
.go:    push cx
        mov al, cl
        xor ah, ah
        mul word [si + M_INC]
        add ax, [si + M_PHASE]
        mov [si + M_PHASE], ax
        mov cl, al                  ; the way from this step of the table to the next, 1/256
        mov bl, ah
        xor bh, bh
        add bx, bx
        mov ax, [cs:sintab + bx]    ; Q14
        cmp byte [cs:par + 11], 127
        je .sin
        mov bp, ax
        add bx, 2
        and bx, 0x1FF
        mov ax, [cs:sintab + bx]
        sub ax, bp
        xor ch, ch
        imul cx                     ; at most +-402 * 255
        mov al, ah
        mov ah, dl
        add ax, bp
.sin:   imul word [si + M_DEPTH]    ; dx:ax = sin (Q14) * depth (samples)
        mov bx, ax
        shr bx, 6
        and bx, 0xFF                ; f = 1/256 sample
        shl dx, 2
        shr ax, 14
        or dx, ax
        add dx, [si + M_CENTER]
        mov cx, dx                  ; n
        mov ax, 256
        sub ax, bx
        imul word [si + M_GAIN]
        mov al, ah
        mov ah, dl
        and al, 0xFC
        or al, [si + M_ROUTE]
        mov di, ax                  ; gain word at delay n
        mov ax, bx
        imul word [si + M_GAIN]
        mov al, ah
        mov ah, dl
        and al, 0xFC
        or al, [si + M_ROUTE]
        mov bp, ax                  ; gain word at delay n + 1
        mov dx, [si + M_FNE]        ; dl = the even tap, dh = the odd one
        test cl, 1
        jz .even
        xchg dl, dh                 ; n odd: the odd tap takes delay n
.even:  mov ax, 2                   ; lengths = 2 - delay
        sub ax, cx
        mov [cs:tap_len], ax
        mov cl, [cs:par + 11]
        cmp cl, 127
        jne .sync
        call .four                  ; like 0.36
        jmp .done
.sync:  pushf
        cli
        mov ch, 40                  ; at most 40 looks (the emulator's clock can stand still)
        call tap_pos
        mov bh, ah
.e:     call tap_pos
        xor ah, bh
        and ah, 0xF0
        jnz .edge
        dec ch
        jnz .e
.edge:  or cl, cl
        jz .wr
.w:     dec cl
        jnz .w
.wr:    call .four
        popf
.done:  pop cx
        add si, MSLOT
        dec ch
        jmp .sl
; both taps, length and gain, as close together as it goes (one select, then its two values, as the stock OS does it)
.four:  mov al, dl
        mov ah, 0x0A
        out 0x80, ax
        mov ax, [cs:tap_len]
        out 0x84, ax
        mov ax, di
        out 0x82, ax
        mov al, dh
        mov ah, 0x0A
        out 0x80, ax
        mov ax, [cs:tap_len]
        dec ax
        out 0x84, ax
        mov ax, bp
        out 0x82, ax
        ret

; the delay line's write position (reg A fn 0) moves once per sample; its low 4 bits -> ah bits 7-4
tap_pos: mov ax, 0x0A00
        out 0x80, ax
        in ax, 0x82
        ret

tap_acc: db 0                 ; ticks not used yet
tap_len: dw 0
