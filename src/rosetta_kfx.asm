; KEY FX (0.34): every MIDI key gets its own FX send. Included by rosetta_hi.asm.
; The menu code's send84 (2345:50EE note-on + 2345:5480 periodic update, src/rosetta_menu.asm) calls kfx_send
; for every voice while an FX type is on; the FX page's 7th field (past WILD) shows the last key played:
;     >KEY C#3  FX WET    WET = the page's WET (all keys start here: stock behaviour)
;     >KEY C#3  FX DRY    no FX on this key (the voice's stock send word)
;     >KEY C#3  FX  75    its own send, 1-99 like WET (99 = 80h)
; Play a key, turn the wheel: that key's value. One table for all programs. The next field, SAVE KEYS
; (turn the wheel either way), writes it to the floppy with the knobs: OK / ERR.
; The voice's key = voice struct +0Bh (hw lab 12-18: held notes 60 / 67 on voice 31).

; far, from send84: ax = the send word with the page's WET, dx = the voice's stock word, bl = key,
; bh = 1 at note-on. Out: ax. Keeps every other register (the caller keeps bx / dx).
kfx_send:
        and bx, 0x017F
        or bh, bh
        jz .l
        mov [cs:klast], bl
        xor bh, bh
.l:     cmp byte [cs:rsm_state], 1    ; RESAMPLE records the sends: every key's, the DRY ones too (0.54: they were missing in the take)
        je .r
        mov bl, [cs:kfx + bx]
        or bl, bl
        jz .r                     ; 0 = the page's WET
        dec bl
        jnz .own
        mov ax, dx                ; 1 = DRY
        retf
.own:   push cx                   ; 2-100 = own level 1-99 -> send 0 .. -128 (signed byte, as setsend)
        mov al, bl
        mov cl, 128
        mul cl
        mov cl, 99
        div cl
        neg al
        mov ah, al
        mov al, 0x0F
        pop cx
.r:     retf

; far, from the menu code's FX page (DS = 0): ah = 0 draw the KEY field into fxbuf line 2, ah = 2 step the
; last key's value by al (signed), ah = 1 the cursor moved or the page opened: SAVE KEYS may write again
kfx_ui:
        push ax
        push bx
        push cx
        push dx
        push si
        push di
        push es
        mov bx, MENU_SEG
        mov es, bx
        cmp ah, 1
        je .new
        cmp byte [es:LO_fcur], 7                 ; the FX page field SAVE KEYS (rosetta_fx.asm F_KSAV)
        je .sav
        mov bl, [cs:klast]
        xor bh, bh
        cmp ah, 2
        je .step
        mov di, LO_fxbuf + 16
        mov si, kf_none
        cmp bl, 0x80
        jae .cp
        mov si, kf_tpl
.cp:    mov cx, 16
.c:     mov al, [cs:si]
        mov [es:di], al
        inc si
        inc di
        loop .c
        cmp bl, 0x80
        jae .out
        mov ax, bx                ; the key name at +5: C#3 (C3 = 60, as the S2000 shows it)
        mov cl, 12
        div cl
        mov dl, al                ; octave + 2
        mov al, ah
        xor ah, ah
        shl ax, 1
        mov si, ax
        mov di, LO_fxbuf + 21
        mov al, [cs:kf_names + si]
        mov [es:di], al
        inc di
        mov al, [cs:kf_names + si + 1]
        cmp al, ' '
        je .o
        mov [es:di], al
        inc di
.o:     sub dl, 2
        jns .o2
        mov byte [es:di], '-'
        inc di
        neg dl
.o2:    add dl, '0'
        mov [es:di], dl
        mov al, [cs:kfx + bx]     ; the value at +13
        mov di, LO_fxbuf + 29
        mov word [es:di], 'WE'
        mov byte [es:di + 2], 'T'
        or al, al
        jz .out
        mov word [es:di], 'DR'
        mov byte [es:di + 2], 'Y'
        dec al
        jz .out
        xor ah, ah
        mov cl, 10
        div cl
        add ah, '0'
        mov [es:di + 2], ah
        mov ah, ' '
        or al, al
        jz .t
        mov ah, al
        add ah, '0'
.t:     mov [es:di + 1], ah
        mov byte [es:di], ' '
        jmp .out
.step:  cmp bl, 0x80
        jae .out
        cbw
        mov cl, [cs:kfx + bx]
        xor ch, ch
        add ax, cx
        jns .s1
        xor ax, ax
.s1:    cmp ax, 100
        jbe .s2
        mov ax, 100
.s2:    mov [cs:kfx + bx], al
        jmp .out
.sav:   cmp ah, 2                 ; SAVE KEYS: a wheel step saves, then shows OK / ERR
        jne .sd
        cmp byte [cs:kn_st], 0    ; ... once (0.54: it wrote the floppy again for every click of the wheel)
        je .out
        mov byte [cs:kn_st], 0xFE
        push si
        push bp
        call kn_save
        pop bp
        pop si
        mov ax, MENU_SEG
        mov es, ax
        jmp .out
.sd:    mov di, LO_fxbuf + 16
        mov si, kf_sav
        mov cx, 16
.c2:    mov al, [cs:si]
        mov [es:di], al
        inc si
        inc di
        loop .c2
        mov al, [cs:kn_st]
        mov di, LO_fxbuf + 29
        cmp al, 0xFE
        jae .out
        mov word [es:di], ' O'
        mov byte [es:di + 2], 'K'
        or al, al
        jz .out
        mov word [es:di], 'ER'
        mov byte [es:di + 2], 'R'
        jmp .out
.new:   mov byte [cs:kn_st], 0xFF
.out:   pop es
        pop di
        pop si
        pop dx
        pop cx
        pop bx
        pop ax
        retf

kf_tpl:   db ">KEY      FX    "
kf_none:  db ">KEY: play one  "
kf_names: db "C C#D D#E F F#G G#A A#B "
klast:    db 0xFF                 ; the last key played (FFh = none yet)
kfx       equ kn_blk + 0x200      ; per key: 0 = WET, 1 = DRY, 2-100 = own send 1-99. In the saved knob block
                                  ; (src/rosetta_knobs.asm): SAVE KEYS / SAV write it, the boot loads it; blocks
                                  ; saved before 0.34 are 0 there = all WET
kf_sav:   db ">SAVE KEYS    --"
