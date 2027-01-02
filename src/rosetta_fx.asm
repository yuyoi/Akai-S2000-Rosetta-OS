; Rosetta FX (no EB16): the EFFECTS page + a preset engine on the L7A1045's own delay engine.
; Included by rosetta_menu.asm (same segment, DS = 0 at every entry point).
;
; Page 0x0C of mode 6 (stock "EB16 not present") becomes
;     >HALL    >WET 50          TYPE / WET (send level 0-99)
;     >T100 >F100 >R100         TIME % (delays/size) / FEEDBACK % / LFO RATE %  (! at the end = WILD on)
; Past RATE: line 2 shows " R100 >WILD  ON ": WILD = TIME / FB / RATE edits mute and rewrite all taps, the 0.28
; stutter (Looney Tuney missed the "wildness" after the 0.29 fix). Wheel up = ON, down = OFF.
; '>' marks the selected field. Soft keys 0x40/0x41 (r2c1/r5c1) and the ring round the big knob ([73AC]) move it, the
; DATA wheel ([73A5]) and soft keys 0x44-0x47 change it. EFFECTS again = next type.

TICK      equ 0x73DA          ; ++ every 0.511 ms by int 9 (0FE4:0B92), measured on hw (not 2.04 ms)
KEYEV     equ 0x73D4          ; key event: 0x40 | n = soft key n pressed, 0xC0 | n = mode key, 0x60 = release
WHEEL     equ 0x73A5          ; data wheel delta (int 9 adds it; stock consumer 0FE4:04A6)
RING      equ 0x73AC          ; the S2000's own ring round the big knob (Akai's SELECT wheel): +1 / -1 at once, after 1 s one
                              ; more every 0.5 s while it's held (port 0x40 bit 5 low = pushed, bit 2 = which way; int 9).
                              ; Stock: the next keygroup / part / letter (0FE4:0468). Until 0.54 we took it for a value step
ROCKER    equ 0x73A4          ; the ring of an EDITOR's remote panel (the SysEx, added at 2345-side 1BD52 with the wheel): +-1,
                              ; +-5 = a jump. Stock: the cursor / a list 1 or 5 at a time (0FE4:0478, 1F50:05CE)
FXPAGE    equ 0x0C
NFIELDS   equ 8
F_TYPE    equ 0
F_WET     equ 1
F_TIME    equ 2
F_FB      equ 3
F_RATE    equ 4
F_WILD    equ 5
F_KEY     equ 6                   ; KEY FX (0.34): the last key played + its own FX (hi code +24, src/rosetta_kfx.asm)
F_KSAV    equ 7                   ; SAVE KEYS (0.34): the key table (+ the knobs) to the floppy, hi code too

; ---------------------------------------------------------------------------------------------
; EFFECTS key (0FE4:03CB, EB16-absent path; the OS draws page 0x0C from RAM right after).
; First press shows the FX page, pressing it again while there steps to the next type.
fx_entry:
        mov byte [MODE], MODE_FX
        pusha
        push es
        cmp byte [cs:ctx], CTX_MENU   ; the area menus share this page slot
        jne .fx
        xor al, al
        call pm_render
        jmp .done
.fx:    cmp byte [cs:ctx], CTX_SYN    ; ... and the SYNTH page
        jne .fx2
        xor al, al
        call fx_render
        jmp .done
.fx2:   cmp byte [cs:wasfx], 0
        je .show
        mov al, [cs:fxon]
        inc al
        call fxcnt
        cmp al, ah
        jb .s
        xor al, al
.s:     call fx_settype
.show:  mov byte [cs:onfx], 1
        call ks_new
        xor al, al
        call fx_render
.done:  pop es
        popa
        retf

; soft key al (0-7) on the FX page (from key_hook in rosetta_home.asm)
fx_key: push ax
        mov ah, 1                 ; MFX with a REV type: the reverse's own menu (hi code)
        call hi_rv
        jc .lo
        add sp, 2
        jmp fx_tstep
.lo:    pop ax
        cmp al, 0
        je .left
        cmp al, 1
        je .right
        cmp al, 4
        je .dec
        cmp al, 6
        je .dec
        cmp al, 5
        je .inc
        cmp al, 7
        je .inc
        ret
