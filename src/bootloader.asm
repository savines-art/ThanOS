[BITS 16]

%define kernel_data_segment_selector 8
  ; 0b0000000000001 0 00
  ; cpl and rpl are 0
  ; table identificator 0 (global descriptor table)
  ; index 1

%define kernel_code_segment_selector 16
  ; 0b0000000000010 0 00
  ; cpl and rpl are 0
  ; table identificator 0 (global descriptor table)
  ; index 2

%define SECTORS (KERNEL_SIZE + 511) / 512

mov ax, 0
mov ds, ax
mov ax, 0x07E0
mov es, ax ;setting [es : bx] buffer


;preparing stack
cli
xor ax, ax
mov ss, ax
mov sp, 0x7C00

mov cl, 2 ;number of first sector
mov ch, 0 ;number of first cilinder
mov dh, 0 ;number of first head
mov bx, 0x0 ;setting [es : bx]

mov si, 0 ;counter of bytes

load:
  mov ah, 0x02
  mov al, 1

  int 0x13 ;reading of chs
  jc print_error ;error if carry

  mov ax, es
  add ax, 0x20 ;increasing [es:bx] by 512
  mov es, ax

  inc si ;increasing counter of read bytes
  cmp si, SECTORS ;comparing with N and finishing if >=
  jae next
  inc cl ;changing coordinates
  cmp cl, 19
  jne .same_head
    mov cl, 1
    inc dh
    cmp dh, 2
    jne .same_cilinder
      inc ch
      mov dh, 0
    .same_cilinder:
  .same_head:
  jmp load



print_error:
  jmp print_error

next:
lgdt [pseudo_descriptor]
cld

mov eax, cr0
or eax, 1
mov cr0, eax

jmp kernel_code_segment_selector:first ;tramplin

[BITS 32]
first:
  mov ax, kernel_data_segment_selector
  mov ds, ax
  mov ss, ax
  mov es, ax
  mov fs, ax
  mov gs, ax

[EXTERN kernel_entry]
call kernel_entry

pseudo_descriptor:
  dw 47
  dd gdt

align 8
gdt:
  .null_descriptor: dq 0
  [GLOBAL kernel_data_segment_descriptor]
  kernel_data_segment_descriptor:
    dw 0xFFFF ;limit 15:00
    dw 0 ;base 15:00
    db 0 ;base 23:16
    db 0b10010010
    ; accessed flag 0
    ; write-enable 1
    ; some heresy 0
    ; executable 0 (data segment)
    ; common segement 1
    ; dpl 0b00
    ; present flag 1
    db 0b11001111
    ; limit 19:16
    ; avaiable 0
    ; l-flag, but we don't use it
    ; some heresy about 16-bit mode
    ; granularity 1
    db 0 ;base 31:24
  [GLOBAL kernel_code_segment_descriptor]
  kernel_code_segment_descriptor:
    dw 0xFFFF ;limit 15:00
    dw 0 ;base 15:00
    db 0 ;base 23:16
    db 0b10011010
    ; accessed flag 0
    ; read-enable 1
    ; comforming flag 0
    ; executable 1 (code segment)
    ; common segement 1
    ; dpl 0b00
    ; present flag 1
    db 0b11001111
    ; limit 19:16
    ; avaiable 0
    ; l-flag, but we don't use it
    ; some heresy about 16-bit mode
    ; granularity 1
    db 0 ;base 31:24

  .app_data_segment_descriptor:
    dw 0xFFFF ;limit 15:00
    dw 0 ;base 15:00
    db 0 ;base 23:16
    db 0b11110010
    ; accessed flag 0
    ; write-enable 1
    ; some heresy 0
    ; executable 0 (data segment)
    ; common segement 1
    ; dpl 0b11
    ; present flag 1
    db 0b11001111
    ; limit 19:16
    ; avaiable 0
    ; l-flag, but we don't use it
    ; some heresy about 16-bit mode
    ; granularity 1
    db 0 ;base 31:24

  .app_code_segment_descriptor:
    dw 0xFFFF ;limit 15:00
    dw 0 ;base 15:00
    db 0 ;base 23:16
    db 0b11111010
    ; accessed flag 0
    ; read-enable 1
    ; comforming flag 0
    ; executable 1 (code segment)
    ; common segement 1
    ; dpl 0b11
    ; present flag 1
    db 0b11001111
    ; limit 19:16
    ; avaiable 0
    ; l-flag, but we don't use it
    ; some heresy about 16-bit mode
    ; granularity 1
    db 0 ;base 31:24
  [GLOBAL tss_descriptor]
  tss_descriptor:
    dw 0x67 ;limit 15:0
    dw 0 ;base 15:0
    db 0 ;base 23:16
    db 0b10001001
    ; 1001 type (0x9 == task isn't executed rn, 0xB == task executed)
    ; 0 fixed
    ; 00 dpl
    ; 1 present bit
    db 0b00000000
    ; 0000 limit 19:16
    ; 0 avaiable bit
    ; 00 fixed
    ; 0 granularity bit
    db 0 ;base 31:24

times 510-($-$$) db 0
dw 0xAA55
