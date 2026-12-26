; Resample (0.49): the S2000 records its own output (main out -> its record input, a cable) while it plays.
; Stock, three things stand in the way (docs/FINDINGS.md, "Resample groundwork"):
;  1 on the record page a MIDI note-on is only latched as the record trigger (2B9D:013A retf): the patch table
;    NOPs that retf, so the note is latched AND plays;
;  2 during a take the OS sits in its record loop: no MIDI, no SCSI (the panel), no voice update. rs_pump (from the
;    menu code's rec_wait, every pass of a step's DMA wait) runs one pass of the main loop's own work (0FE4:018D:
;    SCSI target, MIDI in, voice update, MIDI out, the moving taps) once per OS tick, plus the panel's MIDI mailbox;
;  3 the input's voices (0, 10h = the writers, 15h / 17h = the monitor) are free in the voice table, so notes would
;    take them: rs_in unhooks 10h, 15h and 17h from the voice order chain (DS:8230, "next voice" per voice) while the
;    input runs (from the input start's last step to the next input stop). Voice 0 is the chain's end, so notes only reach it when the 28 others are all busy.
; The panel starts and stops a take with key events in KEYEV (C2h = the REC key, 41h = ARM); a C2h during a take
; is turned into a REC press for the menu code's rec_track (rs_key), which ends a latched take there.

RS_CHAIN  equ 0x8230
RS_TICK   equ 0x73DA              ; ++ every 0.511 ms (rosetta_fx.asm TICK)
RS_KEYEV  equ 0x73D4              ; key event (rosetta_fx.asm KEYEV)
RS_PASS   equ 0x018D              ; 0FE4: one pass of the main loop's work (push cx ... pop cx / loop / ret)

; 0FE4:53CC, the input start's last step, was `lcall 2345:3078` (the chip into input mode). Not at 53BF: its
; `call 3D04` runs the input stop (5390) on the way, which would put the chain back at once (emulator 12-21).
rs_in:
        call 0x2345:0x3078
        pusha
        cmp byte [cs:rs_saved], 0
        jne .r                    ; already unhooked (input started twice)
        mov si, RS_CHAIN
        xor bx, bx
.cp:    mov al, [si + bx]         ; keep the chain as it is
        mov [cs:rs_chain + bx], al
        inc bx
        cmp bx, 32
        jb .cp
        mov byte [cs:rs_saved], 1
        mov al, 0x10
        call rs_unhook
        mov al, 0x15
        call rs_unhook
        mov al, 0x17
        call rs_unhook
.r:     popa
        retf

; voice al out of the chain: the voice that points at it points past it
rs_unhook:
        xor bx, bx
.f:     cmp [RS_CHAIN + bx], al
        je .h
        inc bx
        cmp bx, 32
        jb .f
        ret
.h:     mov ah, bl
        mov bl, al
        mov al, [RS_CHAIN + bx]
        mov bl, ah
        mov [RS_CHAIN + bx], al
        ret

; 0FE4:5390 (input stop), was `mov byte [7B58],0FFh`
rs_out:
        mov byte [0x7B58], 0xFF
        cmp byte [cs:rs_saved], 0
        je .r
        pusha
        xor bx, bx
.cp:    mov al, [cs:rs_chain + bx]
        mov [RS_CHAIN + bx], al
        inc bx
        cmp bx, 32
        jb .cp
        mov byte [cs:rs_saved], 0
        popa
.r:     retf

; from rec_wait (menu code), in a take's DMA wait: keeps every register and the flags
rs_pump:
        pushf
        pusha
        push ds
        push es
        xor ax, ax
        mov ds, ax
        call rs_abort
        cmp byte [RS_KEYEV], 0xC2    ; the panel (or the REC key) says stop: rs_key reports REC down a while
        jne .k
        mov byte [RS_KEYEV], 0
        mov byte [cs:rs_stop], 64
.k:     cmp byte [cs:rs_busy], 0
        jne .r
        mov al, [RS_TICK]         ; at most every 2 ticks (~1 ms); the main loop itself does far more passes
        mov ah, al
        sub al, [cs:rs_tick]
        cmp al, 2
        jb .r
        mov [cs:rs_tick], ah
        mov byte [cs:rs_busy], 1
        mov cx, 1
        push cs
        push .back
        push word RETF_0FE4
        jmp 0x0FE4:RS_PASS        ; its loop runs once, its ret lands on the retf
.back:  call PANEL_SEG:0x000F     ; MIDI from the panel's mailbox
        mov byte [cs:rs_busy], 0
.r:     pop es
        pop ds
        popa
        popf
        retf

; ABORT in the middle of a take (OG 12-26, 0.50C: a 54 s take wouldn't abort). The stock loop looks for the right
; soft key (41h) only between its 16 steps (0FE4:3B27 scans the keys, 3B2C reads them): 3.4 s apart on a 54 s take,
; so a press in between is lost. Here, on every DMA wait: the right soft key down (once it has been seen up in this
; take, so a held ARM press doesn't count) or a 41h from the panel -> 41h is left for the stock check, and this step
; ends now (nothing left of it: the same as rec_stop), so the stock abort (3B38) runs at once. Mono and stereo.
rs_abort:
        cmp byte [RS_KEYEV], 0x41
        je .go
        mov al, 0xDF              ; matrix row 5 (the right soft key), col 1, low = down
        out 0x52, al
        in al, 0x50
        test al, 2
        jz .dn
        mov byte [cs:rs_abup], 1
        ret
.dn:    cmp byte [cs:rs_abup], 0
        je .r
        mov byte [RS_KEYEV], 0x41
.go:    xor ax, ax
        mov [0x7A6E], ax
        mov [0x7A70], ax
        mov [0x7A72], ax
.r:     ret

; 0FE4:3AFD, the take starts (was `mov bl,1 / mov bh,0 / lcall 2345:09D5`). A take that started by itself (THRES,
; MIDI, GO) becomes a latched REC take for the menu code's rec_track, so REC (or the panel) can end it early.
; Stereo too since 0.51 (the cut only counts the OS's own DMA units, the same for both).
rs_start:
        push es
        push ax
        call kr_take              ; KEY REC: the key is the take's original pitch
        mov byte [cs:rs_stop], 0
        mov byte [cs:rs_abup], 0
        mov ax, MENU_SEG
        mov es, ax
        cmp byte [es:LO_hold], 0  ; REC started it: rec_armkey has set it all up
        jne .k
        xor ax, ax
        mov [es:LO_armed], al     ; (as rec_armkey on REC: the next arm starts clean)
        mov [es:LO_dfirst], al
        mov [es:LO_stopping], al
        mov [es:LO_dbytes], ax
        mov [es:LO_dbytes + 2], ax
        mov byte [es:LO_hold], 1
        mov byte [es:LO_phase], 2 ; latched
.k:     pop ax
        pop es
        mov bx, 1
        call 0x2345:0x09D5
        retf

; rec_track's REC key read (was `in al,50h`): bit 1 low = down
rs_key:
        in al, 0x50
        call kr_watch             ; KEY REC: the next key or the end of the sound ends the take
        jc .dn
        cmp byte [cs:rs_stop], 0
        je .r
        dec byte [cs:rs_stop]
.dn:    and al, 0xFD
.r:     retf

rs_saved: db 0
rs_busy:  db 0
rs_tick:  db 0
rs_stop:  db 0
rs_abup:  db 0
rs_chain: times 32 db 0

; ---------------------------------------------------------------------------------------------
; ON-BOARD RESAMPLE (12-21, no cable): the S2000 records itself. The voices' FX sends land in the chip's delay line
; (sample RAM words 0-FFFF, written where reg A fn 0 says); every 512 new words are copied (REV's sample-RAM DMA,
; clean under notes on hw) one after another into free sample memory, from its start ([753D]) on. At the end the
; stock make-a-sample routine (0FE4:3089, the same one a take ends with) files a header there: a mono, unlooped
; sample "RESAMPLE nn". On hw (049T lab, 2 s under a 6-note chord): worst lag 858 words of the 65536, seamless joins.
; What it records: the send mix before the effect (taps' feedback included), mono. The line hard-clips (flat at
; +-32767), so the send is held at rsm_lvl (half = -6 dB) while it records, then given back.
; The panel finds rsm_blk through the hi header's +5E and talks to it with lab pokes / peeks:
;   +0 cmd    1 = start, 2 = stop (the hi code takes it and writes 0)
;   +1 state  0 idle, 1 recording, 2 made, 3 too short / failed (nothing made), 4 can't start
;   +2 level  send while recording, 0-128 (128 = the stock S2000 send, hot: it clips with a few notes stacked)
;   +3 why    4: 1 SAMPLE page, 2 REV on, 3 no room / too many samples; 3: 1 lapped, 2 3089 refused
;   +4 dd     words recorded
;   +8 dd     at most (0 = all the free memory, up to 5 min)
;   +C db     the new sample's index (state 2)
;   +D db     its number in the name (RESAMPLE nn), counts up
; Runs from the hi tick, never on the SAMPLE page (the OS's own recording uses the same DMA).
RSC_SL    equ 512
RSM_MIN   equ 0x3000              ; at least 0.28 s, or nothing is made
RSM_HDR   equ 0x87A0              ; the stock new-sample header (3089 files it)

rsm_blk:
rsm_cmd:   db 0
rsm_state: db 0
rsm_lvl:   db 64
rsm_why:   db 0
rsm_words: dd 0
rsm_max:   dd 0
rsm_new:   db 0
rsm_num:   db 1

rsm_run:
        mov al, [cs:rsm_cmd]
        or al, al
        jz .run
        mov byte [cs:rsm_cmd], 0
        cmp al, 1
        jne .c2
        cmp byte [cs:rsm_state], 1
        je .run
        call rsm_start
        jmp .run
.c2:    cmp al, 2
        jne .run
        cmp byte [cs:rsm_state], 1
        jne .run
        jmp rsm_end
.run:   cmp byte [cs:rsm_state], 1
        jne .r
        mov cx, 3                 ; at most 3 slices a pass (passes come 2.5-10 ms apart: 110-440 samples)
.l:     push cx
        call 0x2345:0x3294
        sub ax, [cs:rsc_cap]
        cmp ax, 0xC000            ; the line lapped us (a disk load blocked the main loop): keep what we have
        jae .lost
        cmp ax, RSC_SL
        jb .wait
        call rsc_slice
        add word [cs:rsm_words], RSC_SL
        adc word [cs:rsm_words + 2], 0
        pop cx
        dec word [cs:rsc_left]
        jz rsm_end
        loop .l
.r:     ret
.wait:  pop cx
        ret
.lost:  pop cx
        mov byte [cs:rsm_why], 1
        jmp rsm_end

rsm_start:
        mov byte [cs:rsm_why], 1
        cmp byte [0x762B], 4
        je .no
        mov byte [cs:rsm_why], 2
        cmp byte [cs:rv_act], 0   ; REV uses the same scratch and send patch
        jne .no
        mov byte [cs:rsm_why], 3
        cmp byte [0x74F6], 0xFE   ; 3089 takes up to 254
        jae .no
        mov ax, [0x7545]          ; free words, less a margin; at most 5 min
        mov dx, [0x7547]
        sub ax, 0x1000
        sbb dx, 0
        jb .no
        cmp dx, 0xC9              ; 300 s = 13230000 = C9DEB0h
        jb .f1
        ja .f0
        cmp ax, 0xDEB0
        jbe .f1
.f0:    mov ax, 0xDEB0
        mov dx, 0xC9
.f1:    mov bx, [cs:rsm_max]      ; the panel's limit, if lower
        mov cx, [cs:rsm_max + 2]
        mov si, bx
        or si, cx
        jz .f2
        cmp cx, dx
        ja .f2
        jb .f3
        cmp bx, ax
        jae .f2
.f3:    mov ax, bx
        mov dx, cx
.f2:    mov cx, RSC_SL            ; -> slices
        div cx
        cmp ax, RSM_MIN / RSC_SL
        jb .no
        mov [cs:rsc_left], ax
        mov ax, [0x753D]          ; the free memory's start: 3089 puts the new sample there
        mov [cs:rsc_dst], ax
        mov al, [0x753F]
        xor ah, ah
        mov [cs:rsc_dst + 2], ax
        xor ax, ax
        mov [cs:rsm_words], ax
        mov [cs:rsm_words + 2], ax
        mov byte [cs:rsm_why], al
        call 0x2345:0x3294
        and ax, ~(RSC_SL - 1)
        mov [cs:rsc_cap], ax
        push es
        mov ax, MENU_SEG
        mov es, ax
        mov ax, [es:LO_fxsend + 6] ; voices send into the line even with FX OFF (as REV does)
        cmp al, 0x74
        jne .s
        mov [cs:rsc_je], ax
        mov word [es:LO_fxsend + 6], 0x9090
.s:     mov al, [es:LO_fxsendt]   ; the send while recording: FX on, the slew takes it there; FX OFF, set at once
        mov [cs:rsm_ost], al
        mov ax, [es:LO_fxsendv]
        mov [cs:rsm_osv], ax
        mov al, [cs:rsm_lvl]
        cmp al, 128
        jbe .l1
        mov al, 128
.l1:    mov [es:LO_fxsendt], al
        xor ah, ah
        mov cl, 8
        shl ax, cl
        neg ax                    ; -(lvl * 16) << 4 | 0Fh
        or al, 0x0F
        mov [es:LO_fxsendv], ax
        pop es
        mov byte [cs:rsm_state], 1
        ret
.no:    mov byte [cs:rsm_state], 4
        ret

rsm_end:                          ; give the send back, then file the sample
        push es
        mov ax, MENU_SEG
        mov es, ax
        mov ax, [cs:rsc_je]
        or ax, ax
        jz .s
        mov [es:LO_fxsend + 6], ax
        mov word [cs:rsc_je], 0
.s:     mov al, [cs:rsm_ost]
        mov [es:LO_fxsendt], al
        mov ax, [cs:rsm_osv]
        mov [es:LO_fxsendv], ax
        pop es
        mov word [cs:rsc_left], 0
        mov byte [cs:rsm_state], 3
        cmp word [cs:rsm_words + 2], 0
        jne .mk
        cmp word [cs:rsm_words], RSM_MIN
        jb .r
.mk:    pusha
        push es
        push ds
        mov ax, cs                ; the stock take's header, then ours
        mov ds, ax
        xor ax, ax
        mov es, ax
        mov si, rsm_tmpl
        mov di, RSM_HDR
        mov cx, 192
        cld
        rep movsb
        pop ds
        push ds
        mov al, [cs:rsm_num]      ; RESAMPLE nn
        aam                       ; ah = tens, al = ones
        mov [RSM_HDR + 12], ah
        mov [RSM_HDR + 13], al
        mov ax, [cs:rsm_words]
        mov dx, [cs:rsm_words + 2]
        mov [RSM_HDR + 0x22], ax  ; the end
        mov [RSM_HDR + 0x24], dx
        add ax, 1
        adc dx, 0
        mov [RSM_HDR + 0x1A], ax  ; length + 1 (as the stock take writes it)
        mov [RSM_HDR + 0x1C], dx
        mov ax, [cs:rsm_words]    ; the (unused) loop points at 3/4, as stock
        mov dx, [cs:rsm_words + 2]
        mov bx, ax
        mov cx, dx
        shr cx, 1
        rcr bx, 1
        shr cx, 1
        rcr bx, 1
        sub ax, bx
        sbb dx, cx
        and al, 0xC0
        mov bx, RSM_HDR + 0x26
        mov cx, 4
.lp:    mov [bx], ax
        mov [bx + 2], dx
        add bx, 12
        loop .lp
        mov al, [0x7639]          ; the selection stays (programs that follow it would play the new sample)
        mov [cs:rsm_sel], al
        mov byte [cs:rsm_why], 2
        push cs
        push word .back
        push word RETF_0FE4
        jmp 0x0FE4:0x3089         ; near: its ret lands on the retf, CF = refused
.back:  jc .x
        mov al, [0x74F6]
        dec al
        mov [cs:rsm_new], al
        inc byte [cs:rsm_num]
        cmp byte [cs:rsm_num], 100
        jb .n
        mov byte [cs:rsm_num], 1
.n:     mov byte [cs:rsm_why], 0
        mov byte [cs:rsm_state], 2
.x:     mov al, [cs:rsm_sel]
        mov [0x7639], al
        pop ds
        pop es
        popa
.r:     ret

rsm_ost:  db 0
rsm_osv:  dw 0
rsm_sel:  db 0
rsm_tmpl:                         ; the stock 1 s mono take's header (emulator 12-21), named RESAMPLE 01, no loop (+13 = 2)
        db 0x03, 0x01, 0x3C, 0x1C, 0x0F, 0x1D, 0x0B, 0x17, 0x1A, 0x16, 0x0F, 0x0A, 0x00, 0x01, 0x0A, 0x80
        db 0x01, 0x00, 0x00, 0x02, 0x00, 0x00, 0x70, 0xB9, 0x01, 0x00, 0x45, 0xAC, 0x00, 0x00, 0xD0, 0x07
        db 0x00, 0x00, 0x44, 0xAC, 0x00, 0x00, 0x00, 0x81, 0x00, 0x00, 0x00, 0x00, 0x2C, 0x03, 0x00, 0x00
        db 0x0F, 0x27, 0x00, 0x81, 0x00, 0x00, 0x00, 0x00, 0x2C, 0x03, 0x00, 0x00, 0x00, 0x00, 0x00, 0x81
        db 0x00, 0x00, 0x00, 0x00, 0x2C, 0x03, 0x00, 0x00, 0x00, 0x00, 0x00, 0x81, 0x00, 0x00, 0x00, 0x00
        db 0x2C, 0x03, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
        db 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
        db 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
        db 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x44, 0xAC, 0x00, 0x00, 0x00, 0x00
        db 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
        db 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
        db 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00

; one slice: line[cap, cap + SL) -> LABBUF -> dst
rsc_slice:
        push word [0x78E4]
        push word [0x78E6]
        mov ax, [cs:rsc_cap]
        mov [0x78E4], ax
        mov word [0x78E6], 0
        mov cx, RSC_SL
        mov dx, LABBUF
        xor di, di
        call 0x2345:0x1AA0
        mov ax, [cs:rsc_dst]
        mov [0x78E4], ax
        mov ax, [cs:rsc_dst + 2]
        mov [0x78E6], ax
        mov cx, RSC_SL
        mov dx, LABBUF
        xor si, si
        call 0x2345:0x1AC8
        pop word [0x78E6]
        pop word [0x78E4]
        add word [cs:rsc_cap], RSC_SL
        add word [cs:rsc_dst], RSC_SL
        adc word [cs:rsc_dst + 2], 0
        ret

; lab mailbox cmd 1: read sample RAM (addr, count <= 2048 words) into LABBUF:0 (not on the SAMPLE page)
rsc_cmd:
        cmp byte [0x762B], 4
        je .no
        cmp byte [cs:rsm_state], 1
        je .no
        cmp word [cs:mb_count], 2048
        ja .no
        push word [0x78E4]
        push word [0x78E6]
        mov ax, [cs:mb_addr]
        mov [0x78E4], ax
        mov ax, [cs:mb_addr + 2]
        mov [0x78E6], ax
        mov cx, [cs:mb_count]
        mov dx, LABBUF
        xor di, di
        call 0x2345:0x1AA0
        pop word [0x78E6]
        pop word [0x78E4]
        mov word [cs:mb_res], 0
        ret
.no:    mov word [cs:mb_res], 0xFFFF
        ret

rsc_dst:  dd 0
rsc_cap:  dw 0
rsc_left: dw 0
rsc_je:   dw 0
