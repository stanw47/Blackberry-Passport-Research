/* stub.s — link-time-only QNX libc symbols (session-29 recipe).
 *
 * The device libc.so.3 is stripped, so we define each imported symbol in a
 * local shared object with SONAME libc.so.3.  At runtime ldqnx resolves the
 * JUMP_SLOT/GLOB_DAT relocations by name against /usr/lib/libc.so.3.
 */
.syntax unified
.arm
.section .text
.macro FN name
.global \name
.type \name, %function
\name:
    b \name
.endm

FN __get_errno_ptr
FN ClockCycles
FN close
FN dispatch_create
FN iofunc_attr_init
FN iofunc_client_info_ext
FN iofunc_client_info_ext_free
FN iofunc_devctl_default
FN iofunc_func_init
FN iofunc_open_default
FN malloc
FN memcpy
FN memset
FN mmap_peer
FN mmap64
FN munmap
FN resmgr_attach
FN resmgr_block
FN resmgr_context_alloc
FN resmgr_context_free
FN resmgr_handler
FN resmgr_unblock
FN setgroups
FN setregid
FN setreuid
FN shm_ctl
FN shm_open
FN shm_unlink
FN snprintf
FN thread_pool_create
FN thread_pool_destroy
FN thread_pool_start
FN devctl
FN getenv
FN open
FN strlen
FN write
FN _init_libc
FN exit

.section .data
