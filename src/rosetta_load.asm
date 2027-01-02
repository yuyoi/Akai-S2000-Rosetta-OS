; Rosetta hi-code loader. Lives at LOAD_SEG:0000 (linear 0x3E020) in the free load.asm junk before the
; boot dragon (0x3E01B-0x3E200, no refs, never written). The boot ROM only loads the first 256 KB of the
; OS file (0.18 test on hw), so the rest of it (the hi code, blocks HI_BLOCK.. right after the OS on the
; boot floppy) is read here, on the first main-loop tick, into CPU RAM 0x40000-0x4FFFF (never used by the
; OS, checked on hw). lfo_hook calls +0 on every tick; once the hi code is in, that call goes to its tick.
;
; Floppy reads go through the OS's own raw sector read, far call 1F50:00BB: CL = cylinder, DH = head,
; DL = first sector (1-based), CH = N (3 = 1 KB), BX = bytes, ES:BP = buffer -> AL = 0 ok. It readies the
; drive itself (first access: ~4 s motor wait), keeps its own error frame and stays on one track, so the
; read is split per track. Akai HD disk: block b = cylinder b / 20, head (b % 20) / 10, sector b % 10 + 1.
;
; SCSI boot (0.31): the patched SAVE OS (tools/mkbaby.py) writes 320 KB, linear 0x00000-0x4FFFF, so a Rosetta
; OS saved to a hard disk carries the hi code at file offset 0x40000. When the floppy read fails and the
; current device is the hard disk ([0x75B7] = 1), the hi code is read back through the OS's own file calls,
; exactly like the stock LOAD OS (0FE4:9A80): 0FE4:850B al = 5 finds the first OS file (type 0x63) in the
; current volume, al = 6 reads the next [0x80AC] bytes to [0x80AA]:[0x80A8], al = 7 closes. Errors come back
; as CF (the HD code keeps its own error stack, 0FE4:A71C). The OS part lands in 4000:0000 as scratch, the rest is
; the hi code.
;
; 0.54: the OS file is 320 KB on the floppy too, and the boot chip loads whole 64 KB pieces, so normally the hi code is
; in RAM at boot and the dragon has moved it here (status 4): nothing to read. The two ways above are for a shorter OS
; file (a disk tool, an older floppy copied to a hard disk) and for the OS's own LOAD, OPERATING SYSTEM.
        cpu 186
        bits 16
        org 0

HI_SEG    equ 0x4000
HI_INIT   equ 0x0006          ; hi header: 'RSHI', dw version, jmp hi_init, jmp hi_tick (src/rosetta_hi.asm)
HI_TICK   equ 0x0009
%ifndef HI_BLOCK
HI_BLOCK  equ 273             ; first block after the 256 KB OS file at block 17 (set by mkbaby.py)
%endif
%ifndef HI_VERSION
HI_VERSION equ 0
%endif
%ifndef HI_NBLK
HI_NBLK   equ 1               ; hi code size in KB (set by mkbaby.py)
%endif
SPT       equ 10              ; 1 KB sectors per track (HD)
POPUP     equ 0x8FE0          ; OS popup text buffer in segment 0 (2 x 16 chars + FF)
OS_FILE   equ 0x850B          ; 0FE4: device file call, al = function (near)
RETF_0FE4 equ 0x9962          ; a retf in segment 0FE4 (near-call trick, asserted in mkbaby.py)
DEV       equ 0x75B7          ; current disk device: 0 floppy, 1 SCSI hard disk, 2 flash

        jmp near tick         ; +0  every main-loop tick (lfo_hook), DS = 0
state:  db 0                  ; +3  0 = not tried, 1 = hi code running, 2 = failed, 3 = loading
status: db 0                  ; +4  4 = the dragon had it in RAM. Else the floppy result: 0 ok, FE/FF = read error, FD = no hi
                              ;     code (bad magic), FC = HD file has none

tick:   cmp byte [cs:state], 1
        je .hi
        jb load
        retf
.hi:    jmp HI_SEG:HI_TICK    ; its retf goes back to lfo_hook