.left:  mov al, [cs:fcur]
        dec al
        jns .r2
        mov al, NFIELDS - 1
        jmp .r2
.right: mov al, [cs:fcur]
        inc al
        cmp al, NFIELDS
        jb .r2
        xor al, al
.r2:    mov [cs:fcur], al
        call ks_new
        jmp fx_show
.dec:   mov ax, -1
        jmp fx_change
.inc:   mov ax, 1
        jmp fx_change

; the cursor moved or the page opened: SAVE KEYS (and the REV menu's SAV) may write again. It writes once and then says OK (0.54:
; one turn of the wheel wrote the floppy a few times over)
ks_new: mov ah, 1
        call hiup
        jne .r
        call HI_SEG:0x0024
.r:     ret

; wheel / inc-dec on the FX page: called from lfo_hook (main-loop wait), grabs the deltas atomically
fx_poll:
        cmp byte [cs:mfx], 0
        jne .ok
        cmp byte [MODE], MODE_FX
        jne .r
        cmp byte [PAGE], FXPAGE
        jne .r
.ok:    cmp byte [cs:kdirty], 0
        je .ok2
        mov byte [cs:kdirty], 0
        cmp byte [cs:fcur], F_KEY
        jne .ok2
        cmp byte [cs:mfx], 0
        jne .ok2
        call fx_show
.ok2:   xor al, al
        xchg al, [ROCKER]     ; (taken on our pages: the stock page underneath must not move its cursor)
        or al, al
        jnz .rk
        xchg al, [RING]
        or al, al
        jnz .rk
        xchg al, [WHEEL]
        or al, al
        jz .r
.go:    pusha                 ; DATA wheel: change the value
        push es
        cmp byte [cs:mfx], 0
        jne .v
        cmp byte [cs:ctx], CTX_MENU
        jne .v
        call pm_move          ; menu: move the selection
        jmp .gd
.v:     push ax
        mov ah, 2
        call hi_rv
        jc .v2
        add sp, 2
        call fx_tstep
        jmp .gd
.v2:    pop ax
        cbw
        call fx_change
.gd:
        pop es
        popa
.r:     ret
; ring al: +-1 = the next / previous knob, +-5 (a remote panel only) = a jump (REV menu: a page; area menus: 5
; entries, as stock lists)
.rk:    pusha
        push es
        cmp byte [cs:mfx], 0
        jne .k0
        cmp byte [cs:ctx], CTX_MENU
        jne .k0
        call pm_move          ; area menu: +-1 / +-5 entries
        jmp .gd
.k0:    mov dl, 9             ; the REV menu's keys: 9 / 8 next / previous knob over the pages, 5 / 4 PAGE
        or al, al
        jns .k1
        mov dl, 8
        neg al
.k1:    cmp al, 5
        jb .k2
        sub dl, 4
.k2:    mov al, dl
        push ax
        mov ah, 1
        call hi_rv
        jc .k3
        add sp, 2
        call fx_tstep
        jmp .gd
.k3:    pop ax                ; the FX page: the cursor
        test al, 1
        jz .k4
        call fx_key.right
        jmp .gd
.k4:    call fx_key.left
        jmp .gd

; ax = signed delta for the selected field
fx_change:
        mov bl, [cs:fcur]
        cmp bl, F_TYPE
        jne .p
        call fxcnt            ; ah = number of presets
        mov cl, [cs:fxon]
        add al, cl            ; wrap into 0..n-1
.w1:    or al, al
        jns .w2
        add al, ah
        jmp .w1
.w2:    cmp al, ah
        jb .w3
        sub al, ah
        jmp .w2
.w3:    cmp al, cl
        je fx_show
        call fx_settype
        jmp fx_show
.p:     cmp bl, F_KEY
        jb .p1                    ; KEY + SAVE KEYS: the hi code
        mov ah, 2                 ; the hi code steps the key's value
        call hiup
        jne fx_show
        call HI_SEG:0x0024
        jmp fx_show
.p1:    cmp bl, F_WILD
        jne .p2
        mov cl, 1             ; WILD: up = on, down = off
        or ax, ax
        jns .wo
        xor cl, cl
.wo:    mov [cs:wild], cl
        jmp fx_show
