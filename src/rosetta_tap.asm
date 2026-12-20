; The moving taps of CHORUS, FLANGER, JUNO, TAPE and the combos (0.37; was lfo_run in the menu code).
;
; Per slot: phase += inc * ticks; delay = center + depth * sin(phase) (8.8 fixed); whole part n and fraction f -> the
; even-delay tap and the odd-delay tap get g * (1-f) and g * f, so a tap only moves (by 2) while its gain is ~0.
; Three things made it click up to 0.36 (docs/crackle_hunt.md):
;  - a sample of the chip fell between the two gain writes of a pair (3.4 us apart, a sample is 22.7 us): one new gain, one
;    old. Now both gains and both lengths are written right after the chip's sample clock moved.
;  - it ran once per pass of the OS's wait loop (2-4 ms). Now it also gets a turn between the OS's small jobs in that loop
;    (0FE4:019C, 31 times a pass), so every 0.511 ms tick. Still main loop: nothing else talks to the chip meanwhile.
;  - the sine table has 256 steps, up to 2 samples apart at JUNO's depth. Now the values between them are filled in.
; Lab: CC 31 = 1-126 waits that many short steps after the sample clock (0 = none), 127 = written at once, no waiting, with the coarse steps;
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
        cmp cl, 1                   ; late (the OS was busy with notes)? Never catch up: that is one big jump, a click.
        jbe .one                    ; Carry on from here; the LFO is a little slower for a moment instead (0.38)
        mov cl, 1
.one:
        push ds
        mov ax, MENU_SEG
        mov ds, ax
        mov al, cl                  ; how far things may go this time: gains 1/32 a tick, delays 1 sample
        xor ah, ah
        mov [cs:tap_n], ax
        cmp al, 31
        jbe .s
        mov al, 31
.s:     shl ax, 10
        mov [cs:tap_step], ax
        cmp byte [LO_fxbusy], 0
        je .ns
        push cx
        call st_run
        pop cx
.ns:
        mov ch, [LO_nmods]
        mov si, LO_mslots
.sl:    or ch, ch
        jnz .go
        cmp byte [LO_fxpend], 1     ; fading out for the next effect: silent yet?
        jne .x
        xor ax, ax
        cmp [LO_fxbusy], al
        jne .x
        mov cl, [LO_nmods]
        xor ch, ch
        jcxz .sil
        mov si, LO_mslots
.q:     or ax, [si + M_GAIN]        ; (al = 0)
        add si, MSLOT
        loop .q
        or ax, ax
        jnz .x
.sil:   mov byte [LO_fxpend], 2
.x:     pop ds
        retf
.go:    push cx
        call slot_slew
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
        mov bl, ah                  ; (the depth is in 1/16 samples: 18 bits behind the point)
        shr bl, 2
        mov bh, dl
        shl bh, 6
        or bl, bh
        xor bh, bh
        sar dx, 2
        add bl, [si + M_CFRAC]      ; f = 1/256 sample
        adc dx, [si + M_CENTER]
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

; ---- TIME and FEEDBACK without clicks (0.37). Up to 0.36 every wheel step put all the taps somewhere else at full volume.

; ax on its way to bx, at most dx (>= 0) at a time
slew:   sub bx, ax
        cmp bx, dx
        jle .a
        mov bx, dx
.a:     neg dx
        cmp bx, dx
        jge .b
        mov bx, dx
.b:     neg dx
        add ax, bx
        ret

; one moving pair (ds:si): a near target = its center and depth glide there, 1/8 sample a tick (tape does that too); a far one =
; it fades out, jumps and fades in. Keeps cx.
slot_slew:
        mov ax, [si + M_GAIN]
        mov bx, [si + M_TCENTER]
        sub bx, [si + M_CENTER]
        cmp bx, 512
        jg .far
        cmp bx, -512
        jl .far
        or bl, bh
        or bl, [si + M_CFRAC]
        jnz .go
        cmp ax, [si + M_TGAIN]
        jne .go
        mov bx, [si + M_TDEPTH]
        cmp bx, [si + M_DEPTH]
        je .r
.go:    mov dx, [cs:tap_step]
        mov bx, [si + M_TGAIN]
        call slew
        mov [si + M_GAIN], ax
        mov dx, [cs:tap_n]          ; 0 or 1
        mov al, dl
        shl al, 5                   ; 32/256: a whole sample is 8 of them, so it always ends right on the target
        mov bx, [si + M_CENTER]
        cmp bx, [si + M_TCENTER]
        jl .up
        jg .down
        cmp byte [si + M_CFRAC], 0
        je .there
.down:  sub [si + M_CFRAC], al
        sbb word [si + M_CENTER], 0
        jmp .there
.up:    add [si + M_CFRAC], al
        adc word [si + M_CENTER], 0
.there: add dx, dx                  ; 2/16
        mov ax, [si + M_DEPTH]
        mov bx, [si + M_TDEPTH]
        call slew
        mov [si + M_DEPTH], ax
.r:     ret
.far:   mov dx, [cs:tap_step]
        xor bx, bx
        call slew
        mov [si + M_GAIN], ax
        or ax, ax
        jnz .r
        mov ax, [si + M_TCENTER]
        mov [si + M_CENTER], ax
        mov byte [si + M_CFRAC], 0
        mov ax, [si + M_TDEPTH]
        mov [si + M_DEPTH], ax
        ret

