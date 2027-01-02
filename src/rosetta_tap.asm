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
; Lab, only as pokes since 0.54 (they were CC 31 and 30): par + 11 = 1-126 waits that many short steps after the sample
; clock (0 = none); par + 10 = n: at least n ticks between two moves (0 = every tick).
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
        mov al, cl                  ; how far things may go this time: gains 1/128 a tick (0.46; 1/32 before, and a swap of effects clicked), delays 1 sample
        xor ah, ah
        mov [cs:tap_n], ax
        shl ax, 8
        mov [cs:tap_step], ax
        cmp byte [LO_sndon], 2      ; an effect goes on or off: its send too takes one small step every tick (0.48)
        jne .nw
        call wet_slew
.nw:    cmp byte [LO_fxbusy], 0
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
        call hsinf                ; Q14
        mov bp, ax
        add bx, 2
        and bx, 0x1FF
        call hsinf
        sub ax, bp
        xor ch, ch
        imul cx                     ; at most +-402 * 255
        mov al, ah
        mov ah, dl
        add ax, bp
        imul word [si + M_DEPTH]    ; dx:ax = sin (Q14) * depth (samples)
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
        mov dx, [si + M_FNE]        ; dl = the even tap, dh = the odd one
        test cl, 1
        jz .even
        xchg dl, dh                 ; n odd: the odd tap takes delay n
.even:  mov bp, [si + M_GAIN]
        mov al, [si + M_ROUTE]
        call pair_out
        pop cx
        add si, MSLOT
        dec ch
        jmp .sl

; two taps = one delay between two samples: tap dl at cx with bp * (1 - f), tap dh at cx + 1 with bp * f; bl = f (1/256), al = route.
; Written when the chip is not at these two. Measured on hw (0.41, tools/lab/syncscan.py): it takes the taps in order of their number, about one a
; wait step (.w), so a pair may be written from 11 steps before its number to 8 after it, counted from the sample clock. Outside of that up to
; 27 dB more noise. And tap 10 may not move at all: that gives noise in the LEFT output, wherever it is routed (tools/lab/slotswap.py).
; Clobbers ax, bx, cx, dx, di, bp
pair_out:
        mov [cs:tap_rt], al
        push dx
        xor bh, bh
        mov ax, 256
        sub ax, bx
        call .g
        mov di, ax                  ; gain word at delay n
        mov ax, bx
        call .g
        mov bp, ax                  ; gain word at delay n + 1
        pop dx
        mov ax, 2                   ; lengths = 2 - delay
        sub ax, cx
        mov [cs:tap_len], ax
        mov cl, [cs:par + 11]
        or cl, cl
        jnz .sync
        mov cl, dl                  ; the lower number of the two
        cmp cl, dh
        jb .sync
        mov cl, dh