.p2:    xor bh, bh
        shl bx, 1
        mov di, [cs:fparam+bx]
        cmp bl, F_WET * 2
        jne .nw
        cmp byte [cs:mfx], 0
        je .nw
        mov di, iwet          ; MFX: the input's send instead of WET
.nw:    mov cx, [cs:fmin+bx]
        mov dx, [cs:fmax+bx]
        cmp bl, F_FB * 2
        jne .lim
        push ax
        push bx
        call fbmax
        mov dx, ax
        pop bx
        pop ax
.lim:   add ax, [cs:di]
        cmp ax, cx
        jge .c1
        mov ax, cx
.c1:    cmp ax, dx
        jle .c2
        mov ax, dx
.c2:    cmp ax, [cs:di]
        je fx_show
        mov [cs:di], ax
        cmp bl, F_WET * 2
        jne .ap
        call setsend
        jmp fx_show
.ap:    mov byte [cs:keepph], 1
        call fx_apply
        mov byte [cs:keepph], 0
        ; fall through
fx_show:
        mov al, 1
        jmp fx_render

; al = type: select it with default TIME / FB / RATE (WET stays)
fx_settype:
        mov [cs:fxon], al
        mov word [cs:ptime], 100
        mov word [cs:prate], 100
        call fbmax
        cmp ax, 100
        jbe .f
        mov ax, 100
.f:     mov [cs:pfb], ax
        mov byte [cs:keepph], 0
        call setsend
        jmp fx_apply

