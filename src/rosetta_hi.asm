; Rosetta hi code: CPU RAM 4000:0000-FFFF (64 KB the OS never touches), stored on the boot floppy right
; after the 256 KB OS file and read in after boot by src/rosetta_load.asm. Room for the big features.
;
; The OS is all RAM, so hi_init hooks it at run time (patch table below, every stock byte checked first):
; nothing points at the hi code unless it really loaded. The OS hooks call fixed slots in the header, so a
; new build can be sent into a running S2000 over SysEx (tools/hiload.py): the loader's tick is parked,
; the blob uploaded, the hooks re-pointed from the blob's patch table, and its tick runs `apply` itself.
;
; SYNTH basics (0.20), per voice, all 0 = exactly stock:
;   CC 20 DRIFT     analog-style slow random pitch wander, up to +-20 cents
;   CC 21 DRIFT SPD how fast it wanders
;   CC 22 DETUNE    fixed per-voice detune spread, up to +-25 cents (voices rotate, so every note differs)
;   CC 23 FLT LFO   filter LFO depth: the cutoff dips from where the program sets it and comes back (on hw,
;                   127 = down ~2000 log steps, highs -30 dB+; the top ~800 steps of an open filter are inaudible)
;   CC 24 LFO RATE  0.03-10 Hz
;   CC 25 LFO SPRD  per-voice LFO phase spread (0 = all voices together, 127 = all different)
; REVERSE delay (0.22, src/rosetta_rev.asm): CC 26 level (0 = off), 27 time, 28 feedback, 29 octave up.
; MFX input FX (0.24): on the sampling screen the OS plays the input back on voices 15h / 17h (its monitor);
; mfx_run sets their FX send to the MFX page's IN level (lo isendv), so the input runs through the FX.
; Hooks: 2345:5611 (every pitch write: note-on + the ~15 ms update, pitch = semitone * 256) and 2345:59CD
; (every cutoff target, log 0-FFF, the chip glides to it), 2B9D:01AE (MIDI CC in, any channel).
        cpu 186
        bits 16
        org 0
%ifndef HI_VERSION
HI_VERSION equ 0
%endif
HI_SEG    equ 0x4000
MENU_SEG  equ 0x3EA0          ; the menu code (lo): its offsets past LOREL are this hi RAM
LOREL     equ (HI_SEG - MENU_SEG) * 16
POPUP     equ 0x8FE0          ; OS popup text buffer in segment 0 (2 x 16 chars + FF)
NVOICE    equ 32
CC_FIRST  equ 20
FXCC_FIRST equ 102            ; CC 102-108: FX TYPE, WET, TIME, FB, RATE, IN, WILD (undefined in the MIDI spec)
NFXCC     equ 7
NCC       equ 12              ; CC 20-31: 30 and 31 are the lab's, only with a poke (par)
RETF_2345 equ 0x27CB          ; a retf in segment 2345 (near-call trick)

        db "RSHI"             ; +0 magic
        dw HI_VERSION         ; +4
        jmp near hi_init      ; +6 once, right after loading
        jmp near hi_tick      ; +9 every main-loop tick: keep all registers
        jmp near pitch_in     ; +C  from 2345:5611
        jmp near cut_tgt      ; +F  from 2345:59CD
        jmp near cc_in        ; +12 from 2B9D:01AE
        dw patches            ; +15 for tools/hiload.py
        dw mbox               ; +17 lab mailbox (reverse-delay research, run from the tick)
        dw par                ; +19 the CC 20-29 values (lab)
        jmp near rv_ui        ; +1B the REV menu (src/rosetta_rvui.asm), from the menu code's MFX page
        jmp near syn_ui       ; +1E the SYNTH page (src/rosetta_synui.asm), MULTI
        jmp near kfx_send     ; +21 KEY FX (0.34, src/rosetta_kfx.asm): a voice's send, from the menu's send84
        jmp near kfx_ui       ; +24 KEY FX: the FX page's KEY field (draw / step)
        jmp near ns_done      ; +27 from 0FE4:4C71 / 511F: a stretch / resample is done (src/rosetta_newsmp.asm)
        jmp near tap_run      ; +2A the moving taps (src/rosetta_tap.asm), from the menu code's fx_tick / fx_apply
        jmp near st_begin     ; +2D the still taps: fx_apply starts a list (al = 1: the same taps as before),
        jmp near st_set       ; +30 ... and says where the next one goes
        jmp near tap_fade     ; +33 another effect was picked: fade this one out
        jmp near fx_page      ; +36 the effect's settings for the phone (src/rosetta_fxpage.asm), from the panel code
        jmp near nw_look      ; +39 from 2345:7CD2 and
        jmp near nw_wait      ; +3C 2345:7D12: no pointless wait at every program change (src/rosetta_nowait.asm)
        jmp near k_cut        ; +3F the 303 knobs (src/rosetta_303.asm): 2345:59BF cutoff + env mod,
        jmp near k_res1       ; +42 2345:4FB9 resonance at the note-on,
        jmp near k_res2       ; +45 2345:572E ... and in the voice update,
        jmp near k_dec        ; +48 2345:5E78 the decay
        dw guest              ; +4B the guest effects (0.47, tools/fxbank.py): the panel writes an effect there, then picks it
        db NGUEST, GUEST_LEN  ; +4D how many, bytes each
        jmp near rs_in        ; +4F resample (0.49, src/rosetta_resample.asm): 0FE4:53CC the input starts,
        jmp near rs_out       ; +52 0FE4:5390 ... and stops,
        jmp near rs_pump      ; +55 a take's DMA wait (menu rec_wait),
        jmp near rs_key       ; +58 rec_track's REC key read,
        jmp near rs_start     ; +5B 0FE4:3AFD a take starts
        dw rsm_blk            ; +5E on-board RESAMPLE: the panel's control block (src/rosetta_resample.asm)

