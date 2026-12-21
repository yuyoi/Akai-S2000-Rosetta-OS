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

; 0FE4:3AFD, the take starts (was `mov bl,1 / mov bh,0 / lcall 2345:09D5`). A take that started by itself (THRES,
; MIDI) becomes a latched REC take for the menu code's rec_track, so REC (or the panel) can end it early. Mono only.
rs_start:
        push es
        push ax
        mov byte [cs:rs_stop], 0
        mov ax, MENU_SEG
        mov es, ax
        cmp byte [es:LO_hold], 0  ; REC started it: rec_armkey has set it all up
        jne .k
        cmp byte [0x7500], 0      ; stereo takes run their whole length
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
        cmp byte [cs:rs_stop], 0
        je .r
        dec byte [cs:rs_stop]
        and al, 0xFD
.r:     retf

rs_saved: db 0
rs_busy:  db 0
rs_tick:  db 0
rs_stop:  db 0
rs_chain: times 32 db 0

; ---------------------------------------------------------------------------------------------
; On-board resample, lab test (12-21): no cable. The voices' FX sends land in the chip's delay line (sample RAM
; words 0-FFFF, written where reg A fn 0 says); REV already copies it out in 512-word slices with the OS's
; sample-RAM DMA while notes play (clean on hw). Here the slices go one after another to a destination.
; Lab mailbox: cmd 8 = start (addr = destination word address, count = slices of 512), cmd 9 = stop,
; cmd 1 = read sample RAM (addr, count <= 2048 words) into LABBUF:0. Runs from the hi tick off the SAMPLE page
; only (the OS's own recording uses the same DMA). res after 8 / 9 = slices left; rsc_err / rsc_lag for the lab.
RSC_SL    equ 512

rsc_cmd:
        cmp byte [0x762B], 4
        je .no
        cmp al, 1
        je .rd
        cmp al, 8
        je .go
        cmp al, 9
        jne .no
        call rsc_stop
        jmp .res
.go:    cmp byte [cs:rv_act], 0   ; REV uses the same scratch and send patch
        jne .no
        cmp word [cs:rsc_left], 0
        jne .no
        mov ax, [cs:mb_addr]
        mov [cs:rsc_dst], ax
        mov ax, [cs:mb_addr + 2]
        mov [cs:rsc_dst + 2], ax
        mov byte [cs:rsc_err], 0
        mov word [cs:rsc_lag], 0
        call 0x2345:0x3294
        and ax, ~(RSC_SL - 1)
        mov [cs:rsc_cap], ax
        push es                   ; voices send into the line even with FX OFF (as REV does)
        mov ax, MENU_SEG
        mov es, ax
        mov ax, [es:LO_fxsend + 6]
        cmp al, 0x74
        jne .s
        mov [cs:rsc_je], ax
        mov word [es:LO_fxsend + 6], 0x9090
.s:     pop es
        mov ax, [cs:mb_count]
        mov [cs:rsc_left], ax
.res:   mov ax, [cs:rsc_left]
        mov [cs:mb_res], ax
        ret
.rd:    cmp word [cs:rsc_left], 0
        jne .no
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

rsc_stop:
        mov word [cs:rsc_left], 0
        push es
        mov ax, MENU_SEG
        mov es, ax
        mov ax, [cs:rsc_je]
        or ax, ax
        jz .s
        cmp byte [cs:rv_act], 0
        jne .s
        mov [es:LO_fxsend + 6], ax
        mov word [cs:rsc_je], 0
.s:     pop es
        ret

rsc_run:
        cmp word [cs:rsc_left], 0
        je .r
        mov cx, 3                 ; at most 3 slices a pass (passes come 2.5-10 ms apart: 110-440 samples)
.l:     push cx
        call 0x2345:0x3294
        sub ax, [cs:rsc_cap]
        cmp ax, [cs:rsc_lag]
        jb .m
        mov [cs:rsc_lag], ax
.m:     cmp ax, 0xC000            ; the line lapped us (a disk load blocked the main loop): stop, flag it
        jae .lost
        cmp ax, RSC_SL
        jb .wait
        call rsc_slice
        pop cx
        cmp word [cs:rsc_left], 0
        je rsc_stop
        loop .l
.r:     ret
.wait:  pop cx
        ret
.lost:  pop cx
        mov byte [cs:rsc_err], 1
        jmp rsc_stop

rsc_slice:                        ; line[cap, cap + SL) -> LABBUF -> dst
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
        dec word [cs:rsc_left]
        ret

rsc_dst:  dd 0
rsc_cap:  dw 0
rsc_left: dw 0
rsc_lag:  dw 0
rsc_je:   dw 0
rsc_err:  db 0
