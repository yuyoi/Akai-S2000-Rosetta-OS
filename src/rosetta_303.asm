; The 303 knobs (0.39): the filter of the notes that are ALREADY sounding, per MIDI channel, so the bass moves and the drums do not.
;   CC 74 CUTOFF   CC 71 RESONANCE   CC 12 ENV MOD   CC 75 DECAY      64 = exactly as the program says (so it is after a start)
;   CUTOFF    -3584 (0) .. +2016 (127) of the 4095 log steps. The OS works every voice's cutoff out again each ~15 ms and the chip glides there
;   RESONANCE +-15 of the chip's 16 steps
;   ENV MOD   below 64: FILTER MOD 3 (ENV2 as a rule) down to nothing. Above: ENV2 on top of it, up to the whole range
;   DECAY     ENV2 falls to 0 after its attack, 0.05 s (0) - 3 s (127), whatever its levels say. A straight line in log cutoff = the 303's curve
;   CC 65 SLIDE: portamento on (64+) / off for the notes that start from now on, where the program's own is off. The stock OS has the code but
;   never gets there (cc_in, src/rosetta_hi.asm). With the program's Mono Legato on, overlapping notes keep the voice and the filter runs on.
; CC 121 (reset all controllers) puts the four back to 64.
; All from the voice update and the note-on code: ds:si = the voice (+0A its MIDI channel), es = 0, bl = the voice's number.
K_CUT   equ 0
K_RES   equ 1
K_ENV   equ 2
K_DEC   equ 3
V_CH    equ 0x0A
V_RES   equ 0x21
V_L3    equ 0x9A              ; ENV2 level 3 (sustain), the voice's own copy: written again at the next note
V_STAGE equ 0x10D             ; ENV2: 1-3 on the way to L1 / L2 / L3, 4 there, 5 released, 6 done
V_ENV2  equ 0x12A             ; ENV2 out, 0-7FFF (velocity is in it)
V_LEVEL equ 0x138
V_RATE  equ 0x152

; bx = this voice's four knobs (cs:)
kn_of:  mov bl, [si + V_CH]
        and bx, 15
        shl bx, 2
        add bx, k303
        ret

; 2345:59BF, the end of the cutoff sum: dx = the program's + MOD 1 + MOD 2. Stock: ax = dx + MOD 3
k_cut:  mov di, 0x198
        push cs
        push .back
        push RETF_2345
        jmp 0x2345:0x5388     ; ax = MOD 3 * 4
.back:  sar ax, 2
        push bx
        push cx
        call kn_of
        mov cl, [cs:bx + K_ENV]
        sub cl, 64
        jz .sum
        jg .more
        add cl, 64            ; * knob / 64
        xor ch, ch
        push dx
        imul cx
        shl ax, 1
        rcl dx, 1
        shl ax, 1
        rcl dx, 1
        mov al, ah
        mov ah, dl
        pop dx
        jmp .sum
.more:  push ax
        mov al, [si + V_ENV2 + 1]
        imul cl
        sar ax, 1
        pop cx
        add ax, cx
.sum:   add ax, dx
        mov cl, [cs:bx + K_ENV]
        mov bl, [cs:bx + K_CUT]
        mov ch, bl
        cmp cx, 0x4040
        je .r                 ; both at 64: exactly the stock sum
        mov cl, bl
        push ax
        sub cl, 64
        mov al, 32
        jg .up
        mov al, 56            ; down: further, an open filter closes all the way
.up:    imul cl
        pop cx
        add ax, cx
        jns .lo
        xor ax, ax
.lo:    cmp ax, 0x0FFF
        jle .r
        mov ax, 0x0FFF
.r:     pop cx
        pop bx
        retf

; cl = resonance 0-15 with the knob on it
k_rk:   push bx
        call kn_of
        mov bl, [cs:bx + K_RES]
        sub bl, 64
        jz .r
        sar bl, 2
        add cl, bl
        jns .hi
        xor cl, cl
.hi:    cmp cl, 15
        jbe .r
        mov cl, 15
.r:     pop bx
        ret
; 2345:4FB9, the note-on. Stock: and ax,0FFF0h / or al,[si+21h]
k_res1: and ax, 0xFFF0
        push cx
        mov cl, [si + V_RES]
        call k_rk
        or al, cl
        pop cx
        retf
; 2345:572E, the voice update. Stock: and cx,0Fh / mov ax,di
k_res2: and cx, 0x0F
        call k_rk
        mov ax, di
        retf

; 2345:5E78, ENV2's step. Stock: mov ax,es:[84B0h] / imul word [si+152h] (its time base * its rate)
k_dec:  push bx
        call kn_of
        mov bl, [cs:bx + K_DEC]
        cmp bl, 64
        je .s
        mov al, [si + V_STAGE]
        cmp al, 2
        jb .s
        cmp al, 4
        ja .s
        jb .d
        cmp word [si + V_LEVEL], 0    ; down already
        je .s
.d:     mov byte [si + V_L3], 0
        mov byte [si + V_STAGE], 3
        push cx
        mov al, 3
        mul bl
        shr ax, 2                     ; 0-95 = 6 octaves
        mov cl, al
        shr cl, 4
        mov bx, ax
        and bx, 15
        shl bx, 1
        mov ax, [cs:dectab + bx]
        shr ax, cl
        pop cx
        neg ax
        mov [si + V_RATE], ax
.s:     pop bx
        mov ax, [es:0x84B0]
        imul word [si + V_RATE]
        retf
dectab: dw 1640, 1570, 1504, 1440, 1379, 1321, 1265, 1211, 1160, 1111, 1063, 1018, 975, 934, 894, 856    ; 1640 * 2^(-n/16)

; cc_in: dl = controller, dh = value, al = channel. CF = 1: it was one of these (flags and bx free)
k_cc:   push ax
        mov bx, ax
        and bx, 15
        shl bx, 2
        add bx, k303
        cmp dl, 121
        je .all
        cmp dl, 74
        je .set
        inc bx
        cmp dl, 71
        je .set
        inc bx
        cmp dl, 12
        je .set
        inc bx
        cmp dl, 75
        je .set
        pop ax
        clc
        ret
.all:   mov ax, 0x4040
        mov [cs:bx], ax
        mov [cs:bx + 2], ax
        jmp .y
.set:   mov [cs:bx], dh
.y:     pop ax
        stc
        ret
k303    equ kn_blk + 0x3A0      ; 16 channels x 4, hi_setup puts them all at 64 (free in the knobs' block)
