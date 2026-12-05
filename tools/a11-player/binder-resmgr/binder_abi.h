/* binder_abi.h ??? Android 11 (API 30) binder ABI, 64-bit wire format.
 *
 * The Passport's LOS 18.1 libbinder is ELF32 but speaks this ABI
 * (BINDER_WRITE_READ == 0xC0306201), verified in session 78.
 *
 * The ioctl encoding here is Linux generic _IOC (AOSP), NOT QNX's ioctl.h:
 * QNX swaps the direction bits, which is exactly why RIM needed its own
 * command words (BC_TRANSACTION 0x80286300 vs AOSP 0x40406300).  All macros
 * are BINDER_-prefixed so they can coexist with <sys/ioctl.h>/<devctl.h>.
 */
#ifndef BINDER_ABI_H
#define BINDER_ABI_H

#include <stdint.h>

typedef uint64_t binder_uintptr_t;
typedef uint64_t binder_size_t;

/* --- ioctl encoding (Linux generic _IOC, ARM) --- */
#define IOC_NRSHIFT 0
#define IOC_TYPESHIFT 8
#define IOC_SIZESHIFT 16
#define IOC_DIRSHIFT 30

#define IOC_NONE 0u
#define IOC_WRITE 1u
#define IOC_READ 2u

#define BINDER_IOC(dir, type, nr, size) \
    ((uint32_t)(((uint32_t)(dir) << IOC_DIRSHIFT) | \
                ((uint32_t)(type) << IOC_TYPESHIFT) | \
                ((uint32_t)(nr) << IOC_NRSHIFT) | \
                ((uint32_t)(size) << IOC_SIZESHIFT)))

#define BINDER_IO(type, nr) BINDER_IOC(IOC_NONE, (type), (nr), 0)
#define BINDER_IOW(type, nr, size) BINDER_IOC(IOC_WRITE, (type), (nr), sizeof(size))
#define BINDER_IOR(type, nr, size) BINDER_IOC(IOC_READ, (type), (nr), sizeof(size))
#define BINDER_IOWR(type, nr, size) BINDER_IOC(IOC_READ | IOC_WRITE, (type), (nr), sizeof(size))

struct binder_write_read {
    binder_size_t write_size;
    binder_size_t write_consumed;
    binder_uintptr_t write_buffer;
    binder_size_t read_size;
    binder_size_t read_consumed;
    binder_uintptr_t read_buffer;
};  /* 48 bytes */

struct binder_transaction_data {
    union {
        uint32_t handle;
        binder_uintptr_t ptr;
    } target;
    binder_uintptr_t cookie;
    uint32_t code;
    uint32_t flags;
    uint32_t sender_pid;
    uint32_t sender_euid;
    binder_size_t data_size;
    binder_size_t offsets_size;
    union {
        struct {
            binder_uintptr_t buffer;
            binder_uintptr_t offsets;
        } ptr;
        uint8_t buf[8];
    } data;
};  /* 64 bytes */

struct flat_binder_object {
    uint32_t type;   /* BINDER_TYPE_* */
    uint32_t flags;
    union {
        binder_uintptr_t binder;
        uint32_t handle;
    };
    binder_uintptr_t cookie;
};  /* 24 bytes */

struct binder_ptr_cookie {
    binder_uintptr_t ptr;
    binder_uintptr_t cookie;
};

struct binder_handle_cookie {
    uint32_t handle;
    binder_uintptr_t cookie;
} __attribute__((packed));

struct binder_pri_desc {
    int32_t priority;
    uint32_t desc;
};

struct binder_version {
    int32_t protocol_version;
};

#define BINDER_WRITE_READ BINDER_IOWR('b', 1, struct binder_write_read)
#define BINDER_SET_MAX_THREADS BINDER_IOW('b', 5, uint32_t)
#define BINDER_SET_CONTEXT_MGR BINDER_IOW('b', 7, int32_t)
#define BINDER_THREAD_EXIT BINDER_IOW('b', 8, int32_t)
#define BINDER_VERSION BINDER_IOWR('b', 9, struct binder_version)
#define BINDER_GET_NODE_DEBUG_INFO BINDER_IOWR('b', 11, struct binder_node_debug_info)

#define BINDER_CURRENT_PROTOCOL_VERSION 8

