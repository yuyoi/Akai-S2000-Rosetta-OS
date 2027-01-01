; KEY REC (12-25, his idea: "press ARM, say boop 15 times, press 14 keys, get 14 samples"). Included by rosetta_hi.asm.
;
; ARM on the sampling screen, then hit a MIDI key: the take starts, and when it ends the new sample sits on THAT key,
; at its real pitch, in a program of its own ("KEY REC nnn", one key per keygroup). The S2000 arms itself again, so
; the next key + the next sound make the next sample. A sound with no key before it is not recorded. Leave the
; sampling screen (HOME, any mode key) to end it; coming back makes a new program.
;
; Built on stock parts (emulator 12-25, docs/FINDINGS.md "KEY REC"):
;  - the record page's own MIDI trigger: a note-on there sets [7A86] bit 1 and [7BE8] = the note (2B9D:0131); in the
;    armed loop (0FE4:3ADE) start type MIDI ([7502] = 1) starts the take on it. kr_arm: the first key of an arm turns
;    the start type to MIDI for the session (THRES would also start on a sound with no key), given back after;
;  - the take: rs_start makes it a latched take (the menu code's rec_track), kr_watch ends it: the next key, or
;    ~0.25 s under 1/8 of its loudest part (mono; stereo takes run their length or to the next key);
;  - the end of a kept take (0FE4:3CE7): kr_end flags it instead of the menu code's "go to EDIT SAMPLE";
;  - kr_file (hi tick, main loop): names the sample "KRnnn C#3" (unique), original pitch = the key, then the program:
;    the first take makes it from the OS's own TEST PROGRAM templates, filed the way 0FE4:3035 files a staged program
;    (straight into two free pool blocks: its staging at A0D0 is inside the record DMA ring), later ones copy a keygroup with the stock COPY (0FE4:31EA, EDIT PROGRAM's "NO OF
;    KGRPS / COPY"); the same key again = its keygroup gets the new sample. Zones link by name (0FE4:22F3). The
;    program gets a free program number and becomes the selected one, so only it plays. Then ARM again.

KR_FLAG   equ 0x7A86              ; bit 0 = the record page takes a note as the trigger, bit 1 = one came
KR_NOTE   equ 0x7BE8              ; ... the note
KR_STYPE  equ 0x7502              ; REC start type: 0 THRES, 1 MIDI
KR_NHDR   equ 0x87A0              ; the new sample's header (its +2 = original pitch)
KR_EDPR   equ 0x7635              ; the edited program (FTAB index)
KR_EDKG   equ 0x7674              ; ... its keygroup
KR_NSMP   equ 0x74F6              ; samples in memory
KR_CURS   equ 0x7639              ; the current sample
KR_QUIET  equ 0x5600              ; DMA bytes under 1/8 of the peak = the sound is over (0.25 s mono 44.1 kHz)
KR_FLOOR  equ 0x0200              ; a peak under this (-36 dBFS) hasn't started yet

; 0FE4:3ADE in the armed loop (was `test byte [7A86],2`): a key came -> KEY REC; ZF as the stock test leaves it
kr_arm:
        test byte [KR_FLAG], 2
        jz .r
        cmp byte [cs:kr_on], 0
        jne .t
        push ax
        mov byte [cs:kr_on], 1
        mov al, 1
        xchg al, [KR_STYPE]
        mov [cs:kr_styp], al
        pop ax
.t:     test byte [KR_FLAG], 2
.r:     retf

; 0FE4:3CE7, a kept take (was the menu code's rec_done call): KEY REC files it from the hi tick
kr_end:
        cmp byte [cs:kr_on], 0
        je .lo
        mov byte [0x8215], 0
        mov byte [cs:kr_pend], 1
        retf
.lo:    jmp MENU_SEG:LO_rec_done

; from rs_start (DS = 0): this take's key is its original pitch
kr_take:
        cmp byte [cs:kr_on], 0
        je .r
        mov al, [KR_NOTE]
        mov [cs:kr_cur], al
        mov [KR_NHDR + 2], al
        mov [0x750D], al
        xor ax, ax
        mov [cs:kr_pk], ax
        mov [cs:kr_qs], ax
.r:     ret

; from rs_key (rec_track: DS = 0, the DMA channel 2 selected): CF = 1 = end the take now. Keeps al.
kr_watch:
        cmp byte [cs:kr_on], 0
        je .no
        test byte [KR_FLAG], 2    ; the next key: this take ends, the armed loop starts the next one at once
        jnz .yes
        pusha
        push es
        mov ax, MENU_SEG
        mov es, ax
        mov bp, [es:LO_dbytes]    ; audio time: DMA bytes since the take started (rec_track counts them)
        cmp word [es:LO_dbytes + 2], 0
        jne .go
        cmp bp, 0x1000            ; the first ~46 ms: the ring still holds what came before the take
        jb .p
.go:    mov dx, 0xC004            ; where the DMA writes now, in the 0:90D0 ring of 2000h bytes
        in ax, dx
        mov si, ax
        mov cx, 32                ; peak of the last 32 samples
        xor bx, bx
.l:     sub si, 2
        cmp si, 0x90D0
        jae .in
        add si, 0x2000
.in:    mov ax, [si]
        cwd
        xor ax, dx
        sub ax, dx
        cmp ax, bx
        jbe .s
        mov bx, ax
.s:     loop .l
        mov ax, [cs:kr_pk]
        cmp bx, ax
        jbe .k
        mov [cs:kr_pk], bx
        mov ax, bx
.k:     cmp ax, KR_FLOOR          ; no sound yet: wait (the next key or the full length ends it)
        jb .p
        shr ax, 3
        cmp bx, ax
        jbe .qt
        mov [cs:kr_qs], bp        ; loud: quiet starts counting from here
        jmp .p
.qt:    mov ax, bp
        sub ax, [cs:kr_qs]
        test byte [0x7500], 1     ; stereo: twice the bytes in the same time (0.54: it cut after 0.12 s)
        jz .mo
        shr ax, 1
.mo:    cmp ax, KR_QUIET
        jb .p
        pop es
        popa
.yes:   stc
        ret
.p:     pop es
        popa
.no:    clc
        ret

; hi tick on the SAMPLE page (DS = 0)
kr_tick:
        cmp byte [cs:kr_pend], 0
        je .r
        mov byte [cs:kr_pend], 0
        call kr_file
        cmp word [0x762B], 0x0504 ; back on the meter + ARM page: ARM again
        jne .r
        mov byte [RS_KEYEV], 0x41
.r:     ret

; hi tick off the SAMPLE page: the session is over, the start type back as it was
kr_off:
        cmp byte [cs:kr_on], 0
        je .r
        mov al, [cs:kr_styp]
        mov [KR_STYPE], al
        mov byte [cs:kr_on], 0
        mov byte [cs:kr_pnum], 0xFF
.r:     ret

kr_file:
        pusha
        push es
        call 0x2345:0x16DB        ; es = the new sample's header (the current one after a take)
        mov [cs:kr_sseg], es
        mov al, [cs:kr_cur]
        mov [es:2], al            ; original pitch = the key
.nm:    call kr_mkname
        call kr_dup
        jnc .nok
        inc word [cs:kr_cnt]
        jmp .nm
.nok:   mov di, 3
        call kr_put               ; the name into the sample
        inc word [cs:kr_cnt]      ; (the next take's number)
        call kr_prog              ; es = our program's header, or CF: none yet
        jc .new
        mov cl, [es:HD_KGN]
        xor ch, ch
        mov [cs:kr_hdr], es
.f:     mov es, [es:HD_KG1]       ; a keygroup on just this key already: it takes the new sample
        mov al, [cs:kr_cur]
        cmp [es:3], al
        jne .f2
        cmp [es:4], al
        je .zone
.f2:    loop .f
        push word [KR_EDPR]       ; (and [7636], kept with it)
        mov al, [KR_EDKG]
        push ax
        mov [KR_EDPR], dl         ; dl = our program's FTAB index (kr_prog)
        mov byte [KR_EDKG], 0
        mov dh, 0x26              ; COPY keygroup 1: the copy goes in front, as keygroup 1
        push cs
        push word .cb
        push word RETF_0FE4
        jmp 0x0FE4:0x31EA
.cb:    pop ax
        mov [KR_EDKG], al
        pop word [KR_EDPR]
        jc .out                   ; no room for a keygroup
        mov es, [cs:kr_hdr]
        cmp byte [es:HD_KGN], 99
        jae .out
        inc byte [es:HD_KGN]
        mov es, [es:HD_KG1]
        mov al, [cs:kr_cur]
        mov [es:3], al
        mov [es:4], al
.zone:  call kr_zone
        push cs
        push word .sel
        push word RETF_0FE4
        jmp 0x0FE4:0x22F3         ; zones find their samples by name
.new:   call 0x2345:0x151A        ; bp = free 192-byte blocks: a header + a keygroup
        cmp bp, 2
        jb .out
        mov ax, 0x6000            ; the OS's TEST PROGRAM templates (0:1626 header, 0:16E6 keygroup) straight into
        mov es, ax                ; two free blocks, the way 0FE4:3035 files a staged program (its staging at A0D0
        call 0x2345:0x1506        ; is inside the record DMA ring 0:90D0-B0CF: the input overwrites it here)
        mov [cs:kr_hdr], es
        mov si, 0x1626
        call kr_blk
        mov si, kr_pnm            ; "KEY REC nnn"
        mov di, 3
        call kr_put2
        call kr_free              ; al = a program number nobody has
        mov es, [cs:kr_hdr]
        mov [cs:kr_pnum], al
        mov [es:0x0F], al
        call 0x2345:0x1506        ; (from the header on: it's taken now)
        mov si, 0x16E6
        call kr_blk
        mov al, [cs:kr_cur]
        mov [es:3], al
        mov [es:4], al
        call kr_zone
        mov ax, es
        mov es, [cs:kr_hdr]
        mov [es:HD_KG1], ax
        push cs
        push word .fin
        push word RETF_0FE4
        jmp 0x0FE4:0x22F3         ; zones find their samples by name
.fin:   mov ax, [cs:kr_hdr]
        call 0x2345:0x1E50        ; into the program list (as 3035 ends)
.sel:   mov al, [cs:kr_pnum]      ; only our program plays (the hi tick's pa_poll rebuilds the list)
        mov [PROG_SEL], al
.out:   pop es
        popa
        ret

; zone 1 of keygroup es = the new sample: its name, and its segment (22F3 kept a copied keygroup's old one)
kr_zone:
        mov di, ZN_AT
        call kr_put
        mov ax, [cs:kr_sseg]
        mov [es:ZN_AT + 0x16], ax
        ret

; 0FE4:3907, ARM (was `mov byte [7581],1` + `call 38B6`, which deletes the sample that has the next take's name, [87A3]). The page with
; that name is hidden behind SETUP since 0.16, and every sample the wheel stops on puts its own name there: look at a sample,
; ARM, and it was gone. Now only the last take goes (ARM right after a take = another try, as always); when any other
; sample has the name, the take gets a new one, "REC nnn" (0.54)
arm_name:
        mov byte [0x7581], 1
        pusha
        push es
        cld
.t:     test byte [0x7500], 1
        jz .m
        mov word [0x87AD], 0x1627     ; stereo: the OS ends the names with "-L" and "-R"
.m:     mov si, 0x87A3
        mov di, an_last
        mov cx, 6
        push cs
        pop es
        repe cmpsw
        je .old
        mov al, [KR_CURS]             ; (1E2C selects the sample it finds)
        push ax
        test byte [0x7500], 1
        jz .mo
        mov byte [0x87AE], 0x1C
        call 0x2345:0x1E2C            ; CF = 1: a sample has the name at [87A3]
        mov byte [0x87AE], 0x16
        jc .has
.mo:    call 0x2345:0x1E2C
.has:   pop ax
        mov [KR_CURS], al
        jnc .new
        call kr_mkname                ; the next number
        inc word [cs:kr_cnt]
        push ds
        pop es
        mov si, kr_pnm + 4
        mov di, 0x87A3
        call kr_put2
        jmp .t
.new:   mov si, 0x87A3                ; nobody has it: it's this take's
        mov di, an_last
        mov cx, 6
        rep movsw
        jmp .x
.old:   push cs
        push word .x
        push word RETF_0FE4
        jmp 0x0FE4:0x38B6
.x:     pop es
        popa
        retf

; es:0 <- 192 bytes from 0:si (DS = 0)
kr_blk: xor di, di
        mov cx, 0xC0
        cld
        rep movsb
        ret

; es:di <- the 12-char name in kr_nm
kr_put: mov si, kr_nm
kr_put2:
        push ds
        push cs
        pop ds
        mov cx, 12
        cld
        rep movsb
        pop ds
        ret

; kr_nm = "KRnnn C#3", kr_pnm's digits = nnn
kr_mkname:
        push es
        push cs
        pop es
        mov ax, [cs:kr_cnt]
        mov di, kr_nm + 4
        mov bx, kr_pnm + 10
        mov cx, 3
.d:     xor dx, dx
        mov si, 10
        div si
        mov [cs:di], dl           ; Akai: digit n = n
        mov [cs:bx], dl
        dec di
        dec bx
        loop .d
        mov al, [cs:kr_cur]
        xor ah, ah
        mov cl, 12
        div cl                    ; al = octave + 2, ah = note
        mov bl, ah
        xor bh, bh
        mov ah, [cs:kr_ltab + bx]
        mov bl, ah
        and bl, 0x7F
        mov [cs:kr_nm + 6], bl
        mov bl, 10                ; ' '
        test ah, 0x80
        jz .s
        mov bl, 37                ; '#'
.s:     mov [cs:kr_nm + 7], bl
        sub al, 2
        jns .o
        neg al
        mov byte [cs:kr_nm + 8], 39   ; '-'
        mov [cs:kr_nm + 9], al
        jmp .r
.o:     mov [cs:kr_nm + 8], al
        mov byte [cs:kr_nm + 9], 10
.r:     pop es
        ret

; CF = 1: another sample already has kr_nm (es = the new one, kept)
kr_dup: push es
        mov bx, es
        mov cl, [KR_NSMP]
        xor ch, ch
        mov si, [PROG_N]
        and si, 0xFF
        add si, si
        add si, FTAB
.s:     mov es, [si]
        add si, 2
        mov ax, es
        cmp ax, bx
        je .n
        push cx
        push si
        push ds
        push cs
        pop ds
        mov si, kr_nm
        mov di, 3
        mov cx, 12
        cld
        repe cmpsb
        pop ds
        pop si
        pop cx
        je .yes
.n:     loop .s
        pop es
        clc
        ret
.yes:   pop es
        stc
        ret

; es = the header of the program with number kr_pnum, dl = its FTAB index; CF = 1: none
kr_prog:
        mov al, [cs:kr_pnum]
        cmp al, 0xFF
        je .no
        mov cl, [PROG_N]
        xor ch, ch
        jcxz .no
        xor dx, dx
        mov si, FTAB
.s:     mov es, [si]
        cmp [es:0x0F], al
        je .ok
        add si, 2
        inc dx
        loop .s
.no:    stc
        ret
.ok:    clc
        ret

; al = one more than the highest program number in memory (127 at most)
kr_free:
        mov cl, [PROG_N]
        xor ch, ch
        mov si, FTAB
        xor al, al
        jcxz .r
.s:     mov es, [si]
        add si, 2
        mov ah, [es:0x0F]
        inc ah
        cmp ah, al
        jbe .n
        mov al, ah
.n:     loop .s
        cmp al, 127
        jbe .r
        mov al, 127
.r:     ret

kr_on:    db 0
kr_pend:  db 0
kr_styp:  db 0
kr_cur:   db 0
kr_pnum:  db 0xFF
kr_hdr:   dw 0
kr_sseg:  dw 0
kr_pk:    dw 0
kr_qs:    dw 0
kr_cnt:   dw 1
kr_ltab:  db 13, 13|0x80, 14, 14|0x80, 15, 16, 16|0x80, 17, 17|0x80, 11, 11|0x80, 12   ; C C# D D# E F F# G G# A A# B
kr_nm:    db 21, 28, 0, 0, 0, 10, 13, 10, 3, 10, 10, 10                           ; "KR000 C 3   "
kr_pnm:   db 21, 15, 35, 10, 28, 15, 13, 10, 0, 0, 0, 10, 10, 10, 10, 10          ; "KEY REC 000 ", from the REC on: 12 for arm_name