.sync:  pushf
        cli
        mov ch, 40                  ; at most 40 looks (the emulator's clock can stand still)
        call tap_pos
        mov bh, ah
.e:     call tap_pos
        xor ah, bh
        and ah, 0xF0
        jnz .w
        dec ch
        jnz .e
.w:     dec cl
        jnz .w
        call .four
        popf
        ret
.g:     imul bp
        mov al, ah
        mov ah, dl
        and al, 0xFC
        or al, [cs:tap_rt]
        ret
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

; one moving pair (ds:si): a near target = its center and depth glide there, 1/8 - 7/8 sample a tick (tape does that too); a far one =
; it fades out, jumps and fades in. Keeps cx.
; TAPE is the only one this long (2048 samples and up), and with RESO behind it its steps get 10 x louder: it speeds up later (0.43)
slot_slew:
        mov ax, [si + M_GAIN]
        mov bx, [si + M_TCENTER]
        sub bx, [si + M_CENTER]
        cmp bx, 2048
        jg .far
        cmp bx, -2048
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
        mov bx, [si + M_TCENTER]    ; 1/8 sample, and 1/8 more for every 128 samples still to go, 7/8 at most (0.40: TAPE had 8 s to go)
        sub bx, [si + M_CENTER]
        jns .ab
        neg bx
.ab:    shr bx, 7
        cmp byte [si + M_TCENTER + 1], 8
        jb .j
        shr bx, 2
.j:
        cmp bl, 6
        jbe .sp
        mov bl, 6
.sp:    mov al, bl
        inc ax
        shl al, 5                   ; of 256: the last 128 samples go in eighths, so it always ends right on the target
        mul dl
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
.far:   or ax, ax                   ; silent since the last turn (the chip knows): now it may jump
        jz .jump
        mov dx, [cs:tap_step]
        xor bx, bx
        call slew
        mov [si + M_GAIN], ax
        ret
.jump:
        mov ax, [si + M_TCENTER]
        mov [si + M_CENTER], ax
        mov byte [si + M_CFRAC], 0
        mov ax, [si + M_TDEPTH]
        mov [si + M_DEPTH], ax
        ret

; Every main-loop pass: the voices' send level goes to WET's new place, all the way in a second, 1/2048 an OS tick (0.44; 1/128 before: the send word's
; "unknown" bits 4-7 are the level's lower half, hw 12-20: -2 and 15/16 is 5.5 dB quieter than -2). The OS takes the level to each voice only every ~15 ms,
; one step each; so the voices that play with the old level (the chip tells) get the new one here. An effect switched on starts with the send at 0 and one
; switched off ends there, 1/8 s: up to 0.43 the send was there or gone at once = a click of -11 dB. LO_sndon: 0 = the voices have their stock sends, 1 = WET's, 2 = on the way.
wet_slew:
        pusha
        push ds
        xor bx, bx
        mov ds, bx
        mov cl, [0x73DA]
        mov ch, cl
        sub cl, [cs:ws_last]
        mov [cs:ws_last], ch
        xor ch, ch                  ; ticks since the last turn
        cmp cl, 8                   ; after a long wait it carries on, it does not catch up
        jbe .n
        mov cl, 8
.n:     mov ax, MENU_SEG
        mov ds, ax
        mov al, [LO_sndon]
        cmp [LO_fxon], bl
        je .off
        mov bh, [LO_fxsendt]
        shr bx, 4                   ; 0-2048
        or al, al
        jnz .go
        mov word [LO_fxsendv], 0x000F
        mov byte [LO_sndon], 2
        jmp .r
.off:   or al, al
        jz .r
        mov byte [LO_sndon], 2
.go:    mov ax, [LO_fxsendv]        ; -level << 4 | 0Fh
        mov si, ax
        sar ax, 4
        neg ax
        cmp ax, bx
        je .there
        mov dx, cx
        cmp byte [LO_sndon], 2
        jne .sl
        cmp dl, 2                   ; 0.48: up to 0.47 this ran once a main-loop pass: 1/32-1/50 at once, -35 dB, and ECHO played it again when you
        jbe .s2                     ; had already switched it off
        mov dl, 2
.s2:    shl dx, 3
.sl:    cmp byte [LO_wild], 0       ; WILD: no manners
        je .nw
        mov dx, 2048
.nw:    call slew
        neg ax
        shl ax, 4
        or al, 0x0F
        mov [LO_fxsendv], ax
        mov dx, ax
        mov cx, 32
.v:     mov ax, cx
        dec ax
        mov ah, 7
        cli
        out 0x80, ax
        in ax, 0x84
        cmp ax, si
        jne .nv
        mov ax, dx
        out 0x84, ax
.nv:    sti
        loop .v
        jmp .r
.there: mov al, [LO_fxon]
        or al, al
        jz .s
        mov al, 1
.s:     mov [LO_sndon], al
.r:     pop ds
        popa
        ret

; The still taps: a list of where each one is and where it should be.
; (It sits in the saved knobs' block, +40h-1FFh of which is free: it gets saved with them, but every new effect starts it over.)
ST_LIST   equ kn_blk + 0x40
st_x      equ ST_LIST + 30 * STAP
S_FN      equ 0
S_ROUTE   equ 1
S_GAIN    equ 2
S_TGAIN   equ 4
S_DLY     equ 6
S_TDLY    equ 8
STAP      equ 10
; An effect with at most ST_XF still taps (all but the reverbs) has a partner for each. 0.41: a new TIME is a glide, the pair works like a moving one
; meanwhile. More than 2048 samples away = a crossfade, 65 ms (that was every step in 0.40, and each one was heard: "you're hearing the T steps").
ST_XF     equ 6
X_ALT     equ 0                   ; the other tap of this one, 0 = none. It is the next number: the chip takes both at nearly the same time
X_FRAC    equ 1                   ; 1/256 samples past S_DLY while it glides
X_OGAIN   equ 2                   ; its gain, on the way to 0
X_STEP    equ 4                   ; gain step a tick, 1/128 of the way. st_x has the list's stride
X_OWN     equ 6                   ; (reverbs) whose crossfade this is: its place in the list, 0 = free
; A reverb has 27 taps and two spares (0.43; before, 30 and none: each tap faded out, moved and faded in, "plate is bad"). Two taps at a time cross over
; onto the spares in 65 ms, and the ones they left are the next spares. They take turns, so a turning TIME reaches them all.
rv_m      equ st_x + ST_XF * STAP ; the two crossfades
rv_last   equ rv_m + 2 * STAP     ; who started the last one
; variables that are always written before they are read (or may start anywhere) live there too
tap_n     equ rv_last + 2
tap_len   equ rv_last + 4
tap_step  equ rv_last + 6
tap_rt    equ rv_last + 8
tap_acc   equ rv_last + 9         ; ticks not used yet
ws_last   equ rv_last + 10
st_spare  equ rv_last + 11        ; 1 = every tap has its partner, 0 = a reverb
RV_SPARE  equ 30                  ; and 31: tools/fxbank.py leaves them free

; far; al = 1: the taps are the ones in the list, 0: a new effect; dl = how many
st_begin:
        mov word [cs:st_at], ST_LIST
        or al, al
        jnz .r
        mov word [cs:st_end], ST_LIST
        mov byte [cs:st_spare], 0
        cmp dl, ST_XF
        ja .rv
        inc byte [cs:st_spare]
.r:     retf
.rv:    push ax
        mov ax, RV_SPARE
        mov [cs:rv_m + X_ALT], ax
        inc ax
        mov [cs:rv_m + STAP + X_ALT], ax
        xor ax, ax
        mov [cs:rv_m + X_OGAIN], ax
        mov [cs:rv_m + X_OWN], ax
        mov [cs:rv_m + STAP + X_OGAIN], ax
        mov [cs:rv_m + STAP + X_OWN], ax
        pop ax
        retf

; far; the next tap: al = fn, bx = gain word (route in its low 2 bits), cx = delay. Keeps all registers.
st_set: pusha
        push ds
        mov dx, MENU_SEG            ; DRIVE (0.49): RATE = BLEND, its output taps * RATE % (10-400; the menu code is full)
        mov ds, dx
        cmp byte [LO_fxon], DRIVE_FX
        jne .nb
        mov si, bx
        and si, 3                   ; the route
        cmp si, 3
        je .nb                      ; (feedback: FEEDBACK has it)
        push ax
        mov ax, bx
        and al, 0xFC
        mov bx, [LO_prate]
        cmp byte [cs:drv_in], 0     ; the guitar on the SAMPLE page, no dry: 4x (drv_chk)
        je .b1
        shl bx, 2
.b1:    imul bx
        cmp dx, 0x31
        jg .bp
        cmp dx, -0x32
        jl .bn
        mov bx, 100
        idiv bx
        jmp .bs
.bp:    mov ax, 32767
        jmp .bs
.bn:    mov ax, -32767
.bs:    and al, 0xFC
        or ax, si
        mov bx, ax
        pop ax
.nb:    push cs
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
        cmp si, ST_LIST + ST_XF * STAP
        jae .e
        mov al, [si + S_FN]
        inc ax
        xor ah, ah                  ; X_FRAC
        mov [si + st_x - ST_LIST + X_ALT], ax
        mov word [si + st_x - ST_LIST + X_OGAIN], 0
.r:     cmp si, ST_LIST + ST_XF * STAP
        jae .e
        lea bp, [si + st_x - ST_LIST]
        call st_step
.e:     add word [st_at], STAP
        pop ds
        popa
        retf

; the gain step of crossfade cs:bp for tap cs:si. Clobbers ax, bx, dx
st_step: mov ax, [cs:si + S_TGAIN]  ; the bigger one of where it is and where it goes, / 128, in fours (the low 2 bits are the route)
        cwd
        xor ax, dx
        sub ax, dx
        xchg ax, bx
        mov ax, [cs:si + S_GAIN]
        cwd
        xor ax, dx
        sub ax, dx
        cmp ax, bx
        jae .m
        xchg ax, bx
.m:     shr ax, 7
        and al, 0xFC
        jnz .n
        mov al, 4
.n:     mov [cs:bp + X_STEP], ax
        ret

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
        xor di, di                  ; somebody isn't there yet
.l:     cmp si, [cs:st_end]
        jae .end
        mov bp, rv_m
        cmp byte [cs:st_spare], 0
        je .rev
        lea bp, [si + st_x - ST_LIST]
        call st_cross
        jmp .nx
.rev:   cmp [cs:bp + X_OWN], si
        je .mine
        add bp, STAP
        cmp [cs:bp + X_OWN], si
        je .mine
        mov ax, [cs:si + S_TDLY]
        cmp ax, [cs:si + S_DLY]
        je .g
        inc di                      ; it has to move: is it its turn, and is there a spare?
        cmp si, [cs:rv_last]
        jbe .nx
        cmp word [cs:bp + X_OWN], 0
        je .take
        sub bp, STAP
        cmp word [cs:bp + X_OWN], 0
        jne .nx
.take:  mov [cs:rv_last], si
        mov [cs:bp + X_OWN], si
        call st_step
        call st_cross.far
        jmp .nx
.mine:  inc di
        mov ax, di
        push ax
        call st_cross.g
        pop ax
        cmp ax, di
        jne .nx
        mov word [cs:bp + X_OWN], 0 ; nothing left to do
        jmp .nx
.g:     mov ax, [cs:si + S_GAIN]
        mov bx, [cs:si + S_TGAIN]
        cmp ax, bx
        je .nx
        inc di
        mov dx, [cs:tap_step]       ; a reverb's taps are small and many: 1/256, all of them at once (0.46; six at a time before)
        shr dx, 1
        call slew
        mov [cs:si + S_GAIN], ax
        call st_vol
.nx:    add si, STAP
        jmp .l
.end:   cmp word [cs:rv_m + STAP + X_OWN], 0
        jne .k
        mov word [cs:rv_last], 0    ; nobody behind the last one wants to: from the top again
.k:     or di, di
        jnz .r
        mov byte [LO_fxbusy], 0
.r:     ret

; one still tap that has a partner (cs:si, cs:bp): di + 1 while it is not where it should be. Keeps cx, si
st_cross:
        cmp word [cs:bp + X_OGAIN], 0
        jne .g1                     ; a crossfade: to its end first
        mov bl, [cs:bp + X_FRAC]
        mov ax, [cs:si + S_TDLY]
        mov dh, 1                   ; up
        sub ax, [cs:si + S_DLY]
        ja .d
        jb .dn
        or bl, bl
        jz .g                       ; it is there
.dn:    mov dh, -1
        neg ax
.d:     inc di
        or bl, bl
        jnz .glide
        cmp ax, 2048
        ja .far
.glide: push cx
        push di
        cmp ax, 2048                ; the target moved far away meanwhile: on to a whole sample, then it can cross over
        ja .fine
        cmp ax, 8                   ; the last few: 1/32 sample a tick (RESO's steps are this small, and its feedback makes them 10 x louder)
        jb .fine
        shr ax, 7                   ; 1/8 sample a tick, 1/8 more for every 128 samples to go, 7/8 at most: like a tape echo
        cmp ax, 6
        jbe .sp
        mov al, 6
.sp:    inc ax
        shl al, 5
        jmp .st
.fine:  mov al, 8
.st:    mul byte [cs:tap_n]         ; 0 or 1
        mov cx, [cs:si + S_DLY]
        or dh, dh
        js .down
        add bl, al
        jnc .same
        inc cx
        jmp .swap
.down:  sub bl, al
        jnc .same
        dec cx
.swap:  mov al, [cs:si + S_FN]      ; a whole sample on: the one tap stays, the other goes 2 on and takes the other job
        xchg al, [cs:bp + X_ALT]
        mov [cs:si + S_FN], al
.same:  mov [cs:si + S_DLY], cx
        mov [cs:bp + X_FRAC], bl
        mov ax, [cs:si + S_GAIN]
        push bx
        mov bx, [cs:si + S_TGAIN]
        mov dx, [cs:bp + X_STEP]
        call slew
        pop bx
        mov [cs:si + S_GAIN], ax
        mov dl, [cs:si + S_FN]
        mov dh, [cs:bp + X_ALT]
        mov bp, ax
        mov al, [cs:si + S_ROUTE]
        call pair_out
        pop di
        pop cx
        ret
.far:   mov ax, [cs:si + S_TDLY]
        mov [cs:si + S_DLY], ax     ; change jobs: the silent one goes to the new place
        mov al, [cs:si + S_FN]
        xchg al, [cs:bp + X_ALT]
        mov [cs:si + S_FN], al
        xor ax, ax
        xchg ax, [cs:si + S_GAIN]
        mov [cs:bp + X_OGAIN], ax
        call st_len
.g1:    inc di
.g:     mov dx, [cs:tap_step]
        or dx, dx
        jz .s
        cmp word [cs:si + S_TGAIN], 0
        je .s                       ; another effect was picked
        mov dx, [cs:bp + X_STEP]
.s:     mov ax, [cs:si + S_GAIN]
        mov bx, [cs:si + S_TGAIN]
        cmp ax, bx
        je .o
        inc di
        call slew
        mov [cs:si + S_GAIN], ax
        call st_vol
.o:     mov ax, [cs:bp + X_OGAIN]
        or ax, ax
        jz .r
        inc di
        xor bx, bx
        call slew
        mov [cs:bp + X_OGAIN], ax
        push ax
        mov al, [cs:bp + X_ALT]
        mov ah, 0x0A
        out 0x80, ax
        pop ax
        or al, [cs:si + S_ROUTE]
        out 0x82, ax
.r:     ret

st_at:   dw ST_LIST
st_end:  dw ST_LIST