/* --- command words (AOSP encoding) --- */
#define BC_TRANSACTION BINDER_IOW('c', 0, struct binder_transaction_data)
#define BC_REPLY BINDER_IOW('c', 1, struct binder_transaction_data)
#define BC_ACQUIRE_RESULT BINDER_IOW('c', 2, uint32_t)
#define BC_FREE_BUFFER BINDER_IOW('c', 3, binder_uintptr_t)
#define BC_INCREFS BINDER_IOW('c', 4, uint32_t)
#define BC_ACQUIRE BINDER_IOW('c', 5, uint32_t)
#define BC_RELEASE BINDER_IOW('c', 6, uint32_t)
#define BC_DECREFS BINDER_IOW('c', 7, uint32_t)
#define BC_INCREFS_DONE BINDER_IOW('c', 8, struct binder_ptr_cookie)
#define BC_ACQUIRE_DONE BINDER_IOW('c', 9, struct binder_ptr_cookie)
#define BC_ATTEMPT_ACQUIRE BINDER_IOW('c', 10, struct binder_pri_desc)
#define BC_REGISTER_LOOPER BINDER_IO('c', 11)
#define BC_ENTER_LOOPER BINDER_IO('c', 12)
#define BC_EXIT_LOOPER BINDER_IO('c', 13)
#define BC_REQUEST_DEATH_NOTIFICATION BINDER_IOW('c', 14, struct binder_handle_cookie)
#define BC_CLEAR_DEATH_NOTIFICATION BINDER_IOW('c', 15, struct binder_handle_cookie)
#define BC_DEAD_BINDER_DONE BINDER_IOW('c', 16, binder_uintptr_t)
#define BC_TRANSACTION_SG BINDER_IOW('c', 17, struct binder_transaction_data_sg)
#define BC_REPLY_SG BINDER_IOW('c', 18, struct binder_transaction_data_sg)

#define BR_ERROR BINDER_IOR('r', 0, uint32_t)
#define BR_OK BINDER_IO('r', 1)
#define BR_TRANSACTION BINDER_IOR('r', 2, struct binder_transaction_data)
#define BR_REPLY BINDER_IOR('r', 3, struct binder_transaction_data)
#define BR_ACQUIRE BINDER_IOR('r', 4, struct binder_ptr_cookie)
#define BR_RELEASE BINDER_IOR('r', 5, struct binder_ptr_cookie)
#define BR_INCREFS BINDER_IOR('r', 6, struct binder_ptr_cookie)
#define BR_DECREFS BINDER_IOR('r', 7, struct binder_ptr_cookie)
#define BR_DEAD_BINDER BINDER_IOR('r', 15, binder_uintptr_t)
#define BR_DEAD_REPLY BINDER_IO('r', 17)
#define BR_TRANSACTION_COMPLETE 0x00007206u
#define BR_NOOP 0x0000720cu
#define BR_SPAWN_LOOPER 0x0000720du
#define BR_FINISHED 0x0000720eu
#define BR_FROZEN_REPLY 0x00007212u
#define BR_CLEAR_DEATH_NOTIFICATION_DONE 0x80087210u
#define BR_FAILED_REPLY BINDER_IO('r', 18)

#define BINDER_TYPE_BINDER 0x73622a85       /* 's','b','*',0x85 */
#define BINDER_TYPE_WEAK_BINDER 0x77622a85  /* 'w','b','*',0x85 */
#define BINDER_TYPE_HANDLE 0x73682a85       /* 's','h','*',0x85 */
#define BINDER_TYPE_WEAK_HANDLE 0x77682a85  /* 'w','h','*',0x85 */
#define BINDER_TYPE_FD 0x66642a85           /* 'f','d','*',0x85 */
#define BINDER_TYPE_FDA 0x66646185          /* 'f','d','a',0x85 */
#define BINDER_TYPE_PTR 0x70742a85          /* 'p','t','*',0x85 */

/* Compile-time proof of the wire ABI.  These must hold for every build. */
typedef char binder_abi_check_bwr[(sizeof(struct binder_write_read) == 48) ? 1 : -1];
typedef char binder_abi_check_txn[(sizeof(struct binder_transaction_data) == 64) ? 1 : -1];
typedef char binder_abi_check_ioctl[(BINDER_WRITE_READ == 0xC0306201u) ? 1 : -1];
typedef char binder_abi_check_version[(BINDER_VERSION == 0xC0046209u) ? 1 : -1];
typedef char binder_abi_check_ctxmgr[(BINDER_SET_CONTEXT_MGR == 0x40046207u) ? 1 : -1];
typedef char binder_abi_check_bc_txn[(BC_TRANSACTION == 0x40406300u) ? 1 : -1];
typedef char binder_abi_check_br_txn[(BR_TRANSACTION == 0x80407202u) ? 1 : -1];

#endif

