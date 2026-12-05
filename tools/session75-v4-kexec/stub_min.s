.syntax unified
.arm
.section .text
.macro FN name
.global \name
.type \name, %function
\name:
    b \name
.endm

FN open
FN read
FN close
FN pread64
FN pwrite64
FN write
FN exit
FN _init_libc
FN procmgr_ability
FN mmap64
FN mmap_device_memory
FN mprotect
FN mem_offset64
FN msync
FN munmap
FN munmap_device_memory

.section .data
.global errno
.type errno, %object
errno:
    .word 0

