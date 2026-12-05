/* resmgr_qnx.c — QNX binding for the A11 binder resmgr.
 *
 * Built against the real BB10/QNX 6.6 target headers (tools/qnx-sdk), not
 * hand-declared prototypes.  Modelled on the decompiled RIM driver:
 *   main(): setgid/setuid 1000, dispatch, thread pool, resmgr_attach("/dev/binder")
 *   devctl: VERSION -> 8, CFG -> shm + mmap_peer, WRITE_READ -> binder_core.
 *
 * Binder dcmds use AOSP's Linux _IOC encoding.  QNX's own _IOW swaps the
 * direction bits, so binder_abi.h deliberately does not use <sys/ioctl.h>.
 */
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/iofunc.h>
#include <sys/dispatch.h>
#include <sys/mman.h>
#include <sys/neutrino.h>
#include <devctl.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <errno.h>
#include <stdint.h>

#include "binder_abi.h"
#include "binder_core.h"

/* BB10 extension not present in the 10.2 headers we build against.
 * RIM calls it as mmap_peer(ctp->info.pid, NULL, size, PROT_READ|PROT_WRITE,
 * MAP_SHARED, fd, 0, NULL), verified in the decompiled CFG branch. */
extern void *mmap_peer(pid_t pid, void *addr, size_t len, int prot, int flags,
                       int fd, off64_t off, void *opt);
extern int munmap_peer(pid_t pid, void *addr, size_t len);

/* QNX 8.0 does not export the BB10 mmap_peer/munmap_peer helpers.  The CFG
 * transaction-memory path needs them, but the protocol handshake does not;
 * provide stubs so the resmgr loads and VERSION/WRITE_READ can be tested. */
void *mmap_peer(pid_t pid, void *addr, size_t len, int prot, int flags,
                int fd, off64_t off, void *opt)
{
    (void)pid; (void)addr; (void)len; (void)prot; (void)flags;
    (void)fd; (void)off; (void)opt;
    errno = ENOSYS;
    return MAP_FAILED;
}

int munmap_peer(pid_t pid, void *addr, size_t len)
{
    (void)pid; (void)addr; (void)len;
    errno = ENOSYS;
    return -1;
}

/* Our CFG contract (the WS3 client shim will speak this).
 * The stock RIM layout puts size at msg+0x114 and client_va at msg+0x110;
 * we keep a compact struct at the start of the devctl payload instead. */
struct binder_cfg {
    uint32_t size;        /* in:  transaction area size */
    uint32_t client_va;   /* out: client mapping VA */
    uint32_t reserved[2];
};

#define BINDER_TXN 0xC03C620Bu  /* RIM's TXN dcmd, kept for compatibility */

static struct binder_state *g_state;
static void *g_shm;
static uint32_t g_shm_size;
static int64_t g_va_delta;

static int slot_for_client(resmgr_context_t *ctp)
{
    int slot = binder_thread_for_pid(g_state, ctp->info.pid);
    return slot;
}

/* Equivalent of RIM's isAndroidClient(): accept the Android system uid,
 * the Android player uid/gid, or a member of the player group. */
static int is_android_client(resmgr_context_t *ctp)
{
    struct _client_info *info = NULL;
    int ok = 0;

    if (iofunc_client_info_ext(ctp, 0, &info, IOFUNC_CLIENTINFO_GETGROUPS) != 0)
        return 0;

    if (info->cred.euid == 0 || info->cred.euid == 800 ||
        info->cred.euid == 1000 || info->cred.egid == 1000) {
        ok = 1;
    } else {
        for (uint32_t i = 0; i < info->cred.ngroups; i++) {
            if (info->cred.grouplist[i] == 1000) {
                ok = 1;
                break;
            }
        }
    }
    iofunc_client_info_ext_free(&info);
    return ok;
}

