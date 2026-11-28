[BITS 32]
[GLOBAL sync]
sync:
    push eax ;cpuid changes eax, ebx, ecx, edx
    push ebx
    push ecx
    push edx
    push ebp ;used for counter
    mov ebp, 10
    .loop:
        dec ebp
        jz .end
        cpuid
        jmp .loop
    .end:
    pop ebp
    pop edx
    pop ecx
    pop ebx
    pop eax
    ret

[GLOBAL icw1_set]
icw1_set:
    mov al, 0b00010001
    ;000
    ;1 seting up 8259
    ;0 level/edge triggered mode
    ;0
    ;0 if zero, then cascade
    ;1 if set, then we set up additional flags
    mov dx, 0x20 ;command port for master
    out dx, al ;write in port dx from al
    call sync
    mov dx, 0xA0 ;command port for slave
    out dx, al
    call sync
    ret

[GLOBAL icw2_set]
icw2_set:
    mov al, 0x20 ;first vector for master io interrupts
    mov dx, 0x21 ;data port for master
    out dx, al
    call sync
    mov al, 0x28 ;first vector for slave io interrupts
    mov dx, 0xA1 ;data port for slave
    out dx, al
    call sync
    ret

[GLOBAL icw3_set]
icw3_set:
    mov dx, 0xA1
    mov al, 2 ;number of contact where slave will be connected
    out dx, al
    call sync
    mov al, 0b00000100 ;mask: set bit is what contact is actually slave chip (because you can have multiple slave chips)
    mov dx, 0x21
    out dx, al
    call sync
    ret

[GLOBAL icw4_set]
icw4_set:
    mov al, 0b00000001
    ;000 reserved
    ;000 fully nested mode
    ;0 no aeoi
    ;1 fully nested mode
    mov dx, 0x21
    out dx, al
    call sync
    mov dx, 0xA1
    out dx, al
    call sync
    ret

[GLOBAL icw4_set_aeoi]
icw4_set_aeoi:
    mov al, 0b00000011 ;yes aeoi
    mov dx, 0x21
    out dx, al
    call sync
    mov dx, 0xA1
    out dx, al
    call sync
    ret

[GLOBAL clear_devices]
clear_devices:
    mov al, 0xFF ;mask for data port: if bit set, then interrupts ignored
    mov dx, 0x21
    out dx, al
    call sync
    mov dx, 0xA1
    out dx, al
    call sync
    ret


[GLOBAL set_timer]
set_timer:
    mov dx, 0x21
    in al, dx
    call sync
    and al, 0b11111110
    out dx, al
    call sync
    ret

[GLOBAL clear_timer]
clear_timer:
    mov dx, 0x21
    in al, dx
    call sync
    or al, 0b00000001
    out dx, al
    call sync
    ret

[GLOBAL set_keyboard]
set_keyboard:
    mov dx, 0x21
    in al, dx
    call sync
    and al, 0b11111101
    out dx, al
    call sync
    ret

[GLOBAL clear_keyboard]
clear_keyboard:
    mov dx, 0x21
    in al, dx
    call sync
    or al, 0b00000010
    out dx, al
    call sync
    ret

send_eoi_master:
    mov al, 0x20
    mov dx, 0x20
    out dx, al
    call sync
    ret

send_eoi_slave:
    mov al, 0x20
    mov dx, 0xA0
    out dx, al
    call sync
    ret

[GLOBAL send_eoi]
send_eoi:
    mov ecx, dword[esp + 4]
    cmp ecx, 8
    jb .master ;if sent to slave chip, then send to master too
    call send_eoi_slave
    .master:
        call send_eoi_master
    ret

[GLOBAL read_key]
read_key:
    mov dx, 0x60 ;port where key oodes come
    xor eax, eax
    in al, dx
    ret
