[BITS 32]
[GLOBAL sync]
sync:
    push eax
    push ecx
    push ebx
    push edx
    push ebp
    mov ebp, 50
    .loop:
        cmp ebp, 0
        jle .end
        dec ebp
        cpuid
        jmp .loop
    .end:
    pop ebp
    pop edx
    pop ebx
    pop ecx
    pop eax
    ret

[GLOBAL icw1_set]
icw1_set:
    mov al, 0b00010001
    mov dx, 0x20
    out dx, al
    call sync
    mov dx, 0xA0
    out dx, al
    call sync
    ret

[GLOBAL icw2_set]
icw2_set:
    mov al, 0x20
    mov dx, 0x21
    out dx, al
    call sync
    mov al, 0x28
    mov dx, 0xA1
    out dx, al
    call sync
    ret

[GLOBAL icw3_set]
icw3_set:
    mov dx, 0xA1
    mov al, 2
    out dx, al
    call sync
    mov al, 0b00000100
    mov dx, 0x21
    out dx, al
    call sync
    ret

[GLOBAL icw4_set]
icw4_set:
    mov al, 0b00000001
    mov dx, 0x21
    out dx, al
    call sync
    mov dx, 0xA1
    out dx, al
    call sync
    ret

[GLOBAL icw4_set_aeoi]
icw4_set_aeoi:
    mov al, 0b00000011
    mov dx, 0x21
    out dx, al
    call sync
    mov dx, 0xA1
    out dx, al
    call sync
    ret

[GLOBAL clear_devices]
clear_devices:
    mov al, 0xFF
    mov dx, 0x21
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
    jb .master
    call send_eoi_slave
    .master:
        call send_eoi_master
    ret

[GLOBAL read_key]
read_key:
    mov dx, 0x60
    xor eax, eax
    in al, dx
    ret
