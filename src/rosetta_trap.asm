; Crash reporter (0.34 debug, 12-18): INT 0 (divide error) shows where it came from instead of the OS's
; "Internal Error / Divide cs:ip". Line 1: CS:IP of the fault + SP, line 2: the 3 words on the interrupted stack
; (whoever jumped into the weeds left its return address there). Then it hangs with interrupts off: power-cycle.
div_trap:
        cli
        mov bp, sp                ; [bp] IP, [bp+2] CS, [bp+4] FLAGS, [bp+6..] the interrupted stack
        mov al, 0x01              ; clear
        call tr_cmd
        mov al, 0x80
        call tr_cmd
        mov ax, [ss:bp + 2]
        call tr_hex
        mov al, ':'
        call tr_dat
        mov ax, [ss:bp]
        call tr_hex
        mov al, ' '
        call tr_dat
        mov al, 's'
        call tr_dat
        mov ax, bp
        add ax, 6
        call tr_hex
        mov al, 0xC0
        call tr_cmd
        mov ax, [ss:bp + 6]
        call tr_hex
        mov al, ' '
        call tr_dat
        mov ax, [ss:bp + 8]
        call tr_hex
        mov al, ' '
        call tr_dat
        mov ax, [ss:bp + 10]
        call tr_hex
.h:     jmp .h
tr_hex: mov cx, 4
.n:     rol ax, 4
        push ax
        and al, 0x0F
        add al, '0'
        cmp al, '9'
        jbe .d
        add al, 7
.d:     call tr_dat
        pop ax
        loop .n
        ret
tr_wait:
        push ax
        push cx
        mov cx, 0x4000
.w:     in al, 0x62
        test al, 0x80
        loopnz .w
        pop cx
        pop ax
        ret
tr_cmd: call tr_wait
        out 0x62, al
        mov cx, 0x2000            ; clear / home need ~1.6 ms
.c:     loop .c
        ret
tr_dat: call tr_wait
        out 0x60, al
        ret
tr_install:                       ; from hi_init: INT 0 -> div_trap
        push es
        xor ax, ax
        mov es, ax
        cli
        mov word [es:0], div_trap
        mov word [es:2], cs
        sti
        pop es
        ret
