; Saved knobs (0.25). Included by rosetta_hi.asm.
; The REV menu's SAV field (and the FX page's SAVE KEYS, 0.34: + the KEY FX table at +200h, src/rosetta_kfx.asm)
; writes the live-reverse knobs, the REV FB and MFX IN into kn_blk: the last 1 KB of the
; hi code, so it has its own block on the boot floppy inside the OS file's FAT chain (the OS never hands it out,
; tools/mkbaby.py) and the loader reads it in with the code at boot. hi_init takes the values if the magic is there.
; Raw write = the OS's raw read 1F50:00BB with two immediates flipped for the one call, the pair its own sector
; write (0FE4:A185) uses: DMA mode 4 -> 8 (memory to the FDC) and FDC block 6628 (46h READ DATA) -> 6631
; (45h WRITE DATA). Both share the tail at 662D (N, EOT, GPL, DTL); the DMA count (1 KB) ends it, as for reads.
%ifndef HI_BLOCK
HI_BLOCK  equ 273                 ; set by mkbaby.py
%endif
KN_BLOCK  equ HI_BLOCK + (kn_blk - $$) / 1024
KN_NB     equ lr_fwd + 1 - lr_bpm ; lr_bpm .. lr_fwd: one run of bytes in rosetta_lrev.asm (0.33 added lr_fwd:
                                  ; an older block holds one byte less and loads too, FWD stays REV)
KO_N      equ 4                   ; block: "RKNB", KN_NB, 0, REV FB (w), MFX IN (w), the knob bytes
KO_FB     equ 6
KO_IN     equ 8
KO_LR     equ 10
RD_MODE   equ 0x0158              ; 1F50: `mov bh, 4` (DMA mode) immediate
RD_BLK    equ 0x0176              ; 1F50: `mov si, 6628h` (FDC command block) immediate

; boot: the saved knobs, if the block holds this layout
kn_load:
        cmp word [cs:kn_blk], 'RK'
        jne cc_set.r
        cmp word [cs:kn_blk + 2], 'NB'
        jne cc_set.r
        mov cl, [cs:kn_blk + KO_N]
        cmp cl, KN_NB
        ja cc_set.r
        cmp cl, KN_NB - 1
        jb cc_set.r
        mov si, kn_blk + KO_LR
        mov di, lr_bpm
        xor ch, ch
.c:     mov al, [cs:si]
        mov [cs:di], al
        inc si
        inc di
        loop .c
        mov ax, [cs:kn_blk + KO_FB]
        inc ax                    ; (FFFF in blocks from before 0.54: never set)
        jz .nf
        dec ax
.nf:    mov [cs:lr_fbm], ax
        mov al, [cs:kn_blk + KO_IN]
        mov bl, 5                 ; MFX IN
; al = a value 0-99, bl = which setting of the FX page (3 = FB, 5 = IN): through its MIDI CC entry, which draws the page again if it
; is up. Keeps everything but ax
cc_set:
        push cx
        mov cl, 127
        mul cl
        add ax, 98
        mov cl, 99
        div cl                    ; = the CC value that comes out as al there
        mov ah, al
        mov al, bl
        pop cx
        call MENU_SEG:0x002A
.r:     ret

; write the knobs to the floppy; kn_st = 0 OK, else an error (the OS call's al, 1: the OS code isn't stock, 2: not this
; version's floppy). The RAM copy is filled in any case: SAVE, System to a hard disk takes the knobs along
kn_save:
        mov word [cs:kn_blk], 'RK'
        mov word [cs:kn_blk + 2], 'NB'
        mov word [cs:kn_blk + KO_N], KN_NB
        push es
        mov ax, MENU_SEG
        mov es, ax
        mov ax, [cs:lr_fbm]       ; (rv_fbsync keeps it up to date)
        mov [cs:kn_blk + KO_FB], ax
        mov al, [cs:drv_old]      ; DRIVE turned IN up: the one from before
        cmp al, 0xFF
        jne .in
        mov al, [es:LO_iwet]
.in:    xor ah, ah
        mov [cs:kn_blk + KO_IN], ax
        pop es
        mov si, lr_bpm
        mov di, kn_blk + KO_LR
        mov cx, KN_NB
.c:     mov al, [cs:si]
        mov [cs:di], al
        inc si
        inc di
        loop .c
        cmp byte [cs:lr_act], 0   ; live reverse off for it: no fill runs while the OS waits on the FDC
        je .w                     ; (lr_run starts it again on the next tick)
        call lr_stop
.w:     mov ax, LABBUF            ; 0.54: only onto this version's own floppy (its first hi code block says so). It wrote
        mov es, ax                ; onto whatever was in the drive before: one KB of somebody's samples gone
        xor bp, bp
        mov cx, 0x300 + HI_BLOCK / 20
        mov dx, HI_BLOCK % 20 / 10 * 256 + HI_BLOCK % 10 + 1
        mov bx, 1024
        call 0x1F50:0x00BB
        or al, al
        jnz .e
        mov bx, LABBUF
        mov es, bx
        mov al, 2
        cmp word [es:0], 'RS'
        jne .e
        cmp word [es:2], 'HI'
        jne .e
        cmp word [es:4], HI_VERSION     ; (another version can have something else in this block)
        jne .e
        push ds
        mov ax, 0x1F50
        mov ds, ax
        mov al, 1
        cmp byte [RD_MODE], 4
        jne .x
        cmp word [RD_BLK], 0x6628
        jne .x
        mov byte [RD_MODE], 8     ; the raw read becomes a write
        mov word [RD_BLK], 0x6631
        pop ds
        mov ax, KN_BLOCK          ; block -> cylinder, head, sector (as the loader)
        mov bl, 20
        div bl
        mov cl, al
        mov dl, ah
        xor dh, dh
        cmp dl, 10
        jb .h0
        sub dl, 10
        inc dh
.h0:    inc dl
        mov ch, 3                 ; 1 KB sectors
        mov bx, 1024
        push cs
        pop es
        mov bp, kn_blk
        call 0x1F50:0x00BB
        push ds
        mov bx, 0x1F50
        mov ds, bx
        mov byte [RD_MODE], 4     ; a read again
        mov word [RD_BLK], 0x6628
.x:     pop ds
.e:     and al, 0x7F              ; the OS call's errors are FE / FF, which mean "..." and idle here (0.54: no ERR before)
        mov [cs:kn_st], al
        ret

; REV FB memory: the menu code's type change sets FB to the preset's limit; picking a REV type gives the REV FB
; back (every tick + before the REV menu draws). 0.54: through cc_set, so the FX page shows it (REV HALL said F100 and had F0)
rv_fbsync:
        push ax
        push bx
        push es
        call rv_isrev             ; (es = MENU_SEG)
        mov bl, [es:LO_fxon]
        xchg bl, [cs:kn_pfx]
        jz .r
        mov ax, [es:LO_pfb]
        cmp bl, [es:LO_fxon]
        je .same
        mov al, [cs:lr_fbm]
        mov bl, 3
        call cc_set
        jmp .r
.same:  mov [cs:lr_fbm], ax
.r:     pop es
        pop bx
        pop ax
        ret

kn_st:    db 0xFF                 ; SAV: FF idle, FE busy, 0 OK, else error
kn_pfx:   db 0                    ; the FX type last tick
lr_fbm:   dw 0                    ; the REV FB
