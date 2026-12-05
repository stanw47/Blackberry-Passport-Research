/* art_stub.s — link-time QNX libc symbols for the ART probe + compat lib. */
.syntax unified
.arm
.section .text
.macro FN name
.global \name
.type \name, %function
\name:
    b \name
.endm

FN _init_libc
FN exit
FN abort
FN write
FN read
FN readlink
FN pread64
FN pwrite64
FN pwrite
FN fwrite
FN memcpy
FN memmove
FN memset
FN strlen
FN strcmp
FN dlopen
FN dlsym
FN dlerror
FN dlclose
FN dladdr
FN open
FN close
FN _exit
FN sigaction
FN sigemptyset
FN setitimer
FN snprintf
FN vsnprintf
FN mprotect

.section .data
