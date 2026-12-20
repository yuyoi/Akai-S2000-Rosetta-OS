; Notes while you turn the wheel through the programs (0.37). Stock, at every program change: 2345:7CD2 switches off the loop that the
; effects use (voices 15h, 17h, 0, 10h, port C0h), then counts to 65536 and does nothing else, so it can fade. Notes wait that long.
; It does so too when that loop was off already, which is always on an S2000 that doesn't use it. So: the wait only when
; it was on (port C0h's copy [7349], bits 3-5, says something else than "off"), and the first time. Everything else stays stock.
nw_look:                              ; DS = 0. Stock: mov ax,80h / out 88h,ax
        mov al, [0x7349]
        and al, 0x38
        cmp al, 0x20
        mov al, 0
        jne .s
        mov al, [cs:nw_seen]
.s:     mov [cs:nw_skip], al
        mov ax, 0x80
        out 0x88, ax
        retf
nw_wait:                              ; stock: mov cx,0 / nop / loop to itself
        xor cx, cx
        cmp byte [cs:nw_skip], 0
        jne .r
.w:     loop .w
        mov byte [cs:nw_seen], 1
.r:     retf
nw_seen: db 0
nw_skip: db 0