hi_init:
        pusha
        push es
        mov bx, 8 * NVOICE + NFXCC + 24
.z:     mov byte [cs:poff + bx - 1], 0
        dec bx
        jnz .z
        call int0_os          ; the divide error back to the OS's own report (0.50: the 12-18 crash reporter is gone)
        call hi_setup
        call apply
        call kn_load          ; the knobs saved on the floppy (REV menu SAV)
        mov word [cs:pa_sel], 0x00FF      ; (+ pa_own: a system saved with SAVE, System has the running one's)
        call pa_poll          ; (before the text below: HOME gets drawn again when it goes)
        mov byte [cs:inited], 1
        mov si, msg_ok
        cmp byte [cs:pfail], 0
        je .m
        mov si, msg_pf
.m:     call popup
        pop es
        popa
        retf

; the menu code's FX page uses our FX bank (tools/fxbank.py -> hi_fx.inc) from now on; the 303 knobs in the middle (before
; `apply`: its hooks read them)
hi_setup:
        push es
        mov ax, MENU_SEG
        mov es, ax
        mov word [es:LO_fxhdr], hifx + LOREL
        push cs
        pop es
        mov di, k303
        mov cx, 32
        mov ax, 0x4040
        cld
        rep stosw
        pop es
        ret

; patch table: dw seg, off / db n / n stock bytes / n new bytes; seg 0 ends it
apply:  pushf                 ; 0.34 fix (12-18): no interrupts while the OS code is half patched. The sites run in
        cli                   ; the OS's interrupt paths too: a half-written far call there jumped into the junk RAM
        mov si, patches       ; past the code (hw: "Internal Error Divide 4000:4078", now and then at boot)
.p:     mov ax, [cs:si]
        or ax, ax
        jz .r
        mov es, ax
        mov di, [cs:si + 2]
        mov cl, [cs:si + 4]
        xor ch, ch
        add si, 5
        push si
        push di
        push cx
.cmp:   mov al, [cs:si]
        cmp al, [es:di]
        jne .bad
        inc si
        inc di
        loop .cmp
        pop cx
        pop di
        pop si
        add si, cx
.cp:    mov al, [cs:si]
        mov [es:di], al
        inc si
        inc di
        loop .cp
        jmp .p
.bad:   pop cx                ; not stock: fine if it already holds our bytes (hot reload)
        pop di
        pop si
        push si
        push di
        push cx
        add si, cx
.cmp2:  mov al, [cs:si]
        cmp al, [es:di]
        jne .bad2
        inc si
        inc di
        loop .cmp2
        pop cx
        pop di
        pop si
        add si, cx
        add si, cx
        jmp .p
.bad2:  pop cx
        pop di
        pop si
        add si, cx
        add si, cx
        mov byte [cs:pfail], 1
        jmp .p
.r:     popf
        ret

; every hook back to its stock bytes (only where it still holds ours), for SAVE OS below
unapply:
        pushf
        cli
        mov si, patches
.p:     mov ax, [cs:si]
        or ax, ax
        jz .r
        mov es, ax
        mov di, [cs:si + 2]
        mov cl, [cs:si + 4]
        xor ch, ch
        add si, 5             ; si = the stock bytes, si + cx = ours
        push si
        push di
        push cx
        mov bx, si
        add bx, cx
.cmp:   mov al, [cs:bx]
        cmp al, [es:di]
        jne .skip
        inc bx
        inc di
        loop .cmp
        pop cx
        pop di
        pop si
        push si
        push cx
.cp:    mov al, [cs:si]
        mov [es:di], al
        inc si
        inc di
        loop .cp
        pop cx
        pop si
        jmp .nx
.skip:  pop cx
        pop di
        pop si
.nx:    add si, cx
        add si, cx
        jmp .p
.r:     popf
        ret

; 0FE4:998E, the start of SAVE OS (save type "System"), from its 5-byte `mov byte [8690],0`. The OS in RAM carries
; our hooks, so an OS saved like that jumped into 4000 at the next boot before this code was loaded (emulator 12-29:
; fetch at 4000:FFD9, every boot = the dragon and nothing else; Looney's "save summons a dragon"). So: take every
; hook out, run the stock save, put them back.
save_os:
        add sp, 4             ; drop the far return (0FE4:9993): the rest of the save runs from here
        mov byte [0x8690], 0  ; the stock instruction (DS = 0, as at the site)
        pusha
        push es
        call unapply
        pop es
        popa
        push cs
        push word .back
        push word RETF_0FE4   ; the save's near ret lands on a retf in 0FE4 -> .back
        push word 0x0FE4
        push word 0x9993
        retf
.back:  pushf
        pusha
        push es
        call apply
        pop es
        popa
        popf
        push word 0x0FE4
        push word 0x9A62      ; the save's own `ret` (CF as it left it): back to its caller
        retf

patches:
        dw 0x2345, 0x5377     ; a voice's dry L/R (reg 7 word 0, 2345:536C-5387): `ja 5384` -> 5380, where both the stock gate's
        db 1                  ; ways meet with ZF = 1 for "stereo mix off: no dry" ...
        db 0x0C
        db 0x08
        dw 0x2345, 0x5380     ; ... `jne 5384 / sub ax,ax / pop bx / out 82h,ax / ret`  ->  pop bx / dry_out / ret
        db 8
        db 0x75, 0x02, 0x2B, 0xC0, 0x5B, 0xE7, 0x82, 0xC3
        db 0x5B, 0x9A
        dw dry_out, HI_SEG
        db 0xC3, 0x90
        dw 0x2345, 0x5611     ; push cs / call 52A3 / add ax,[si+0B6h]  ->  pitch_in
        db 8
        db 0x0E, 0xE8, 0x8E, 0xFC, 0x03, 0x84, 0xB6, 0x00
        db 0x9A
        dw 0x000C, HI_SEG
        db 0x90, 0x90, 0x90
        dw 0x2345, 0x59CD     ; call 59A5 / mov dx,ax  ->  cut_tgt
        db 5
        db 0xE8, 0xD5, 0xFF, 0x8B, 0xD0
        db 0x9A
        dw 0x000F, HI_SEG
        dw 0x2B9D, 0x01AE     ; cmp dl,7Ah / jb 01E0  ->  cc_in
        db 5
        db 0x80, 0xFA, 0x7A, 0x72, 0x2D
        db 0x9A
        dw 0x0012, HI_SEG
        dw 0x0FE4, 0x4C71     ; call far 2345:1E62 (stretch / resample done)  ->  ns_done
        db 5
        db 0x9A, 0x62, 0x1E, 0x45, 0x23
        db 0x9A
        dw 0x0027, HI_SEG
        dw 0x0FE4, 0x511F     ; call far 2345:1E62 (stretch / resample done)  ->  ns_done
        db 5
        db 0x9A, 0x62, 0x1E, 0x45, 0x23
        db 0x9A
        dw 0x0027, HI_SEG
        dw 0x2345, 0x7CD2     ; mov ax,80h / out 88h,ax  ->  nw_look
        db 5
        db 0xB8, 0x80, 0x00, 0xE7, 0x88
        db 0x9A
        dw 0x0039, HI_SEG
        dw 0x2345, 0x7D12     ; mov cx,0 / nop / loop to itself  ->  nw_wait
        db 6
        db 0xB9, 0x00, 0x00, 0x90, 0xE2, 0xFE
        db 0x9A
        dw 0x003C, HI_SEG
        db 0x90
        dw 0x2345, 0x59BF     ; the 303 knobs (src/rosetta_303.asm)
        db 12
        db 0xBF, 0x98, 0x01, 0xE8, 0xC3, 0xF9, 0xC1, 0xF8, 0x02, 0x03, 0xC2, 0xC3
        db 0x9A
        dw 0x003F, HI_SEG
        db 0xC3, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90
        dw 0x2345, 0x4FB9     ; the 303 knobs (src/rosetta_303.asm)
        db 6
        db 0x25, 0xF0, 0xFF, 0x0A, 0x44, 0x21
        db 0x9A
        dw 0x0042, HI_SEG
        db 0x90
        dw 0x2345, 0x572E     ; the 303 knobs (src/rosetta_303.asm)
        db 5
        db 0x83, 0xE1, 0x0F, 0x8B, 0xC7
        db 0x9A
        dw 0x0045, HI_SEG
        dw 0x2345, 0x5E78     ; the 303 knobs (src/rosetta_303.asm)
        db 8
        db 0x26, 0xA1, 0xB0, 0x84, 0xF7, 0xAC, 0x52, 0x01
        db 0x9A
        dw 0x0048, HI_SEG
        db 0x90, 0x90, 0x90
        dw 0x2B9D, 0x013A     ; resample: a note on the record page is the trigger AND plays (was retf)
        db 1
        db 0xCB
        db 0x90
        dw 0x0FE4, 0x53CC     ; resample: lcall 2345:3078 (the input start's last step)  ->  rs_in
        db 5
        db 0x9A, 0x78, 0x30, 0x45, 0x23
        db 0x9A
        dw 0x004F, HI_SEG
        dw 0x0FE4, 0x5390     ; resample: mov byte [7B58],0FFh (input stop)  ->  rs_out
        db 5
        db 0xC6, 0x06, 0x58, 0x7B, 0xFF
        db 0x9A
        dw 0x0052, HI_SEG
        dw 0x0FE4, 0x3AFD     ; resample: mov bl,1 / mov bh,0 / lcall 2345:09D5 (a take starts)  ->  rs_start
        db 9
        db 0xB3, 0x01, 0xB7, 0x00, 0x9A, 0xD5, 0x09, 0x45, 0x23
        db 0x9A
        dw 0x005B, HI_SEG
        db 0x90, 0x90, 0x90, 0x90
        dw 0x0FE4, 0x3907     ; ARM: mov byte [7581],1 / call 38B6 (delete the sample with the next take's name)  ->  arm_name
        db 8
        db 0xC6, 0x06, 0x81, 0x75, 0x01, 0xE8, 0xA7, 0xFF
        db 0x9A
        dw arm_name, HI_SEG
        db 0x90, 0x90, 0x90
        dw 0x0FE4, 0x3ADE     ; KEY REC (src/rosetta_keyrec.asm): the armed loop's `test byte [7A86],2` (a key came)  ->  kr_arm
        db 5
        db 0xF6, 0x06, 0x86, 0x7A, 0x02
        db 0x9A
        dw kr_arm, HI_SEG
        dw 0x0FE4, 0x3CE7     ; KEY REC: a kept take (the menu code's rec_done call)  ->  kr_end
        db 5
        db 0x9A, 0x1B, 0x00, 0xA0, 0x3E
        db 0x9A
        dw kr_end, HI_SEG
        dw MENU_SEG, LO_rs_site_pump  ; resample: 5 nops in rec_wait  ->  rs_pump
        db 5
        db 0x90, 0x90, 0x90, 0x90, 0x90
        db 0x9A
        dw 0x0055, HI_SEG
        dw 0x0FE4, 0xCA00     ; note-on, the programs that play: mov di,[74FB] / mov cl,[74FA]  ->  dr_ch10
        db 8
        db 0x8B, 0x3E, 0xFB, 0x74, 0x8A, 0x0E, 0xFA, 0x74
        db 0x9A
        dw dr_ch10, HI_SEG
        db 0x90, 0x90, 0x90
        dw MENU_SEG, LO_rs_site_key   ; resample: in al,50h + 3 nops in rec_track  ->  rs_key
        db 5
        db 0xE4, 0x50, 0x90, 0x90, 0x90
        db 0x9A
        dw 0x0058, HI_SEG
        dw 0x0FE4, 0x998E     ; SAVE OS: mov byte [8690],0  ->  save_os (the saved OS without our hooks)
        db 5
        db 0xC6, 0x06, 0x90, 0x86, 0x00
        db 0x9A
        dw save_os, HI_SEG
        dw 0

; ---------------------------------------------------------------------------------------------
; 2345:5611: ax = pitch (semitone * 256), bl = voice. Stock: push cs / call 52A3 (pitch -> chip rate) /
; add ax,[si+0B6h] (fine offset on the rate).
pitch_in:
        push bx
        and bx, NVOICE - 1
        shl bx, 1
        add ax, [cs:poff + bx]
        pop bx
        call 0x2345:0x52A3
        add ax, [si + 0xB6]
        retf

; 2345:59CD: the cutoff target (log 0-FFF) for voice bl, then dx = it. Stock: call 59A5 / mov dx,ax.
cut_tgt:
        push cs
        push .back
        push RETF_2345
        jmp 0x2345:0x59A5     ; near routine: its ret lands on the retf at 2345:27CB
.back:  push bx
        and bx, NVOICE - 1
        shl bx, 1
        mov bx, [cs:coff + bx]
        or bx, bx
        jz .s                 ; no LFO on this voice: exactly stock
        add ax, bx
        jns .l
        xor ax, ax
.l:     cmp ax, 0x0FFF
        jbe .s
        mov ax, 0x0FFF
.s:     pop bx
        mov dx, ax
        retf

; 2B9D:01AE: control change, dl = controller, dh = value. Ours are kept (the stock code still sees them).
; Stock: cmp dl,7Ah / jb 01E0 (else 01B3).
cc_in:  push bp
        mov bp, sp
        cmp dl, FXCC_FIRST        ; CC 102-107: the FX page (applied in the main loop, fx_ccrun)
        jb .syn
        cmp dl, FXCC_FIRST + NFXCC
        jae .syn
        push bx
        mov bl, dl
        sub bl, FXCC_FIRST
        xor bh, bh
        mov [cs:fxcc + bx], dh
        mov bl, [cs:fxbit + bx]
        or [cs:fxpend], bl
        pop bx
        jmp .stock
.syn:   push bx
        call k_cc                 ; the 303 knobs
        pop bx
        jc .stock
        cmp dl, CC_FIRST
        jb .stock
        cmp dl, CC_FIRST + 10     ; (0.54: CC 30 and 31 got to the lab's two, which slow the moving taps down)
        jae .stock
        push bx
        mov bl, dl
        sub bl, CC_FIRST
        xor bh, bh
        mov [cs:par + bx], dh
        pop bx
.stock: mov word [bp + 2], 0x02D6  ; CC 65, portamento on / off: the OS has the code for it (it sets bit 7 of the channel's flags, and the
        cmp dl, 0x41              ; note-on glides when that or the program's own switch is on), but nothing in the OS ever jumps there
        je .r
        mov word [bp + 2], 0x01E0
        cmp dl, 0x7A
        jb .r
        mov word [bp + 2], 0x01B3
.r:     pop bp
        retf

; DRIVE for the guitar (0.49, the user 12-21: "start fully wet"). The first time DRIVE is on the SAMPLE page (where the input
; runs) after it was picked, IN goes to 99; another effect gets the IN from before back (0.54: DRIVE left it at 99 for all of
; them). While IN is up, mfx_run takes the input's dry monitor away there, and DRIVE's output taps get 4x (st_set; RATE 100 =
; 0.32, where the notes' parallel drive has 0.08): so it is all drive. Off the page or another effect: the OS's own monitor levels
; come back (2345:26C5).
drv_chk:
        push es
        mov ax, MENU_SEG
        mov es, ax
        xor bx, bx                ; bl = 1: DRIVE on the SAMPLE page
        cmp byte [es:LO_fxon], DRIVE_FX
        jne .oth
        cmp byte [0x762B], 4
        jne .c
        inc bx
        cmp byte [cs:drv_old], 0xFF
        jne .c
        mov al, [es:LO_iwet]
        mov [cs:drv_old], al
        mov al, 99
        jmp .in
.oth:   mov al, 0xFF
        xchg al, [cs:drv_old]
        cmp al, 0xFF
        je .c
.in:    push bx
        mov bl, 5
        call cc_set
        pop bx
.c:     cmp bl, [cs:drv_in]
        je .r
        mov [cs:drv_in], bl
        cmp byte [0x762B], 4
        je .a
        mov byte [cs:drv_dry], 0  ; off the page the OS stopped the input: it sets the levels again next time
.a:     cmp byte [es:LO_fxon], DRIVE_FX
        jne .r
        mov byte [es:LO_keepph], 1    ; the taps again at the new scale, as after an edit (0.54: it went through RATE's CC, which
        push cs                       ; made 99 of a RATE of 100)
        push word .k
        push word LO_lo_retf
        jmp MENU_SEG:LO_fx_apply
.k:     mov byte [es:LO_keepph], 0
.r:     pop es
        ret

drv_old:    db 0xFF               ; IN before DRIVE, FFh = not changed
drv_in:     db 0
drv_dry:    db 0

; main loop: FX CCs that came in since the last pass -> the menu code's fx_ext (MENU_SEG:002A), one call each
fx_ccrun:
        xor bx, bx
.n:     pushf
        cli
        mov al, [cs:fxbit + bx]
        test [cs:fxpend], al
        jz .s
        not al
        and [cs:fxpend], al       ; taken before it's applied: a CC arriving meanwhile is not lost
        popf
        mov ah, [cs:fxcc + bx]
        mov al, bl
        push bx
        call 0x3EA0:0x002A
        pop bx
        jmp .x
.s:     popf
.x:     inc bx
        cmp bx, NFXCC
        jb .n
        ret

; ---------------------------------------------------------------------------------------------
; The DATA wheel on HOME picks a program, but the OS only rebuilds its list of programs that play
; (count [74FA], list [74FB]) when it draws main page 0's "N prog active" field, which the HOME hub
; dropped (0.12, mkbaby.py). With the count 0, notes went to the no-program branch = the current
; sample's audition, filter open: every note a sine, no knob did anything (hw 0.49C 12-23). MIDI
; program changes and loads rebuild it themselves. So: the OS's own rebuild whenever [758A] moves.
; 0FE4:CA00 (0.52): MIDI channel 10 always reaches RS DRUMS (OG 12-27: the 303 and DRUMS pages "mixed together").
; The S2000 plays only the selected program number, and it walks the programs that play as one run of table slots
; ([74FB] first, [74FA] how many), so a drum program with the same number elsewhere in the table never played.
; al = channel (0-15), dl = key, dh = velocity, DS = 0. Out: di = the first slot, cl = how many (stock).
; On channel 10, when no program that plays takes channel 10 (own channel 10 or omni), the note goes to RS DRUMS if it
; is in memory: a drum machine, the PC's DRUMS page and the phone's play next to the selected program.
dr_ch10:
        mov di, [0x74FB]
        mov cl, [0x74FA]
        cmp al, 9
        jne .r
        push ax
        push bx
        push si
        push es
        xor ch, ch
        mov bx, di
        jcxz .find
.own:   mov es, [bx]
        mov ah, [es:0x10]
        cmp ah, 9
        je .x                 ; the player's own channel-10 program wins
        cmp ah, 0xFF
        je .x                 ; (so does an omni one)
        add bx, 2
        loop .own
.find:  mov cl, [0x74F4]
        xor ch, ch
        jcxz .x
        mov si, 0xB0D0
.f:     mov es, [si]
        xor bx, bx
.c:     mov al, [cs:dr_name + bx]
        cmp al, [es:bx + 3]
        jne .nx
        inc bx
        cmp bx, 12
        jb .c
        cmp byte [es:0x10], 9
        je .ok
        mov byte [es:0x10], 0xFF  ; a copy saved on channel 1: any channel, like the ROM's own (still plays alone on ch 1)
.ok:    mov di, si
        mov cl, 1
        pop es
        pop si
        pop bx
        pop ax
        retf
.nx:    add si, 2
        loop .f
.x:     pop es
        pop si
        pop bx
        pop ax
        mov di, [0x74FB]
        mov cl, [0x74FA]
.r:     retf
dr_name: db 28, 29, 10, 14, 28, 31, 23, 29, 10, 10, 10, 10    ; "RS DRUMS" in the S2000's letters

pa_poll:
        mov al, [0x758A]
        xchg al, [cs:pa_sel]
        cmp al, [0x758A]
        je .same
        inc al                ; (FFh: the first look after power-on)
        jz .same
        mov [cs:pa_own], al   ; not 0: somebody picked a program
.all:   call 0x2345:0x156B    ; single: the programs with that number; multi: the parts
.r:     ret
; At power-on the OS stands on a number of its own (36), HOME has the last loaded program's name next to it, and nothing plays (the keys
; get the bare sample) until the wheel moves. So, as long as nobody has picked one: the program shown is the one that plays (0.54)
; The same when the picked number runs empty: its program got another number in EDIT, was deleted, or a load replaced it (Looney 2027-01-01:
; EDIT played it, every other page the bare sample). Not while EDIT is up: a number on its way from 3 to 23 passes the other programs'.
; On HOME an empty number that somebody picked stays (the ring counts through them).
.same:  cmp byte [0x762B], 1  ; HOME = 0, EDIT SINGLE = 1
        jb .home
        mov byte [cs:pa_own], 0
        je .r
.home:  mov al, [cs:pa_own]
        or al, [0x74FA]       ; one plays
        or al, [0x7A2A]       ; Multi
        jnz .r
        mov bl, [0x7635]      ; the program shown (its slot)
        cmp bl, [0x74F4]      ; none in memory
        jae .r
        xor bh, bh
        add bx, bx
        push es
        mov es, [bx + 0xB0D0]
        mov al, [es:0x0F]     ; its number
        pop es
        mov [0x758A], al      ; (the next look builds the list)
        ret
pa_sel: db 0xFF
pa_own: db 0                  ; (next to pa_sel: hi_init sets both at once)

; every main-loop tick: advance the LFO + drift by the OS ticks since the last call (0.511 ms each), recompute the
; per-voice offsets
hi_tick:
        pusha
        push es
        cmp byte [cs:inited], 0
        jne .go
        mov byte [cs:inited], 1   ; sent in over SysEx: hook the OS ourselves
        call hi_setup
        call apply
.go:    call sy_fixrs         ; ROSETTA ROM programs: the filter env as the S2000 wants it
        call fx_ccrun         ; MIDI CC 102-107 -> the FX page
        call rv_fbsync        ; (after it: a REV type that was picked just now gets its FB before it plays)
        call drv_chk          ; DRIVE on the guitar: fully wet on the SAMPLE page
        call wet_slew         ; WET on its way
        call ns_run           ; after a stretch / resample: the new sample is the selected one
        call pa_poll          ; a program picked with the wheel: the OS's list of programs that play
        cmp byte [cs:mbox], 0     ; (the lab's pass counter + longest-gap meter went for pa_poll: FINDINGS.md has its number)
        je .nomb
        call lab_cmd
.nomb:  cmp byte [0x762B], 4      ; SAMPLE page (incl. armed / recording): the OS records through the same
        jne .dma                  ; sample-RAM DMA, so reverse + live stop here (they hung it on hw 0.23)
        cmp byte [cs:rv_act], 0
        je .nc
        call rev_stop
.nc:    cmp byte [cs:cr_act], 0
        je .nr
        call cr_stop              ; (and the voices' dry back)
.nr:    call lr_run
        call mfx_run
        call kr_tick              ; KEY REC: file the take, ARM again
        jmp .ndma
.dma:   mov byte [cs:lr_act], 0   ; off the SAMPLE page the OS has stopped the input (live reverse included)
        call rev_run
        call rsm_run
        call kr_off               ; KEY REC: off the SAMPLE page the session is over
.ndma:
        call 0x2345:0x0A47    ; al = tick
        mov ah, al
        sub ah, [cs:lasttick]
        jz .out
        mov [cs:lasttick], al
        mov cl, ah            ; ticks since the last run
        xor ch, ch
        mov [cs:nt], cl
        ; filter LFO phase: inc = 1 + rate^2 / 48 per tick (OS tick [73DA] = 0.511 ms on hw, 1957 Hz:
        ; 0.03-10 Hz)
        mov al, [cs:par + 4]
        mul al
        mov bx, 48
        xor dx, dx
        div bx
        inc ax
        mul cx
        add [cs:lphase], ax
        ; drift: now and then one voice gets a new random target (every 160 ticks slow .. 33 fast, so each
        ; voice every ~2.6 .. 0.55 s); every 32 ticks (16 ms) all voices slew toward theirs
        add [cs:racc], cl
        mov al, [cs:par + 1]
        neg al
        add al, 160
        cmp [cs:racc], al
        jb .d1
        mov byte [cs:racc], 0
        call rnd
        sar ax, 1             ; Q14: tgt - pos can't overflow
        mov bx, [cs:dnext]
        inc word [cs:dnext]
        and bx, NVOICE - 1
        shl bx, 1
        mov [cs:dtgt + bx], ax
.d1:    add [cs:dacc], cl
        cmp byte [cs:dacc], 32
        jb .calc
        mov byte [cs:dacc], 0
        mov si, 0             ; pos += (tgt - pos) >> shift: 7 (~2 s) slow .. 4 (~0.25 s) fast
        mov cl, [cs:par + 1]
        shr cl, 5             ; 0..3
        neg cl
        add cl, 7             ; 7..4
.sl:    mov ax, [cs:dtgt + si]
        sub ax, [cs:dpos + si]
        sar ax, cl
        add [cs:dpos + si], ax
        add si, 2
        cmp si, 2 * NVOICE
        jb .sl
.calc:  mov al, [cs:nt]        ; per-voice offsets every 8 ticks (4 ms; the OS updates a voice every ~15 ms),
        add [cs:cacc], al     ; and not at all while every control is 0 (after one pass that zeroes them)
        cmp byte [cs:cacc], 8
        jb .out
        mov byte [cs:cacc], 0
        mov al, [cs:par + 0]
        or al, [cs:par + 2]
        or al, [cs:par + 3]
        mov ah, al
        or al, [cs:cbusy]
        jz .out
        mov [cs:cbusy], ah
        xor si, si            ; voice * 2
.v:     ; pitch offset = drift pos (Q14) * drift amt, scaled to +-50 units, + detune tab * detune amt / 256
        mov ax, [cs:dpos + si]
        mov bl, [cs:par + 0]
        xor bh, bh
        imul bx               ; dx:ax = pos * amt (Q14 * 0..127)
        mov ax, dx            ; >> 16: +-31
        mov bx, 51
        imul bx
        sar ax, 5             ; +-50 units = +-20 cents
        mov di, ax
        mov bx, si
        shr bx, 1
        mov al, [cs:dtab + bx]
        cbw
        mov bl, [cs:par + 2]
        xor bh, bh
        imul bx               ; -128..127 * 0..127
        sar ax, 8             ; +-63 units = +-25 cents
        add ax, di
        mov [cs:poff + si], ax
        ; cutoff offset = sin(phase + voice spread) * depth * 8 (log units)
        xor ax, ax
        mov bl, [cs:par + 3]
        or bl, bl
        jz .c0
        mov ax, si
        shr ax, 1
        mov bh, [cs:par + 5]
        mul bh                ; voice * spread (0..31 * 127)
        shl ax, 3             ; spread 127: voices spaced ~1/8 turn
        add ax, [cs:lphase]
        mov bl, ah            ; 256-step table
        xor bh, bh
        shl bx, 1
        call hsinf                ; Q14
        sub ax, 16384         ; -32768..0: the cutoff dips from the set value and comes back
        mov bl, [cs:par + 3]
        xor bh, bh
        shl bx, 4             ; depth * 16: down to -2032
        imul bx
        shl ax, 1
        rcl dx, 1
        mov ax, dx            ; >> 15
.c0:    mov [cs:coff + si], ax
        add si, 2
        cmp si, 2 * NVOICE
        jb .v
.out:   inc word [cs:ticks]
        pop es
        popa
        retf

; ---------------------------------------------------------------------------------------------
; lab mailbox (poked over SysEx, run here in the main loop): cmd 3 = delay-line write position, 6 / 7 = a chip register.
; (Up to 0.46 there were more: sample RAM read / write / peaks, a test tone, a DMA look. Effects live there now.)
LABBUF    equ 0x4C00          ; lab / reverse scratch (4 KB at 0x4C000): above the code + tables (0.24 fix: at 0x4100
                              ; it overlapped sintab / hsin (now qsin) / dtab once the blob passed 4 KB, so REV slices wrote audio
                              ; into the chorus sine table). mkbaby.py checks the blob stays below it.
lab_cmd:
        mov al, [cs:mbox]
        cmp al, 3
        je .pos
        cmp al, 1                 ; 1: read sample RAM (rosetta_resample.asm), never a port
        jne .chip
.rsc:   call rsc_cmd
        jmp .done
.chip:
        mov dx, [cs:mb_addr + 2]  ; cmd 6 / 7: chip register write / read, atomic: select = addr low word
        pushf                     ; (reg << 8 | voice), port = addr high word, value = count / -> res
        cli
        push ax
        mov ax, [cs:mb_addr]
        out 0x80, ax
        pop ax
        cmp al, 6
        jne .cr
        mov ax, [cs:mb_count]
        out dx, ax
        jmp .cw
.cr:    in ax, dx
        mov [cs:mb_res], ax
.cw:    popf
        jmp .done
.pos:   call 0x2345:0x3294        ; ax = delay line write position (reg A fn 0)
        mov [cs:mb_res], ax
.done:  mov byte [cs:mbox], 0
        ret

; sampling screen (mode 4): the OS's input monitor voices 15h / 17h (2345:3078, templates 2D95:3894 / 38C0,
; reg 7 word 1 = 0) get the MFX IN send, every pass (the OS rewrites them on input start / MONITOR changes).
; FX OFF = 0 = stock. Hw 0.23 lab: send 40h with ECHO = the input echoes.
mfx_run:
        push es
        mov ax, MENU_SEG
        mov es, ax
        xor ax, ax
        cmp byte [es:LO_fxon], 0
        je .w
        mov ax, [es:LO_isendv]
        or ax, ax
        jz .w
        mov al, ah            ; IN 99 = send 66h (hw 0.24: guitar at IN 66 = send AAh clipped the chorus /
        xor ah, ah            ; flanger taps = fizz; IN 20 = 33h was almost clean)
        shl ax, 1
        mov dl, 5
        div dl
        mov ah, al
        mov al, 0x0F
.w:     pop es
        mov bx, ax
        cmp byte [cs:lr_act], 0
        jne .lr
        xor cx, cx            ; 17h (R) only in stereo: in mono its 128-sample ring is never written and it
        test byte [0x7500], 1 ; loops stale data = a steady ~344 Hz tone into the FX (hw 0.24)
        jz .m
        mov cx, ax
.m:     pushf
        cli
        mov ax, 0x0715
        out 0x80, ax
        mov ax, bx
        out 0x84, ax
        mov ax, 0x0717
        out 0x80, ax
        mov ax, cx
        out 0x84, ax
        popf
        cmp byte [cs:drv_in], 0   ; DRIVE with IN up: the input's dry off, fully wet (the user 12-21)
        je .dk0
        or bx, bx
        jz .dk0
        xor ax, ax
        xor bx, bx
        mov byte [cs:drv_dry], 1
        jmp .dw0
.dk0:   cmp byte [cs:drv_dry], 0
        je .dr0
        mov byte [cs:drv_dry], 0
        call 0x2345:0x26C5        ; the OS's own monitor levels: ax = 15h, bx = 17h (MONITOR / stereo)
.dw0:   mov cx, ax
        pushf
        cli
        mov ax, 0x0715            ; reg 7 word 0 = the dry L << 8 | R
        out 0x80, ax
        mov ax, cx
        out 0x82, ax
        mov ax, 0x0717
        out 0x80, ax
        mov ax, bx
        out 0x82, ax
        popf
.dr0:   ret
.lr:    ; live reverse (rosetta_lrev.asm): 15h = the dry input, no send; 17h = the reversed input on the outs
        push es               ; (IN 50 = 80h a side = the dry, IN 99 = FFh; hw 0.24: 7Fh max was "not wet
        mov ax, MENU_SEG      ; enough") + the same send into the FX (REV HALL etc.)
        mov es, ax
        mov al, [es:LO_isendv + 1]
        pop es
        xor ah, ah                ; x the chunk's COMP gain / 256, FFh at most (the chip's volume: no clipping)
        mul word [cs:lr_cg]
        mov al, ah
        mov ah, dl
        or ah, ah
        jz .cg
        mov al, 0xFF
.cg:    mov ah, al                ; L = R = wet
        cmp byte [cs:lr_pp], 0
        je .lb
        cmp byte [cs:lr_side], 0  ; ping-pong: one side a chunk (lr_fill flips it as the chunk comes out)
        jne .rg
        xor al, al
        jmp .lb
.rg:    xor ah, ah
.lb:    mov cx, ax
        mov al, [cs:lr_tone]      ; tone: the wet voice's low-pass target, 2000h dark .. 7FF0h open (reg 6
        xor ah, ah                ; word 1, as the OS writes it at 2345:5746; the template has 7FF0h)
        mov dx, 0x5FF0
        mul dx
        mov si, 99
        div si
        add ax, 0x2000
        and ax, 0xFFF0
        mov si, ax
        mov al, [cs:lr_dry]       ; DRY: the input voice's level, 99 = 80h a side (stock), only with MONITOR on
        mov ah, 0x80
        mul ah
        mov dl, 99
        div dl
        cmp byte [0x7557], 0
        jne .dr
        xor al, al
.dr:    mov ah, al
        mov di, ax
        pushf
        cli
        mov ax, 0x0715
        out 0x80, ax
        mov ax, di
        out 0x82, ax
        xor ax, ax
        out 0x84, ax
        mov ax, 0x0717
        out 0x80, ax
        mov ax, cx
        out 0x82, ax
        mov ax, bx
        out 0x84, ax
        mov ax, 0x0517            ; reg 5 word 1 = the current cutoff / 2: set it there, no glide
        out 0x80, ax
        mov ax, si
        shr ax, 1
        out 0x84, ax
        mov ax, 0x0617
        out 0x80, ax
        mov ax, si
        out 0x84, ax
        popf
        ret

; ax = 16-bit random (xorshift)
rnd:    mov ax, [cs:seed]
        mov dx, ax
        shl dx, 7
        xor ax, dx
        mov dx, ax
        shr dx, 9
        xor ax, dx
        mov dx, ax
        shl dx, 8
        xor ax, dx
        mov [cs:seed], ax
        ret

; cs:si = 2 x 16 chars -> the OS popup buffer, shown for a few seconds (0FE4:0D4E, DS = 0).
; Clobbers ax, bx, si.
popup:  push es
        push di
        push cx
        xor ax, ax
        mov es, ax
        mov di, POPUP
        mov cx, 32
.c:     cs lodsb
        stosb
        loop .c
        mov al, 0xFF
        stosb
        mov bx, POPUP
        call 0x0FE4:0x0D4E
        pop cx
        pop di
        pop es
        ret

ticks:    dw 0
mbox:     db 0                ; command (0 = idle)
mb_addr:  dd 0
mb_count: dw 0
mb_res:   dw 0
pfail:    db 0
inited:   db 0
lasttick: db 0
dacc:     db 0
racc:     db 0
cacc:     db 0
cbusy:    db 0                ; the last pass had a control on
nt:       db 0
fxpend:   db 0                ; bit n = CC 102+n waiting for the main loop
fxbit:    db 1, 2, 4, 8, 16, 32, 64
par:     times NCC db 0      ; CC 20-31: drift, speed, detune, flt LFO depth, rate, spread, REV x4, (30-31 free)
          db 0
seed:     dw 0xACE1
dnext:    dw 0
lphase:   dw 0
; four words per voice, in a free part of the saved knobs' block (0.41), cleared by hi_init
poff      equ kn_blk + 0x280  ; per-voice pitch offset (1/256 semitone)
coff      equ poff + 2 * NVOICE ; per-voice cutoff offset (log units, 0 = off)
dpos      equ coff + 2 * NVOICE ; drift position (Q15)
dtgt      equ dpos + 2 * NVOICE ; drift target (Q15)
fxcc      equ dtgt + 2 * NVOICE ; CC 102-108 last values
ns_name   equ fxcc + NFXCC      ; 12 B (rosetta_newsmp.asm)
an_last   equ ns_name + 12      ; 12 B (rosetta_keyrec.asm)
msg_ok:   db "ROSETTA+ READY  SYNTH CC 20-25  "
msg_pf:   db "ROSETTA+ READY  PATCH MISMATCH! "

%include "rosetta_rev.asm"
%include "rosetta_crush.asm"
%include "rosetta_lrev.asm"
%include "rosetta_rvui.asm"
%include "rosetta_knobs.asm"
%include "rosetta_synui.asm"
%include "rosetta_newsmp.asm"
%include "rosetta_kfx.asm"
%include "rosetta_tap.asm"
%include "rosetta_fxpage.asm"
%include "rosetta_nowait.asm"
%include "rosetta_303.asm"
%include "rosetta_resample.asm"
%include "rosetta_keyrec.asm"
%include "hi_fx.inc"
%include "lo_syms.inc"
%include "hi_tables.inc"      ; qsin (65 x Q14: a quarter sine), dtab (32 x signed detune spread), from mkbaby.py

; bx = 2 * step (0-255 steps a turn): ax = the 256-step sine, Q14, as the old full table had it. Keeps everything else.
; (0.52: the full table was 512 bytes; the hi code was 1 byte from full, and channel 10 needed room)
hsinf:  push bx
        push cx
        shr bx, 1
        mov cl, bl
        and bx, 63
        test cl, 64
        jz .a
        neg bx
        add bx, 64
.a:     shl bx, 1
        mov ax, [cs:qsin + bx]
        test cl, 128
        jz .b
        neg ax
.b:     pop cx
        pop bx
        ret

int0_os:                      ; INT 0 -> 2345:170B, as the OS sets it at boot (emulator 12-22). 0.34-0.49 pointed it at
        push es               ; their crash reporter in this segment: a hot swap from one of those must not leave it there
        xor ax, ax
        mov es, ax
        cli
        mov word [es:0], 0x170B
        mov word [es:2], 0x2345
        sti
        pop es
        ret

        times 1022 - ($ - $$) % 1024 db 0
        dw HI_MARK            ; the boot dragon's second check that all of this is in RAM (0.54, s2k_dragon.asm)
kn_blk:   times 1024 db 0     ; the saved knobs: its own floppy block, loaded with the code (rosetta_knobs.asm)
