[BITS 32]

[GLOBAL endless_loop]
endless_loop:
  jmp endless_loop

[GLOBAL clear_interrupt]
clear_interrupt:
    cli
    ret

[GLOBAL set_interrupt]
set_interrupt:
    sti
    ret

[GLOBAL load_idt]
load_idt:
    mov ecx, dword[esp + 4]
    lidt [ecx]
    ret

[GLOBAL sync]
sync:
    push ebx
    push ebp ;used for counter
    mov ebp, 10
    .loop:
        dec ebp
        jz .end
        cpuid
        jmp .loop
    .end:
    pop ebp
    pop ebx
    ret

[GLOBAL pic_in]
pic_in:
    mov edx, dword[esp + 4]
    xor eax, eax
    in al, dx
    ret

[GLOBAL pic_out]
pic_out:
    mov edx, dword[esp + 4]
    mov eax, dword[esp + 8]
    out dx, al
    ret