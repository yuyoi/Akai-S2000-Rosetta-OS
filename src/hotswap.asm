; Swap a whole new Rosetta build into a RUNNING S2000 (tools/hotswap.py sends this and the build into spare RAM, STG:0000 on, then
; points the loader's jump here). Called from the main loop in place of the hi code's tick, so its stack is: the far return into
; lfo_hook (the menu code). Either everything is copied with the interrupts off, or nothing is.
        cpu 186
        bits 16
        org 0
MENU_SEG  equ 0x3EA0
HI_SEG    equ 0x4000
LOAD_SEG  equ 0x3E02
PANEL_SEG equ 0x3E48
        jmp near go
status: dw 0                  ; +3  0 = not run, 1 = swapped, 2 = the bytes did not arrive whole (nothing changed), 3 = waiting
tries:  dw 0                  ; +5  passes it waited because our own code was further down the stack
jmpat:  dw 0                  ; +7  LOAD_SEG offset of the loader's jmp operand
oldret: dw 0                  ; +9  lfo_hook's return address in the running build ...
newret: dw 0                  ; +11 ... and in the new one
words:  dw 0                  ; +13 data words
sum:    dw 0                  ; +15
go:     pushf
        cli
        pusha
        push ds
        push es
        mov bp, sp            ; es ds di si bp sp bx dx cx ax flags | ret off, ret seg
        cld
        push cs
        pop ds
        cmp word [ss:bp + 24], MENU_SEG
        jne .wait
        mov ax, [oldret]
        cmp [ss:bp + 22], ax
        jne .wait
        lea si, [bp + 26]     ; anything else of ours on the stack? Its return addresses would be wrong afterwards
        mov cx, 96
.scan:  mov ax, [ss:si]
        cmp ax, MENU_SEG
        je .wait
        cmp ax, HI_SEG
        je .wait
        cmp ax, PANEL_SEG     ; the panel's code moves too (0.49J)
        je .wait
        add si, 2
        loop .scan
        mov si, data          ; did all of it arrive?
        mov cx, [words]
        xor dx, dx
.s:     lodsw
        rol dx, 1
        add dx, ax
        loop .s
        mov word [status], 2
        cmp dx, [sum]
        jne .back
        mov si, data          ; records: dw words, off, seg / the words. 0 ends
.rec:   lodsw
        or ax, ax
        jz .done
        mov cx, ax
        lodsw
        mov di, ax
        lodsw
        mov es, ax
        rep movsw
        jmp .rec
.done:  mov word [status], 1
        mov ax, [newret]
        mov [ss:bp + 22], ax
        call restore
        xor ax, ax
        mov ds, ax            ; the OS's own data segment, as in its main loop
        call HI_SEG:0x0006    ; its start, as after a boot: hooks, effect bank, saved knobs
        jmp .out
.back:  call restore
        jmp .out
.wait:  mov word [status], 3
        inc word [tries]
.out:   pop es
        pop ds
        popa
        popf
        jmp HI_SEG:0x0009     ; the tick this call was for

restore:                      ; the loader's jump goes to the hi code again
        mov ax, LOAD_SEG
        mov es, ax
        mov di, [jmpat]
        mov word [es:di], 0x0009
        mov word [es:di + 2], HI_SEG
        ret
        align 2, db 0
data:
