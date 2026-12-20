; A finished TIMESTRETCH / RESAMPLE: the new sample is the selected one once you leave those pages (Looney Tuney: "it
; wasn't there"). Stock files it at the end of the sample list and goes back to the source, so it looks lost.
; It stays stock ON the pages: the source is kept, so EXECUTE can be repeated with other settings.
; Included by rosetta_hi.asm. DS = 0.
SMP_N     equ 0x74F6              ; samples in memory (their segments follow the programs' in FTAB)
SMP_SEL   equ 0x7639              ; the selected sample (index)
SMP_NEW   equ 0x87A3              ; the name a new sample gets (stock: follows the selection)
MODE_SMP  equ 5                   ; EDIT SAMPLE
NS_P0     equ 17                  ; its pages RESAMPLE 17-19, TIMESTRETCH 20-24, new name 26 / 27
NS_P1     equ 27

; hooks 0FE4:4C71 (stretch done) and 0FE4:511F (resample done), both stock `call far 2345:1E62`: ax = the source's
; segment, select it again. Here [SMP_SEL] is still the new sample: keep its name.
ns_done:
        push ax
        push bx
        push si
        push es
        mov bl, [SMP_SEL]
        add bl, [PROG_N]
        xor bh, bh
        adc bh, 0
        shl bx, 1
        mov es, [FTAB + bx]
        xor si, si
.c:     mov al, [es:si + 3]
        mov [cs:ns_name + si], al
        inc si
        cmp si, 12
        jb .c
        mov byte [cs:ns_new], 1
        pop es
        pop si
        pop bx
        pop ax
        call 0x2345:0x1E62
        retf

; every main-loop tick (registers are the caller's to keep)
ns_run: cmp byte [cs:ns_new], 0
        je .r
        cmp byte [0x762B], MODE_SMP
        jne .go
        cmp byte [0x762C], NS_P0
        jb .go
        cmp byte [0x762C], NS_P1
        jbe .r
.go:    mov byte [cs:ns_new], 0
        mov bl, [PROG_N]
        xor bh, bh
        shl bx, 1
        xor cx, cx
.s:     cmp cl, [SMP_N]           ; by name: the list moves when something is loaded or deleted
        jae .r
        mov es, [FTAB + bx]
        xor si, si
.c:     mov al, [es:si + 3]
        cmp al, [cs:ns_name + si]
        jne .n
        inc si
        cmp si, 12
        jb .c
        mov [SMP_SEL], cl
        xor si, si                ; what the stock does on a wheel step over the sample name
.m:     mov al, [cs:ns_name + si]
        mov [SMP_NEW + si], al
        inc si
        cmp si, 12
        jb .m
        push word 0               ; (the page drawing wants es = 0)
        pop es
        call 0x2345:0x201D        ; its start / end for the sample pages
        cmp byte [0x762B], MODE_SMP
        jne .r
        call 0x0FE4:0x0616        ; already on another sample page: draw it again
.r:     ret
.n:     add bx, 2
        inc cx
        jmp .s

ns_new:   db 0
ns_name:  times 12 db 0
