target remote localhost:1234
set disassembly-flavor intel
symbol-file .tmp/thanos.elf
set architecture i8086
# Breakpoints must be hardware ones: while QEMU is paused (-S), BIOS and the
# bootloader overwrite RAM at 0x7c00 and 0x7e00, erasing software breakpoints.
hbreak *0x7C00
hbreak kernel_entry
commands
  # We are in protected 32-bit mode now, switch GDB to it as well.
  set architecture i386
end
hbreak jump_to_userspace


layout src
