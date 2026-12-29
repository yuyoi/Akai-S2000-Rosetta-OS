; The colour panel's side of the S2000 (0.36): a copy of everything written to the 16x2 LCD, and a mailbox for MIDI,
; both over the OS's own SCSI target (it answers INQUIRY and the remote command 20h on its ID, 6 from the factory).
; Lives at PANEL_SEG:0000 (linear 0x3E480), between the boot dragon and the menu code. The dragon's private stack
; starts at 0x3EA00 and stays far above us.
;
; mkbaby.py patches here:
;  - every LCD write in the OS (in al,62h / test / jnz / push ax / pop ax / mov al,ah / out 62h or 60h): +0 and +3, AH = byte
;  - every LCD read (... / in al,60h): +6, AL = the character. Works without an LCD, so a popup puts the text back.
;  - 0FE4:BE58, INQUIRY's copy of 36 bytes to 0:81CA: +9. CDB byte 1 = 12h (an INQUIRY never has that) asks for ours:
;      byte 2 = 0: 'R', change counter, cursor (bit 7 on, 6 blink, 4 second line, 3-0 column), 32 characters, MIDI queue used
;      byte 2 = 1: the 8 custom characters, 1-4 / = 2: 5-8 (32 bytes each, 8 rows per character)
;      byte 2 = 4: the effect's settings (src/rosetta_fxpage.asm); first byte 0 = not loaded yet
;      byte 2 = 3: mode, page, [762D], [762E], Rosetta's version (2 bytes), its letter
;      byte 2 >= 5 (0.49J): 36 bytes of 2D95:xxyy, yy = byte 2, xx = byte 3. Read only: the voice table (2D95:9F80, 32 x 1BCh)
;      for the panel's scope (+0A channel, +0B key, +10C envelope stage, +128 loudness 0-3FFF). Low byte 0-4 can't be asked.
;  - 0FE4:BEFE, remote command 20h after its 5 data bytes: +C. CDB byte 1 = 13h = two MIDI messages, 3 bytes each,
;      CDB 2-4 and data 0-2 (first byte 0 = none).
; +F, every main-loop tick (lfo_hook, DS = 0): plays the mailbox when the MIDI IN plug is between two messages, and puts
; that parser's state back, so a keyboard on MIDI IN and the pads work at the same time.
; +12 / +15 (0.37): the OS's own MIDI over SCSI, command 09h, made the MIDI IN plug deaf while it was on. Now
;  - 0FE4:0CC8 (a byte from the plug, in its interrupt): +12 keeps it when 09h is on,
;  - 0FE4:BC27 (09h itself): +15 remembers where the plug's parser was at "on", and at "off" puts that back and the kept
;    bytes into the OS's input ring. So SysEx over SCSI in short visits costs a keyboard a few ms, and no notes.
        cpu 186
        bits 16
        org 0

CDB       equ 0x820C
BUF       equ 0x81CA
RETF_0FE4 equ 0x9962
PARSE     equ 0x6076          ; 0FE4: one MIDI byte in AL (near)
SKIP      equ 0xBF61          ; 0FE4: a ret
MQ        equ 48              ; mailbox, bytes

        jmp near w_cmd        ; +0
        jmp near w_dat        ; +3
        jmp near r_dat        ; +6
        jmp near inq          ; +9
        jmp near box          ; +C
        jmp near play         ; +F
        jmp near keep         ; +12
        jmp near switch       ; +15

info:   db 'R'
gen:    db 0
cur:    db 0
text:   times 32 db ' '
used:   db 0
cg:     times 64 db 0
ac:     db 0                  ; the LCD's address counter
cgm:    db 0                  ; 1 = it points into the custom characters
ctl:    db 0                  ; last display control command
box_in: dw 0
box_out: dw 0
q:      times MQ db 0

w_cmd:  call LOAD_SEG:LCD_WAIT
        mov al, ah
        out 0x62, al
        push bx
        call cmd
        jmp short wdone
w_dat:  call LOAD_SEG:LCD_WAIT
        mov al, ah
        out 0x60, al
        push bx
        call where
        mov [cs:bx], al
        call next
wdone:  inc byte [cs:gen]
        pop bx
        test al, 0            ; CF = 0, ZF = 1 like the stock busy poll
        retf
r_dat:  call LOAD_SEG:LCD_WAIT
        in al, 0x60           ; keeps a real LCD's counter in step
        push bx
        call where
        mov al, [cs:bx]
        call next
        pop bx
        test ah, 0
        retf

; bx = where the next character lives (a spare byte for the columns nobody sees)
where:  mov bl, [cs:ac]
        xor bh, bh
        cmp byte [cs:cgm], 0
        jne .cg
        test bl, 0x40
        jz .l1
        sub bl, 0x30          ; 0x40.. -> 0x10..
        cmp bl, 0x20
        jmp short .c