load:   mov byte [cs:state], 3
        pusha
        push es
        push ds
        xor ax, ax
        mov ds, ax            ; the OS data segment, for the hard-disk path
        cmp byte [cs:status], 4
        je .ok
        mov si, msg_load      ; always read it: after a quick power off / on the RAM still holds the last build's hi
                              ; code (or most of it), and the header looks right (hw 12-20: 0.36C ran 0.36's hi code)
        call popup
        mov ax, HI_BLOCK
        mov si, HI_NBLK       ; blocks left
        mov di, HI_SEG        ; where they go
.trk:   push ax
        mov bl, 2 * SPT
        div bl                ; al = cylinder, ah = block in the cylinder
        mov cl, al
        mov dl, ah
        xor dh, dh
        cmp dl, SPT
        jb .h0
        sub dl, SPT
        inc dh                ; head 1
.h0:    mov al, SPT
        sub al, dl            ; blocks left on this track
        cbw
        cmp ax, si
        jbe .n
        mov ax, si
.n:     mov [cs:nblk], ax
        inc dl                ; sectors count from 1
        mov bh, al
        shl bh, 2
        xor bl, bl            ; bx = bytes
        mov ch, 3             ; 1 KB sectors
        mov es, di
        xor bp, bp
        call 0x1F50:0x00BB
        pop dx                ; block
        mov [cs:status], al
        or al, al
        jnz .fail
        mov ax, [cs:nblk]
        add dx, ax
        sub si, ax
        shl ax, 6
        add di, ax            ; 1 KB = 0x40 paragraphs
        mov ax, dx
        or si, si
        jnz .trk
        call chk
        jne .bad
.ok:    mov byte [cs:state], 1
        pop ds
        pop es
        popa
        call HI_SEG:HI_INIT
        retf
.bad:   mov byte [cs:status], 0xFD
.fail:  cmp byte [DEV], 1     ; no Rosetta floppy: try the OS file on the hard disk
        jne .off
        call hd
        jc .off
        call chk
        je .ok
        mov byte [cs:status], 0xFC
.off:   mov byte [cs:state], 2
        mov si, msg_fail
        call popup
        pop ds
        pop es
        popa
        retf

; ZF = 1 when 4000:0000 holds this build's hi code. Clobbers ax, es.
chk:    mov ax, HI_SEG
        mov es, ax
        cmp word [es:0], 'RS'
        jne .r
        cmp word [es:2], 'HI'
        jne .r
        cmp word [es:4], HI_VERSION
.r:     ret

; Read the first OS file of the current hard-disk volume into 4000:0000: 8 x 32 KB (the OS), then the hi code at file
; offset 0x40000, only as long as it is (0.54: 64 KB before, which ran past the end of a file that a disk tool copied
; from the floppy). CF = 1 on any error. DS = 0. Clobbers everything but ds.
; The stock LOAD OS reboots after this, we don't: the list word at [8032] (UI state) is put back. The request
; block 80A8-80AD and the search fields 80B5 / 80EA are set by the OS before each of its own disk calls.
hd:     mov si, [0x8032]
        push si
        push word [si]
        call hd1
        pop dx                    ; mov / pop keep CF
        pop si
        mov [si], dx
        ret

hd1:    mov byte [0x80EA], 0x63   ; type: operating system
        mov byte [0x80B5], 1      ; match the type, any name
        mov si, [0x8032]
        mov word [si], 0xFFFF     ; search from the first entry (as the stock LOAD OS)
        mov al, 5
        call osf
        jc .x
        mov byte [cs:nchk], 9
.c:     mov word [0x80AA], HI_SEG
        mov word [0x80A8], 0
        mov ax, 0x8000
        dec byte [cs:nchk]
        jnz .r
        mov ax, HI_NBLK * 1024
.r:     mov [0x80AC], ax
        mov al, 6
        call osf
        jc .e
        cmp byte [cs:nchk], 1
        jae .c
        mov al, 7
        call osf
        clc
        ret
.e:     mov al, 7
        call osf
        stc
.x:     ret

; far -> near call into 0FE4:850B: its near ret lands on a retf in 0FE4, which comes back here
osf:    push cs
        push word .back
        push word RETF_0FE4
        jmp 0x0FE4:OS_FILE
.back:  ret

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

nblk:     dw 0
nchk:     db 0
msg_load: db "ROSETTA+        LOADING DISK... "
msg_fail: db "ROSETTA+ FAILED EXTRAS ARE OFF  "

; LCD busy wait with a time limit (0.35). The stock OS polls 0x62 bit 7 forever before every character, so it
; hangs without the LCD on P9 (hw 12-19). mkbaby.py points all 66 polls here, and our own code uses it too.
; No answer in 65536 polls = no LCD fitted: the nop becomes a retf, so every later call returns at once.
; Only that one byte changes (an interrupt in the middle is safe). Like the stock poll it clobbers AL and leaves
; CF = 0, ZF = 1. The dragon puts the nop back at every boot (an OS saved from RAM carries the retf).
        times LCD_WAIT - ($ - $$) db 0
lcd_wait:
        test al, 0
.gate:  nop                   ; LCD_WAIT + 2
        push cx
        xor cx, cx
.w:     in al, 0x62
        test al, 0x80
        loopnz .w
        jz .ok
        mov byte [cs:.gate], 0xCB
.ok:    pop cx
        retf