; send level byte into reg7 word1 (dest 0xF = delay engine) via fxsendv. The byte is SIGNED (hw 12-18, FX dest
; too: 7Fh = 80h = loudest, FFh = -1 = silent), so WET 0-99 -> 0 .. -128 (80h = the stock S2000 send; before
; 0.34 it was WET * 255 / 99, loudest at WET 50, nothing at 99). MFX IN -> isendv stays 0-255 (the hi code
; scales it again, unsigned), 0 when IN is 0 (the stock monitor voices' word1)
setsend:
        mov ax, [cs:pwet]
        mov dx, 128
        mul dx
        mov bx, 99
        div bx
        mov [cs:fxsendt], al  ; the hi code takes fxsendv there step by step (wet_slew, src/rosetta_tap.asm)
        mov ax, [cs:iwet]
        or ax, ax
        jz .i
        call sendlvl
.i:     mov [cs:isendv], ax
        ret
sendlvl:
        mov dx, 255
        mul dx
        mov bx, 99
        div bx
        mov ah, al
        mov al, 0x0F
        ret

; ---------------------------------------------------------------------------------------------
; MFX: EFFECTS on the sampling screen (mode 4) shows the FX page over the meter page (the input only runs in
; mode 4, so this stays there): same TYPE / TIME / FB / RATE (one delay engine), WET becomes IN = how much
; of the input goes into it (the hi code puts isendv on the OS's input monitor voices 15h / 17h).
; EFFECTS again = next type, home = back to the meter (key_hook), any mode change closes it (page0_hook).
mfx_key:
        cmp byte [cs:mfx], 0
        je .show
        mov al, [cs:fxon]
        inc al
        call fxcnt
        cmp al, ah
        jb .s
        xor al, al
.s:     call fx_settype
        jmp fx_show
.show:  mov byte [cs:mfx], 1
        call ks_new
        mov byte [PAGE], REC_ARM  ; the meter page has no fields for the wheel to change underneath
        jmp fx_show

; 0FE4:3827, the REC meter's draw (far call 2345:0B0B): skipped while the MFX page covers it
meter_gate:
        cmp byte [cs:mfx], 0
        jne .r
        jmp 0x2345:0x0B0B
.r:     retf

; MFX with a REV type: the live reverse's menu is in the hi code (src/rosetta_rvui.asm, header +1B): ah = 0 draw
; (al != 0: LCD too), 1 = soft key al, 2 = value step al. CF = 1: not ours (not MFX, no hi code, not a REV type);
; else al = a TYPE step for us (0 = none)
hi_rv:  cmp byte [cs:ctx], CTX_SYN    ; the SYNTH page: header +1E, same protocol (+ ah = 3: home key)
        je .h
        cmp byte [cs:mfx], 0
        je .no
.h:     push es
        push bx
        mov bx, LOAD_SEG
        mov es, bx
        cmp byte [es:3], 1        ; the hi code is in and running (src/rosetta_load.asm state)
        pop bx
        pop es
        jne .no
        cmp byte [cs:ctx], CTX_SYN
        je .syn
        call HI_SEG:0x001B
        ret
.syn:   call HI_SEG:0x001E
        ret
.no:    stc
        ret

; far, from the hi code's tick (MIDI CC 102-107, so it runs in the main loop like the FX page): al = param
; (0 TYPE, 1 WET, 2 TIME, 3 FB, 4 RATE, 5 IN, 6 WILD), ah = CC value 0-127, scaled onto the page's own range
fx_ext: push es
        pusha
        mov cl, ah
        xor ch, ch
        cmp al, 0
        jne .w
        call fxcnt                ; TYPE: 0-127 spread over the presets
        mov al, ah
        mul cl
        shr ax, 7
        cmp al, [cs:fxon]
        je .show
        call fx_settype
        cmp word [MODE], 0        ; HOME (mode 0, page 0) has the effect's name on it: 0.54, it kept the old one
        jne .show
        call home_text
        call 0x0FE4:REDRAW
        jmp .show
.w:     cmp al, 1
        jne .t
        mov bx, 99
        call sc127
        mov [cs:pwet], ax
        call setsend
        jmp .show
.t:     cmp al, 2
        jne .f
        mov bx, 175
        call sc127
        add ax, 25                ; TIME 25-200
        mov [cs:ptime], ax
        jmp .ap
.f:     cmp al, 3
        jne .r
        call fbmax                ; FB 0 - this preset's limit
        mov bx, ax
        call sc127
        mov [cs:pfb], ax
        jmp .ap
.r:     cmp al, 4
        jne .i
        mov bx, 390
        call sc127
        add ax, 10                ; RATE 10-400
        mov [cs:prate], ax
        jmp .ap
.i:     cmp al, 6
        jne .i5
        xor al, al                ; WILD: 64+ = on
        cmp ah, 64
        jb .wl
        inc al
.wl:    mov [cs:wild], al
        jmp .show
.i5:    cmp al, 5
        jne .done
        mov bx, 99
        call sc127
        mov [cs:iwet], ax         ; IN (the input's send, MFX)
        call setsend
        jmp .show
.ap:    mov byte [cs:keepph], 1
        call fx_apply
        mov byte [cs:keepph], 0
.show:  cmp byte [cs:ctx], CTX_FX  ; the FX / MFX page showing: redraw it
        jne .done
        mov al, [cs:onfx]
        or al, [cs:mfx]
        jz .done
        mov al, 1
        call fx_render
.done:  popa
        pop es
        retf
sc127:  mov ax, cx                ; ax = cx * bx / 127
        mul bx
        mov bx, 127
        div bx
        ret

; al = signed TYPE step from the REV menu (0 = none)
fx_tstep:
        or al, al
        jz .r
        call fxcnt                ; ah = number of presets
        add al, [cs:fxon]
.w1:    or al, al
        jns .w2
        add al, ah
        jmp .w1
.w2:    cmp al, ah
        jb .w3
        sub al, ah
        jmp .w2
.w3:    call fx_settype
        jmp fx_show
.r:     ret

presetptr:                    ; si = record of preset [cs:fxon]
        mov bl, [cs:fxon]
        xor bh, bh
        shl bx, 1
        mov si, [cs:fxhdr]
        mov si, [cs:si]
        mov si, [cs:si+bx]
        ret

fxcnt:  push bx               ; ah = number of FX presets
        mov bx, [cs:fxhdr]
        mov ah, [cs:bx + 6]
        pop bx
        ret

fbmax:  push si               ; ax = the preset's FEEDBACK limit (0 = no feedback taps)
        push bx
        call presetptr
        mov al, [cs:si+8]
        xor ah, ah
        pop bx
        pop si
        ret

; ---------------------------------------------------------------------------------------------
; 2 x 16 text into fxbuf -> page 0x0C RAM text (2D95:1402 / 1415); al != 0: also straight to the LCD
fx_render:
        cmp byte [cs:ctx], CTX_SYN    ; SYNTH: the hi code fills fxbuf
        jne .nsy
        push ax
        mov ah, 0
        call hi_rv
        pop ax
        jmp fx_out
.nsy:   push ax
        mov ah, 0
        call hi_rv
        pop ax
        jnc .r0
        push ax
        mov ah, F_TYPE
        call mark
        mov [cs:fxbuf], al
        call presetptr
        mov cx, 8
        mov di, fxbuf + 1
.n:     mov al, [cs:si]
        mov [cs:di], al
        inc si
        inc di
        loop .n
        mov ah, F_WET
        call mark
        mov [cs:fxbuf + 9], al
        mov word [cs:fxbuf + 10], 'WE'
        mov byte [cs:fxbuf + 12], 'T'
        mov ax, [cs:pwet]
        cmp byte [cs:mfx], 0
        je .w
        mov word [cs:fxbuf + 10], 'IN'
        mov byte [cs:fxbuf + 12], ' '
        mov ax, [cs:iwet]
.w:     mov di, fxbuf + 13
        call itoa3
        mov ah, F_TIME
        call mark
        mov [cs:fxbuf + 16], al
        mov byte [cs:fxbuf + 17], 'T'
        mov ax, [cs:ptime]
        mov di, fxbuf + 18
        call itoa3
        mov ah, F_FB
        call mark
        mov [cs:fxbuf + 21], al
        mov byte [cs:fxbuf + 22], 'F'
        mov ax, [cs:pfb]
        mov di, fxbuf + 23
        call itoa3
        mov ah, F_RATE
        call mark
        mov [cs:fxbuf + 26], al
        mov byte [cs:fxbuf + 27], 'R'
        mov ax, [cs:prate]
        mov di, fxbuf + 28
        call itoa3
        mov byte [cs:fxbuf + 31], ' '
        cmp byte [cs:wild], 0
        je .nw1
        mov byte [cs:fxbuf + 31], '!'
.nw1:   cmp byte [cs:fcur], F_WILD
        jne .nw2
        mov cx, 5             ; line 2 scrolls: " R100 >WILD  ON "
.wc:    mov bx, cx
        mov al, [cs:fxbuf + 25 + bx]
        mov [cs:fxbuf + 15 + bx], al
        loop .wc
        mov word [cs:fxbuf + 21], ' >'
        mov word [cs:fxbuf + 23], 'WI'
        mov word [cs:fxbuf + 25], 'LD'
        mov word [cs:fxbuf + 27], '  '
        mov word [cs:fxbuf + 29], 'ON'
        mov byte [cs:fxbuf + 31], ' '
        cmp byte [cs:wild], 0
        jne .nw2
        mov word [cs:fxbuf + 28], 'OF'
        mov byte [cs:fxbuf + 30], 'F'
.nw2:   cmp byte [cs:fcur], F_KEY
        jb .nw3
        mov ah, 0
        call hiup
        jne .nw3
        call HI_SEG:0x0024
.nw3:   pop ax
        jmp fx_out
.r0:    ret
; the hi code's SYNTH page, far: fxbuf (filled by it) -> the page
syn_out:
        push es
        pusha
        mov al, 1
        call fx_out
        popa
        pop es
        retf

; fxbuf -> page 0x0C RAM text (2D95:1402 / 1415); al != 0: also straight to the LCD
fx_out: push ax
        mov ax, DATA_SEG
        mov es, ax
        mov si, fxbuf
        mov di, FXPAGE_L1
        call cpy16
        mov di, FXPAGE_L2
        call cpy16
        pop ax
        or al, al
        jz .r
        mov al, 0x80          ; HD44780: line 1, 16 chars, line 2, 16 chars, cursor off
        call lcd_cmd
        mov si, fxbuf
        call lcd16
        mov al, 0xC0
        call lcd_cmd
        call lcd16
        mov al, 0x0C
        call lcd_cmd
.r:     ret

mark:   mov al, ' '           ; ah = field -> al = '>' if selected
        cmp ah, [cs:fcur]
        jne .m
        mov al, '>'
.m:     ret

itoa3:  push ax               ; ax = 0..999 -> 3 chars right-aligned at cs:di
        push bx
        push dx
        push ax
        mov bx, 10
        xor dx, dx
        div bx
        add dl, '0'
        mov [cs:di + 2], dl
        xor dx, dx
        div bx
        add dl, '0'
        mov [cs:di + 1], dl
        add al, '0'
        mov [cs:di], al
        pop ax
        cmp ax, 100
        jae .d
        mov byte [cs:di], ' '
        cmp ax, 10
        jae .d
        mov byte [cs:di + 1], ' '
.d:     pop dx
        pop bx
        pop ax
        ret

cpy16:  mov cx, 16
.c:     mov al, [cs:si]
        stosb
        inc si
        loop .c
        ret

lcd_cmd: push ax
        mov ah, al
        call PANEL_SEG:0      ; src/rosetta_panel.asm: LCD + the panel's copy
        pop ax
        ret
lcd16:  mov cx, 16            ; cs:si -> LCD data, si advanced
.l:     mov ah, [cs:si]
        call PANEL_SEG:3
        inc si
        loop .l
        ret

; ---------------------------------------------------------------------------------------------
; FX engine. Reg A function fn = one tap of the 65536-sample delay line (measured, see README):
;   select 0x80 = 0x0A00 | fn; 0x82 = Q15 gain, low 2 bits route (1 L, 0 R, 3 feedback); 0x84 = 2 - delay
; (2345:81B4/81E4 do the same from the int8 table at DS:6D00). Main-loop context only: nothing in the
; ISRs touches 0x80-0x8C (s2k_ui.py isrcheck), so a select + data pair can't be split.
%include "rosetta_tapdefs.inc"
MDEF      equ 13              ; a slot in the preset
P_NAME    equ 0               ; preset record: name[8], fbmax, nstatic, nmod, taps (5 B), slots (MDEF B)
P_FBMAX   equ 8
P_NST     equ 9
P_NMOD    equ 10
P_TAPS    equ 11

; al = fn, bx = gain word, cx = delay (samples, >= 2); keeps all registers
wtap:   push ax
        push dx
        mov ah, 0x0A
        mov dx, ax
        out 0x80, ax
        mov ax, bx
        out 0x82, ax
        mov ax, dx
        out 0x80, ax
        mov ax, 2
        sub ax, cx
        out 0x84, ax
        pop dx
        pop ax
        ret

; ax (unsigned) * bx % -> ax, saturating at 0xFFFF
scaleu: mul bx
        cmp dx, 100
        jae .max
        div word [cs:c100]
        ret
.max:   mov ax, 0xFFFF
        ret

; ax (signed) * bx % -> ax, saturating at +-32767 (keeps idiv from faulting)
scales: imul bx
        cmp dx, 0x31
        jg .pmax
        cmp dx, -0x32
        jl .nmax
        idiv word [cs:c100]
        ret
.pmax:  mov ax, 32767
        ret
.nmax:  mov ax, -32767
        ret

; program preset [cs:fxon] with TIME / FB / RATE: all 30 taps silent, static taps, then LFO slots
; (keepph = 1 keeps the running LFO phases, for parameter edits; it also skips the silencing: the taps already
; belong to this preset and get rewritten in place. Muting all 30 on every TIME / FB / RATE step was a dropout
; per wheel click, the "steppy crackle" on PLATE, hw report 0.28)
fx_apply:
        pusha
        cmp byte [cs:keepph], 0
        je .new
        cmp byte [cs:fxpend], 0   ; an edit while the old effect still fades: the new one will start with it
        je .now
        popa
        ret
.new:   cmp byte [cs:fxpend], 2   ; it has faded (fx_tick)
        je .now
        cmp byte [cs:wild], 0
        jne .now
        cmp byte [cs:fxhave], 0   ; nothing to fade
        je .now
        mov byte [cs:fxpend], 1
        mov byte [cs:fxbusy], 1
        call HI_SEG:0x0033        ; src/rosetta_tap.asm
        popa
        ret
.now:   mov byte [cs:fxpend], 0
        mov word [cs:nmods], 0    ; and fxbusy
        mov byte [cs:fresh], 1
        cmp byte [cs:keepph], 0
        je .mute
        cmp byte [cs:wild], 0     ; WILD: edits mute + rewrite like 0.28 (the stutter)
        jne .mute
        mov byte [cs:fresh], 0
        jmp .nz2
.mute:  mov al, 1
        xor bx, bx
        mov cx, 2
.z:     cmp al, 11
        je .zn
        call wtap
.zn:    inc al
        cmp al, 32
        jb .z
.nz2:   call presetptr
        mov dl, [cs:si + P_NST]
        mov dh, [cs:si + P_NMOD]
        mov al, dl
        or al, dh
        mov [cs:fxhave], al
        add si, P_TAPS
        mov ax, [cs:pfb]
        shl dl, 1                 ; bit 7: it has another effect's taps (REV HALL: the hall's), and they stay as they are there: its F is
        jnc .own                  ; the reversed chunks' own feedback (0.54: with F at 0 the first turn of TIME took the hall's tail away)
        mov si, [cs:si]
        mov ax, 100
.own:   shr dl, 1
        mov [cs:tfb], ax
        or dl, dl                 ; (still taps too: only the hi code's presets have them)
        jz .md
        mov al, [cs:fresh]
        xor al, 1
        call HI_SEG:0x002D        ; src/rosetta_tap.asm: they dip, move and come back instead of jumping
        mov byte [cs:fxbusy], 1
.st:    or dl, dl
        jz .md
        push dx
        mov ax, [cs:si + 3]   ; delay * TIME
        mov bx, [cs:ptime]
        call scaleu
        cmp ax, 2
        jae .d2
        mov ax, 2
.d2:    mov cx, ax
        mov ax, [cs:si + 1]   ; gain word; feedback taps * FB
        mov bx, ax
        and bl, 3
        cmp bl, 3
        jne .g
        and al, 0xFC
        mov bx, [cs:tfb]
        call scales
        and al, 0xFC
        or al, 3
.g:     mov bx, ax
        mov al, [cs:si]
        call HI_SEG:0x0030
        pop dx
        add si, 5
        dec dl
        jmp .st
.md:    push dx               ; (scaleu / scales clobber dx: keep the slot count)
        mov di, mslots
        mov cl, dh
.cp:    or cl, cl
        jz .cpd
        push cx
        mov ax, [cs:si]       ; fnE, fnO
        mov [cs:di + M_FNE], ax
        mov al, [cs:si + 2]
        mov [cs:di + M_ROUTE], al
        mov ax, [cs:si + 3]   ; gain (* FB on feedback slots)
        cmp byte [cs:si + 2], 3
        jne .mg
        mov bx, [cs:pfb]
        call scales
.mg:    mov [cs:di + M_TGAIN], ax
        mov ax, [cs:si + 5]   ; center, depth * TIME
        mov bx, [cs:ptime]
        call scaleu
        mov [cs:di + M_TCENTER], ax
        mov ax, [cs:si + 7]
        mov bx, [cs:ptime]
        cmp word [cs:si + 5], 512 ; CHORUS, TAPE: above TIME 100 the wobble stays as deep as at 100 (0.45: deeper = bigger steps, "chorus
        jb .dp                ; has it from 100T and up"). JUNO and FLANGER are shorter and keep theirs
        cmp bx, 100
        jbe .dp
        mov bx, 100
.dp:    call scaleu
        shl ax, 4             ; 1/16 samples
        mov [cs:di + M_TDEPTH], ax
        mov ax, [cs:si + 9]   ; phase increment * RATE
        mov bx, [cs:prate]
        call scaleu
        mov [cs:di + M_INC], ax
        cmp byte [cs:fresh], 0    ; an edit: slot_slew takes it there
        je .ed
        mov ax, [cs:di + M_TCENTER]
        mov [cs:di + M_CENTER], ax
        mov byte [cs:di + M_CFRAC], 0
        mov ax, [cs:di + M_TDEPTH]
        mov [cs:di + M_DEPTH], ax
        xor ax, ax                ; a new effect fades in; WILD is there at once
        cmp byte [cs:wild], 0
        je .fi
        mov ax, [cs:di + M_TGAIN]
.fi:    mov [cs:di + M_GAIN], ax
.ed:    cmp byte [cs:keepph], 0
        jne .kp
        mov ax, [cs:si + 11]
        mov [cs:di + M_PHASE], ax
.kp:    pop cx
        add si, MDEF
        add di, MSLOT
        dec cl
        jmp .cp
.cpd:   pop dx
        mov al, [TICK]
        mov [cs:lasttick], al
        mov [cs:nmods], dh
        or dh, dh             ; moving taps: only the hi code's presets have them
        jz .nomod
        xor cl, cl
        call HI_SEG:0x002A    ; src/rosetta_tap.asm
.nomod: popa
        ret

; main-loop wait (0FE4:000A..001B spins on the tick until 10 have passed): FX page wheel and the other small jobs. Returns AL = tick like the 2345:0A47 it replaces.
lfo_hook:
        call 0x2345:0x0A47
        push ax
        call fx_poll
        call pm_poll
        call rec_poll
        call PANEL_SEG:0x000F ; MIDI from the panel
        call LOAD_SEG:0x0000  ; hi code: loads it on the first tick, then runs its tick (src/rosetta_load.asm)
        pop ax
        retf

; 0FE4:019C, in the wait loop, 31 times a pass (was `lcall 2345:7FE7`): the moving taps get their turn on every OS tick
fx_tick:
        cmp word [cs:nmods], 0    ; (+ fxbusy)
        jne .go
        cmp byte [cs:sndon], 2    ; an effect's send fading in or out (0.48)
        jne .o
.go:
        push ax
        mov al, [TICK]
        mov ah, al
        sub al, [cs:lasttick]
        jz .n
        mov [cs:lasttick], ah
        pusha
        mov cl, al
        call HI_SEG:0x002A    ; src/rosetta_tap.asm
        popa
        cmp byte [cs:fxpend], 2   ; the old effect is silent: now the one that was picked
        jne .n
        call fx_apply
.n:     pop ax
.o:     jmp 0x2345:0x7FE7     ; its retf goes back to the loop

; ---------------------------------------------------------------------------------------------
fcur:     db 0                ; selected field
kdirty:   db 0                ; a note-on since the KEY field was drawn (send84)
fxclr:                        ; these 8 are 0 at every start (src/s2k_dragon.asm): SAVE System writes the RAM as it is, so with a
                              ; moving effect on the saved disk jumped into the hi code before that was there (0.54)
onfx:     db 0                ; FX page is showing (cleared by page0_hook on any mode entry)
wasfx:    db 0                ; ... and was showing when this mode entry started
mfx:      db 0                ; MFX page showing over the REC meter
sndon:    db 0                ; the voices' sends are WET's (wet_slew), not their programs'
nmods:    db 0                ; moving taps running (pairs)
fxbusy:   db 0                ; ... right after it: still taps on their way to a new TIME / FB
fxpend:   db 0                ; 1 = the old effect fades out, 2 = it has (set by tap_run)
fxhave:   db 0                ; the effect on now has taps
keepph:   db 0
wild:     db 0                ; WILD on the FX page: TIME / FB / RATE edits stutter (0.28 style)
fresh:    db 0                ; fx_apply: 1 = start over, 0 = the same taps, new values
lasttick: db 0
fxsendt:  db 128              ; WET as a send level, 0-128: where fxsendv is going
pwet:     dw 99                ; 99 = send 80h, the same as stock (0.34)
iwet:     dw 0                ; MFX IN (0-99): input into the FX, 0 = stock
isendv:   dw 0                ; its reg7 word1 for the input monitor voices (hi code reads it)
tfb:      dw 0                ; what the still taps' feedback is scaled with: F, but for REV HALL
ptime:    dw 100
pfb:      dw 0                 ; boot preset OFF has no feedback (fbmax 0)
prate:    dw 100
c100:     dw 100
fparam:   dw 0, pwet, ptime, pfb, prate
fmin:     dw 0, 0, 25, 0, 10
fmax:     dw 0, 99, 200, 0, 400           ; FB max is per preset (fbmax)
; (fxbuf, the page's 2 x 16 characters, lies at the end of rosetta_menu.asm)
mslots:   times 4 * MSLOT db 0

; FX bank: in the hi code (tools/fxbank.py -> build/hi_fx.inc), which sets fxhdr to it when it loads
; (MENU_SEG offsets past 0x1600 are hi RAM). Without it: OFF only.
fxhdr:    dw fx_fb
fx_fb:    dw fb_ptrs, fb_short, fb_short  ; preset_ptrs, fx_short, sintab
          db 1
fb_ptrs:  dw fb_off
fb_off:   db 'OFF     ', 0, 0, 0
fb_short: db ' OFF '