.l1:    cmp bl, 0x10
.c:     jae .off
        add bx, text
        ret
.off:   mov bx, spare
        ret
.cg:    and bl, 63
        add bx, cg
        ret
spare:  db ' '

next:   mov bl, [cs:ac]
        inc bl
        cmp byte [cs:cgm], 0
        jne .cg
        cmp bl, 0x28
        jne .a
        mov bl, 0x40
.a:     cmp bl, 0x68
        jne .s
        xor bl, bl
        jmp short .s
.cg:    and bl, 63
.s:     mov [cs:ac], bl
        ret

cmd:    mov bl, al
        test bl, 0x80
        jnz .dd
        test bl, 0x40
        jnz .cgs
        cmp bl, 1
        je .clr
        cmp bl, 4
        jb .home
        cmp bl, 8
        jb .r
        cmp bl, 0x10
        jae .r
        mov [cs:ctl], bl
.r:     ret
.clr:   mov bx, text
.cl:    mov byte [cs:bx], ' '
        inc bx
        cmp bx, text + 32
        jb .cl
.home:  mov bl, 0x80
.dd:    and bl, 0x7F
        mov [cs:ac], bl
        mov byte [cs:cgm], 0
        ret
.cgs:   and bl, 63
        mov [cs:ac], bl
        mov byte [cs:cgm], 1
        ret

; INQUIRY: 36 bytes to 0:81CA. Stock: from 0:6B00. DS = ES = 0.
inq:    mov di, BUF
        mov cx, 36
        cmp byte [CDB + 1], 0x12
        je .ours
        mov si, 0x6B00
        rep movsb
        retf
.ours:  mov al, [CDB + 2]
        cmp al, 4
        je .fx
        push ds
        cmp al, 5
        jae .pk
        cmp al, 3
        je .st
        mov si, cg
        cmp al, 1
        je .go
        mov si, cg + 32
        cmp al, 2
        je .go
        mov al, [cs:ac]       ; the cursor, in one byte
        mov ah, al
        and al, 0x0F
        test ah, 0x40
        jz .c1
        or al, 0x10
.c1:    cmp byte [cs:cgm], 0
        jne .c3
        test ah, 0x30
        jnz .c3               ; off the screen
        test byte [cs:ctl], 2
        jz .c2
        or al, 0x80
.c2:    test byte [cs:ctl], 1
        jz .c3
        or al, 0x40
.c3:    mov [cs:cur], al
        mov ax, [cs:box_in]
        sub ax, [cs:box_out]
        mov [cs:used], al
        mov si, info
.go:    push cs
        pop ds
        rep movsb
        pop ds
        retf
.st:    mov si, 0x762B
        movsw
        movsw
        mov ax, VERSION_W
        stosw
        mov al, LINE_CH       ; 'C' = the colour line
        stosb
        pop ds
        retf

.pk:    mov si, [CDB + 2]     ; read only, so any address is harmless
        push 0x2D95
        pop ds
        rep movsb
        pop ds
        retf

.fx:    push LOAD_SEG
        pop ds
        cmp byte [3], 1       ; is the hi code in and running? (src/rosetta_load.asm)
        mov cx, 0             ; like a finished rep movsb
        mov ds, cx
        mov [BUF], cl
        jne .fr
        call 0x4000:0x0036    ; fx_page, src/rosetta_fxpage.asm
.fr:    retf

; remote command 20h: DS = ES = 0, its data is at 0:81CA. Stock: mov si,81CA / lodsb / test al,40h.
box:    cmp byte [CDB + 1], 0x13
        je .ours
        mov si, BUF
        lodsb
        test al, 0x40
        retf
.ours:  mov si, CDB + 2
        call put3
        mov si, BUF
        call put3
        push bp
        mov bp, sp
        mov word [bp + 2], SKIP     ; nothing more to do for the stock code
        pop bp
        retf

put3:   cmp byte [si], 0x80
        jb .r
        mov bx, [cs:box_in]
        mov ax, bx
        sub ax, [cs:box_out]
        cmp ax, MQ - 3
        ja .r                 ; full: drop it (the panel looks at `used`)
        mov cx, 3
.l:     lodsb
        push bx
        call qat
        mov [cs:bx], al
        pop bx
        inc bx
        loop .l
        mov [cs:box_in], bx
.r:     ret
; bx = running count -> bx = its place in q (clobbers nothing else)
qat:    push ax
        push dx
        mov ax, bx
        xor dx, dx
        mov bx, MQ
        div bx
        mov bx, dx
        add bx, q
        pop dx
        pop ax
        ret

