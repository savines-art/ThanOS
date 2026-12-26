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

[GLOBAL load_tr]
load_tr:
    mov ax, word[esp + 4]
    ltr ax
    ret

[GLOBAL get_eflags]
get_eflags:
    pushf
    pop eax
    ret

[GLOBAL jump_to_userspace]
jump_to_userspace:
    add esp, 4
    or dword[esp + 8], 0b1000000000
    and dword[esp + 8], 0b0011111111111
    mov eax, dword[esp + 16]
    mov ds, ax
    mov es, ax
    mov fs, ax
    mov gs, ax
    iret

[GLOBAL get_esp]
get_esp:
    lea eax, [esp + 16]
    ret
[GLOBAL dirty]
dirty:
    mov eax, 1
    mov cr0, eax
    ret
[GLOBAL syscall]
syscall:
    mov eax, dword[esp + 4]
    int 0x30
    ret