; every main-loop pass: the voices' send level goes to WET's new place 1/128 at a time, 122 a second (all the way in a second), by the OS
; tick, so a busy OS does not slow it down. The OS takes it to each voice in its ~15 ms round. Up to 0.37 it jumped there. Clobbers ax
wet_slew:
        push ds
        push cx
        xor ax, ax
        mov ds, ax
        mov cl, [0x73DA]
        shr cl, 4
        mov ch, cl
        sub cl, [cs:ws_last]
        mov [cs:ws_last], ch
        and cl, 15                  ; steps due
        mov ax, MENU_SEG
        mov ds, ax
        mov al, [LO_fxsendv + 1]    ; a negative byte: -level
        neg al
        mov ah, [LO_fxsendt]
        cmp al, ah
        je .r
        cmp byte [LO_wild], 0
        jne .set
        or cl, cl
        jz .r
        cmp cl, 3                   ; after a long wait it carries on, it does not catch up
        jbe .s
        mov cl, 3
.s:     cmp al, ah
        je .w
        jb .up
        dec al
        jmp .n
.up:    inc al
.n:     dec cl
        jnz .s
        jmp .w
.set:   mov al, ah
.w:     neg al
        mov [LO_fxsendv + 1], al
.r:     pop cx
        pop ds
        ret
ws_last: db 0

; The still taps: a list of where each one is and where it should be.
ST_LIST   equ st_list
S_FN      equ 0
S_ROUTE   equ 1
S_GAIN    equ 2
S_TGAIN   equ 4
S_DLY     equ 6
S_TDLY    equ 8
STAP      equ 10
ST_MOVERS equ 8                   ; this many on their way at once, the rest play on: a reverb has 30

; far; al = 1: the taps are the ones in the list, 0: a new effect
st_begin:
        mov word [cs:st_at], ST_LIST
        or al, al
        jnz .r
        mov word [cs:st_end], ST_LIST
.r:     retf

; far; the next tap: al = fn, bx = gain word (route in its low 2 bits), cx = delay. Keeps all registers.
st_set: pusha
        push ds
        push cs
        pop ds
        mov si, [st_at]
        mov dl, bl
        and dl, 3
        and bl, 0xFC
        mov [si + S_TGAIN], bx
        mov [si + S_TDLY], cx
        cmp si, [st_end]
        jb .r
        add word [st_end], STAP     ; new: it is silent already (fx_apply), so it goes to its place and fades in
        mov [si + S_FN], al
        mov [si + S_ROUTE], dl
        mov [si + S_DLY], cx
        xor ax, ax
        push ds
        mov dx, MENU_SEG
        mov ds, dx
        cmp byte [LO_wild], 0       ; WILD: no manners
        pop ds
        je .f
        mov ax, bx
.f:     mov [si + S_GAIN], ax
        call st_len
        call st_vol
.r:     add word [st_at], STAP
        pop ds
        popa
        retf

; far; every tap stays where it is and goes silent. Clobbers ax, cx, si
tap_fade:
        mov si, ST_LIST
.s:     cmp si, [cs:st_end]
        jae .m
        mov word [cs:si + S_TGAIN], 0
        mov ax, [cs:si + S_DLY]
        mov [cs:si + S_TDLY], ax
        add si, STAP
        jmp .s
.m:     push ds
        mov ax, MENU_SEG
        mov ds, ax
        mov si, LO_mslots
        mov cx, 4
.p:     mov word [si + M_TGAIN], 0
        mov ax, [si + M_CENTER]
        mov [si + M_TCENTER], ax
        mov ax, [si + M_DEPTH]
        mov [si + M_TDEPTH], ax
        add si, MSLOT
        loop .p
        pop ds
        retf

; cs:si -> the chip. Clobbers ax
st_len: call st_sel
        mov ax, 2
        sub ax, [cs:si + S_DLY]
        out 0x84, ax
        ret
st_vol: call st_sel
        mov ax, [cs:si + S_GAIN]
        or al, [cs:si + S_ROUTE]
        out 0x82, ax
        ret
st_sel: mov al, [cs:si + S_FN]
        mov ah, 0x0A
        out 0x80, ax
        ret

; every tick while LO_fxbusy (ds = MENU_SEG): clobbers all but ds
st_run: mov si, ST_LIST
        mov cx, ST_MOVERS
        xor di, di                  ; somebody isn't there yet
.l:     cmp si, [cs:st_end]
        jae .end
        mov bx, [cs:si + S_TGAIN]
        mov bp, [cs:si + S_TDLY]
        sub bp, [cs:si + S_DLY]     ; 0 = it is in the right place
        jz .g
        xor bx, bx                  ; it isn't: fade out first
.g:     mov ax, [cs:si + S_GAIN]
        cmp ax, bx
        jne .mv
        or bp, bp
        jz .nx
.mv:    inc di
        jcxz .nx
        dec cx
        mov dx, [cs:tap_step]
        call slew
        mov [cs:si + S_GAIN], ax
        push ax
        call st_vol
        pop ax
        or ax, ax
        jnz .nx
        or bp, bp
        jz .nx
        mov ax, [cs:si + S_TDLY]
        mov [cs:si + S_DLY], ax
        call st_len
.nx:    add si, STAP
        jmp .l
.end:   or di, di
        jnz .r
        mov byte [LO_fxbusy], 0
.r:     ret

tap_acc: db 0                 ; ticks not used yet
tap_n:   dw 0
tap_len: dw 0
tap_step: dw 0
st_at:   dw ST_LIST
st_end:  dw ST_LIST