play:   mov ax, [cs:box_in]
        cmp ax, [cs:box_out]
        je .r
        mov al, [0x73DA]            ; 0.53: up to 4 at once, then one per 2 OS ticks (0.511 ms each), like a MIDI
        mov ah, al                  ; cable. ptick = when the next may go. (The late notes of 8 at once on hw 12-29
        sub al, [cs:ptick]          ; were the test program's 6-note polyphony, voices 20-31, not this; kept anyway)
        cmp al, 0xFE
        jae .r                      ; 1-2 ticks early: not yet
        cmp al, 6
        jbe .go
        sub ah, 6                   ; quiet for a while (or the counter went round): a budget of 4, no more
        mov [cs:ptick], ah
.go:    add byte [cs:ptick], 2
        cmp byte [0x7DF2], 0        ; the OS is inside its own MIDI input
        jne .r
        test byte [0x7BD3], 6       ; MIDI IN is in the middle of a SysEx
        jnz .r
        mov al, [0x7BD4]            ; data bytes it still waits for
        or al, al
        jz .idle                    ; no running status
        mov ah, [0x7BD5]
        and ah, 0xE0
        cmp ah, 0xC0
        mov ah, 1
        je .n
        inc ah
.n:     cmp al, ah
        jne .r                      ; in the middle of a message
.idle:  pusha
        push es
        xor ax, ax
        mov es, ax
        push word [0x7BD3]
        push word [0x7BD5]
        mov byte [0x7DF2], 1
        mov cx, 3
.b:     mov bx, [cs:box_out]
        inc word [cs:box_out]
        call qat
        mov al, [cs:bx]
        cmp cx, 1
        jne .send
        mov ah, [0x7BD5]            ; program change, aftertouch: one data byte, the third is padding
        and ah, 0xE0
        cmp ah, 0xC0
        je .skip
.send:  push cx
        push cs                     ; near call into 0FE4: its ret lands on a retf there, that one comes back here
        push word .back
        push word RETF_0FE4
        jmp 0x0FE4:PARSE
.back:  pop cx
        xor ax, ax
        mov ds, ax
        mov es, ax
.skip:  loop .b
        mov byte [0x7DF2], 0
        pop word [0x7BD5]
        pop word [0x7BD3]
        pop es
        popa
        jmp near play               ; the next one, if the budget allows
.r:     retf

; ---- MIDI IN while MIDI over SCSI is on (DS = 0 in both)
KQN     equ 176                     ; bytes: 56 ms of a full MIDI cable (0.53: was 200, room for the pacing)
; interrupt: al = a byte from the plug. ZF = 1: the OS takes it as always, 0: we have it
keep:   test byte [0x7576], 1
        jz .r
        push bx
        mov bx, [cs:kn]
        cmp bx, KQN
        jae .f
        inc word [cs:kn]
        mov [cs:kq + bx], al
.f:     pop bx
        test byte [0x7576], 1
.r:     retf

; al = 0 off / 1 on. Stock: mov [7576],al / or al,al
switch: cmp al, [0x7576]
        je .done
        cmp byte [0x7DF2], 0        ; inside its own MIDI input (it waits for its answer to be fetched): leave it alone
        jne .done
        pusha
        push es
        xor cx, cx
        mov es, cx
        cld
        push ax
.d:     cli                         ; from "nothing left" to the switch itself no byte may slip in between
        mov bx, [0x73A2]            ; what came in before this, first
        cmp bx, [0x73A0]
        je .e
        sti
        mov byte [0x7DF2], 1
        mov al, [bx]
        inc bl
        mov [0x73A2], bx
        push cs
        push word .back
        push word RETF_0FE4
        jmp 0x0FE4:PARSE
.back:  xor ax, ax
        mov ds, ax
        mov es, ax
        mov byte [0x7DF2], 0
        jmp .d
.e:     pop ax
        mov si, 0x7BD3              ; the parser: flags, data bytes to come, running status, first data byte
        mov di, ks
        mov cx, 5
        or al, al
        jz .off
.s:     mov al, [si]
        mov [cs:di], al
        inc si
        inc di
        loop .s
        mov [cs:kn], cx
        mov byte [0x7576], 1
        jmp .x
.off:   mov al, [cs:di]
        mov [si], al
        inc si
        inc di
        loop .off
        cli
        mov byte [0x7576], 0        ; from here the plug writes into the ring itself, behind these
        mov si, kq
        mov cx, [cs:kn]
        jcxz .x
        mov bx, [0x73A0]
.p:     mov al, [cs:si]
        mov [bx], al
        inc si
        inc bl
        loop .p
        mov [0x73A0], bx
        mov [cs:kn], cx
.x:     sti
        pop es
        popa
.done:  mov [0x7576], al
        or al, al
        retf

ptick:  db 0
kn:     dw 0
ks:     times 5 db 0
kq      equ $                       ; after us: the boot dragon's stack, free once the OS runs