static int binder_cfg(resmgr_context_t *ctp, uint8_t *data, uint32_t len,
                      uint32_t *reply_len)
{
    struct binder_cfg cfg;
    char name[64];
    int fd;
    void *srv, *cli;

    if (len < sizeof(cfg))
        return EINVAL;
    memcpy(&cfg, data, sizeof(cfg));

    if (g_shm)
        return EBUSY;                 /* one area per resmgr for now */
    if (cfg.size < 4096 || cfg.size > (8u << 20) || (cfg.size & 0xfff))
        return EINVAL;

    snprintf(name, sizeof(name), "/dev/shmem/binder_%llu",
             (unsigned long long)ClockCycles());
    fd = shm_open(name, O_RDWR | O_CREAT | O_EXCL, 0600);
    if (fd < 0)
        return errno;
    shm_unlink(name);

    if (shm_ctl(fd, SHMCTL_ANON | SHMCTL_LAZY, 0, cfg.size) == -1) {
        int e = errno;
        close(fd);
        return e;
    }

    srv = mmap64(NULL, cfg.size, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
    if (srv == MAP_FAILED) {
        int e = errno;
        close(fd);
        return e;
    }
    cli = mmap_peer(ctp->info.pid, NULL, cfg.size,
                    PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0, NULL);
    if (cli == MAP_FAILED) {
        int e = errno;
        munmap(srv, cfg.size);
        close(fd);
        return e;
    }
    close(fd);

    g_shm = srv;
    g_shm_size = cfg.size;
    g_va_delta = (int64_t)(uintptr_t)cli - (int64_t)(uintptr_t)srv;

    cfg.client_va = (uint32_t)(uintptr_t)cli;
    memcpy(data, &cfg, sizeof(cfg));
    *reply_len = sizeof(cfg);
    return EOK;
}

static int binder_devctl(resmgr_context_t *ctp, io_devctl_t *msg,
                         iofunc_ocb_t *ocb)
{
    uint32_t dcmd = (uint32_t)msg->i.dcmd;
    uint8_t *data = (uint8_t *)(msg + 1);
    uint32_t nbytes = msg->i.nbytes;
    uint32_t msglen = ctp->info.msglen;
    uint32_t data_len = msglen > sizeof(io_devctl_t)
                            ? msglen - (uint32_t)sizeof(io_devctl_t)
                            : 0;

    if (!is_android_client(ctp))
        return EACCES;

    switch (dcmd) {
    case BINDER_VERSION: {
        struct binder_version v;
        if (((dcmd >> 16) & 0x3fff) != sizeof(v))
            return EINVAL;
        v.protocol_version = BINDER_CURRENT_PROTOCOL_VERSION; /* 8 */
        memcpy(data, &v, sizeof(v));
        return _RESMGR_PTR(ctp, data, sizeof(v));
    }

    case BINDER_SET_CONTEXT_MGR: {
        int slot = slot_for_client(ctp);
        if (slot < 0)
            return ENOMEM;
        /* AOSP passes no meaningful argument; the local node ptr is 0. */
        if (binder_set_context_mgr(g_state, slot, 0, 0) != 0)
            return EBUSY;
        return EOK;
    }

    case BINDER_SET_MAX_THREADS:
        return EOK;

    case BINDER_THREAD_EXIT: {
        int slot = slot_for_client(ctp);
        if (slot >= 0)
            binder_thread_exit(g_state, slot);
        return EOK;
    }

    case BINDER_WRITE_READ: {
        int slot = slot_for_client(ctp);
        struct binder_write_read bwr;
        uint32_t need;

        if (slot < 0)
            return ENOMEM;
        if (data_len < sizeof(bwr))
            return EINVAL;
        if (binder_write_read(g_state, slot, data, data_len, data_len) != 0)
            return EINVAL;

        memcpy(&bwr, data, sizeof(bwr));
        need = nbytes;
        if (bwr.read_size &&
            bwr.read_buffer + bwr.read_size > need)
            need = (uint32_t)(bwr.read_buffer + bwr.read_size);
        if (need > data_len)
            need = data_len;
        return _RESMGR_PTR(ctp, data, need);
    }

    case 0xC108620Cu: {           /* RIM CFG */
        uint32_t reply = 0;
        int rc = binder_cfg(ctp, data, data_len, &reply);
        if (rc != EOK)
            return rc;
        return _RESMGR_PTR(ctp, data, reply);
    }

    case BINDER_TXN:
        return EOK;

    default:
        return iofunc_devctl_default(ctp, msg, ocb);
    }
}

static void blog(const char *s)
{
    write(2, s, strlen(s));
}

int main(void)
{
    dispatch_t *dpp;
    resmgr_attr_t rattr;
    iofunc_attr_t attr;
    resmgr_connect_funcs_t connect_funcs;
    resmgr_io_funcs_t io_funcs;
    thread_pool_attr_t pool_attr;
    thread_pool_t *pool;
    const char *attach_path = getenv("BINDER_PATH");

    if (!attach_path || !attach_path[0])
        attach_path = "/dev/binder";
    blog("B0\n");

    /* The stock driver runs as uid/gid 1000, the Android player. */
    setgroups(0, NULL);
    setregid(1000, 1000);
    setreuid(1000, 1000);
    blog("B1\n");

    g_state = (struct binder_state *)malloc(binder_state_size());
    if (!g_state)
        return 1;
    binder_state_init(g_state);
    blog("B2\n");

    dpp = dispatch_create();
    if (!dpp)
        return 1;
    blog("B3\n");

    memset(&rattr, 0, sizeof(rattr));
    rattr.nparts_max = 8;
    rattr.msg_max_size = 0x2000;   /* 8 KiB devctl messages */

    iofunc_func_init(_RESMGR_CONNECT_NFUNCS, &connect_funcs,
                     _RESMGR_IO_NFUNCS, &io_funcs);
    connect_funcs.open = iofunc_open_default;
    io_funcs.devctl = binder_devctl;
    blog("B4\n");

    iofunc_attr_init(&attr, S_IFNAM | 0660, NULL, NULL);
    attr.gid = 1000;
    blog("B5\n");

    if (resmgr_attach(dpp, &rattr, attach_path, _FTYPE_ANY, 0,
                      &connect_funcs, &io_funcs, &attr) == -1) {
        { char eb[64]; int en=snprintf(eb,sizeof(eb),"B6- attach failed errno=%d\n",errno); if(en>0) write(2,eb,(size_t)en); }
        return 1;
    }
    blog("B6\n");

    memset(&pool_attr, 0, sizeof(pool_attr));
    pool_attr.handle = dpp;
    pool_attr.context_alloc = resmgr_context_alloc;
    pool_attr.block_func = resmgr_block;
    pool_attr.unblock_func = resmgr_unblock;
    pool_attr.handler_func = resmgr_handler;
    pool_attr.context_free = resmgr_context_free;
    pool_attr.lo_water = 2;
    pool_attr.increment = 1;
    pool_attr.hi_water = 4;
    pool_attr.maximum = 16;

    pool = thread_pool_create(&pool_attr, 0);
    if (!pool)
        return 1;

    thread_pool_start(pool);
    thread_pool_destroy(pool);
    return 0;
}
