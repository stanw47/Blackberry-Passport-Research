/* binder_core.c — protocol core for the A11 binder resmgr.
 *
 * Portable: no QNX dependencies. The QNX binding (resmgr_qnx.c) feeds it one
 * devctl message and gets back the reply bytes.
 *
 * Wire rules recovered from the decompiled RIM driver (session 77):
 *   - one devctl message carries [write stream][read area];
 *   - write_buffer/read_buffer and every flat object pointer are OFFSETS into
 *     that message, not host pointers;
 *   - CFG returns the client mapping VA; the driver keeps client_va - server_va.
 *
 * Routing model (session 79): nodes are owned by the thread that created them
 * (BINDER_SET_CONTEXT_MGR for handle 0); a BC_TRANSACTION is queued to the
 * owner thread as BR_TRANSACTION and carries the originating thread id so that
 * BC_REPLY can be routed back as BR_REPLY.
 */
#include "binder_abi.h"
#include "binder_core.h"
#include <string.h>

#define MAX_THREADS 64
#define MAX_NODES 256
#define QUEUE_DEPTH 8
#define MAX_XFER 1024

struct binder_xfer {
    uint32_t cmd;
    struct binder_transaction_data txn;
    uint32_t data_size;
    uint8_t data[MAX_XFER];
    int origin;          /* thread that must receive the reply */
    uint64_t target_ptr; /* node pointer for the peer */
    uint64_t target_cookie;
};

struct binder_thread {
    int in_use;
    int pid;                 /* QNX client pid owning this slot, -1 if anonymous */
    int head, tail, count;
    struct binder_xfer q[QUEUE_DEPTH];
    int pending_origin;      /* origin of the transaction being handled */
    uint64_t pending_target;
    uint64_t pending_cookie;
};

struct binder_node {
    uint32_t handle;
    uint64_t ptr;
    uint64_t cookie;
    int owner;
};

struct binder_state {
    struct binder_node nodes[MAX_NODES];
    int node_count;
    struct binder_thread threads[MAX_THREADS];
    int context_mgr;
    uint32_t max_threads;
    uint8_t *shm;
    uint32_t shm_size;
    int64_t va_delta;
};

size_t binder_state_size(void)
{
    return sizeof(struct binder_state);
}

void binder_state_init(struct binder_state *s)
{
    memset(s, 0, sizeof(*s));
    s->context_mgr = -1;
    s->max_threads = 15;
}

int binder_thread_register(struct binder_state *s, int tid)
{
    if (tid < 0 || tid >= MAX_THREADS)
        return -1;
    s->threads[tid].in_use = 1;
    return 0;
}

/* Map a QNX client pid to a queue slot.  Binder transactions are handled by
 * any thread of the target process, so the routing unit is the process, not
 * the QNX thread.  Slots are reused only when the pid is already known. */
int binder_thread_for_pid(struct binder_state *s, int pid)
{
    int free_slot = -1;
    for (int i = 0; i < MAX_THREADS; i++) {
        if (s->threads[i].in_use && s->threads[i].pid == pid)
            return i;
        if (!s->threads[i].in_use && free_slot < 0)
            free_slot = i;
    }
    if (free_slot < 0)
        return -1;
    s->threads[free_slot].in_use = 1;
    s->threads[free_slot].pid = pid;
    return free_slot;
}

int binder_thread_exit(struct binder_state *s, int tid)
{
    if (tid < 0 || tid >= MAX_THREADS)
        return -1;
    s->threads[tid].in_use = 0;
    s->threads[tid].pid = 0;
    s->threads[tid].head = s->threads[tid].tail = s->threads[tid].count = 0;
    return 0;
}

static struct binder_node *node_by_handle(struct binder_state *s, uint32_t h)
{
    for (int i = 0; i < s->node_count; i++)
        if (s->nodes[i].handle == h)
            return &s->nodes[i];
    return 0;
}

static struct binder_node *node_add(struct binder_state *s, int owner,
                                    uint64_t ptr, uint64_t cookie)
{
    if (s->node_count >= MAX_NODES)
        return 0;
    struct binder_node *n = &s->nodes[s->node_count];
    n->handle = (uint32_t)s->node_count;
    n->ptr = ptr;
    n->cookie = cookie;
    n->owner = owner;
    s->node_count++;
    return n;
}

int binder_set_context_mgr(struct binder_state *s, int tid,
                           uint64_t ptr, uint64_t cookie)
{
    if (s->context_mgr >= 0)
        return -1;
    struct binder_node *n = node_add(s, tid, ptr, cookie);
    if (!n)
        return -1;
    s->context_mgr = (int)n->handle;
    return 0;
}

int binder_node_create(struct binder_state *s, int tid,
                       uint64_t ptr, uint64_t cookie, uint32_t *handle)
{
    struct binder_node *n = node_add(s, tid, ptr, cookie);
    if (!n)
        return -1;
    if (handle)
        *handle = n->handle;
    return 0;
}

static int enqueue(struct binder_state *s, int tid, uint32_t cmd,
                   const struct binder_transaction_data *txn,
                   const uint8_t *data, uint32_t len, int origin,
                   uint64_t target_ptr, uint64_t target_cookie)
{
    if (tid < 0 || tid >= MAX_THREADS || !s->threads[tid].in_use)
        return -1;
    if (len > MAX_XFER)
        return -1;
    struct binder_thread *t = &s->threads[tid];
    if (t->count >= QUEUE_DEPTH)
        return -1;
    struct binder_xfer *x = &t->q[t->tail];
    x->cmd = cmd;
    x->txn = *txn;
    x->data_size = len;
    if (len)
        memcpy(x->data, data, len);
    x->origin = origin;
    x->target_ptr = target_ptr;
    x->target_cookie = target_cookie;
    t->tail = (t->tail + 1) % QUEUE_DEPTH;
    t->count++;
    return 0;
}

/* Copy one queued transfer into the caller's read area.
 * Returns bytes written, 0 if empty, -1 on error. */
static int deliver(struct binder_state *s, int tid, uint8_t *out, uint32_t cap)
{
    struct binder_thread *t = &s->threads[tid];
    if (!t->count)
        return 0;
    struct binder_xfer *x = &t->q[t->head];

    /* BR_FAILED_REPLY / BR_DEAD_REPLY are bare command words: AOSP sends no
     * transaction header after them. */
    if (x->cmd == BR_FAILED_REPLY || x->cmd == BR_DEAD_REPLY) {
        if (cap < 4)
            return -1;
        memcpy(out, &x->cmd, 4);
        t->head = (t->head + 1) % QUEUE_DEPTH;
        t->count--;
        return 4;
    }

    uint32_t hdr = 4 + (uint32_t)sizeof(struct binder_transaction_data);
    uint32_t need = hdr + x->data_size;
    if (cap < need)
        return -1;

    memcpy(out, &x->cmd, 4);
    struct binder_transaction_data txn = x->txn;
    txn.data_size = x->data_size;
    txn.offsets_size = 0;
    txn.data.ptr.buffer = hdr;
    txn.data.ptr.offsets = hdr + x->data_size;
    if (x->cmd == BR_TRANSACTION) {
        /* the recipient sees the node it exported, not the sender's handle */
        txn.target.ptr = x->target_ptr;
        txn.cookie = x->target_cookie;
    } else {
        /* BR_REPLY carries no target node */
        txn.target.ptr = 0;
        txn.cookie = 0;
    }
    memcpy(out + 4, &txn, sizeof(txn));
    if (x->data_size)
        memcpy(out + hdr, x->data, x->data_size);

    if (x->cmd == BR_TRANSACTION) {
        t->pending_origin = x->origin;
        t->pending_target = x->target_ptr;
        t->pending_cookie = x->target_cookie;
    }
    t->head = (t->head + 1) % QUEUE_DEPTH;
    t->count--;
    return (int)need;
}

static int handle_command(struct binder_state *s, int tid, uint8_t *msg,
                          uint32_t msg_len, uint32_t cmd, uint8_t *payload,
                          uint32_t avail)
{
    switch (cmd) {
    case BC_ENTER_LOOPER:
    case BC_EXIT_LOOPER:
    case BC_REGISTER_LOOPER:
        binder_thread_register(s, tid);
        return 0;

    case BC_INCREFS:
    case BC_ACQUIRE:
    case BC_RELEASE:
    case BC_DECREFS:
        return avail >= 4 ? 4 : -1;

    case BC_FREE_BUFFER:
        return avail >= 8 ? 8 : -1;

    case BC_TRANSACTION: {
        if (avail < sizeof(struct binder_transaction_data))
            return -1;
        struct binder_transaction_data txn;
        memcpy(&txn, payload, sizeof(txn));

        struct binder_node *n = node_by_handle(s, txn.target.handle);
        if (!n) {
            struct binder_transaction_data r;
            memset(&r, 0, sizeof(r));
            r.code = txn.code;
            enqueue(s, tid, BR_FAILED_REPLY, &r, 0, 0, tid, 0, 0);
            return (int)sizeof(txn);
        }

        uint32_t off = (uint32_t)txn.data.ptr.buffer;
        if (txn.data_size > MAX_XFER || off + txn.data_size > msg_len)
            return -1;
        enqueue(s, n->owner, BR_TRANSACTION, &txn, msg + off,
                (uint32_t)txn.data_size, tid, n->ptr, n->cookie);
        return (int)sizeof(txn);
    }

    case BC_REPLY: {
        if (avail < sizeof(struct binder_transaction_data))
            return -1;
        struct binder_transaction_data txn;
        memcpy(&txn, payload, sizeof(txn));

        int origin = s->threads[tid].pending_origin;
        if (origin < 0 || origin >= MAX_THREADS)
            return (int)sizeof(txn);
        uint32_t off = (uint32_t)txn.data.ptr.buffer;
        if (txn.data_size > MAX_XFER || off + txn.data_size > msg_len)
            return -1;
        enqueue(s, origin, BR_REPLY, &txn, msg + off,
                (uint32_t)txn.data_size, tid, s->threads[tid].pending_target,
                s->threads[tid].pending_cookie);
        return (int)sizeof(txn);
    }

    default:
        return -1;
    }
}

/* BINDER_WRITE_READ (64-bit ABI).
 * msg points at the devctl message; bwr fields are offsets into it.
 */
int binder_write_read(struct binder_state *s, int tid, uint8_t *msg,
                      uint32_t msg_len, uint32_t msg_cap)
{
    struct binder_write_read bwr;
    if (msg_len < sizeof(bwr))
        return -1;
    binder_thread_register(s, tid);
    memcpy(&bwr, msg, sizeof(bwr));

    if (bwr.write_size) {
        uint32_t pos = (uint32_t)bwr.write_buffer;
        uint32_t end = pos + (uint32_t)bwr.write_size;
        if (end > msg_len)
            return -1;

        while (pos + 4 <= end) {
            uint32_t cmd;
            memcpy(&cmd, msg + pos, 4);
            pos += 4;
            int used = handle_command(s, tid, msg, msg_len, cmd, msg + pos,
                                      end - pos);
            if (used < 0)
                return -1;
            pos += (uint32_t)used;
        }
        bwr.write_consumed = pos - (uint32_t)bwr.write_buffer;
    } else {
        bwr.write_consumed = 0;
    }

    uint32_t read_used = 0;
    if (bwr.read_size && bwr.read_buffer) {
        if ((uint32_t)bwr.read_buffer + (uint32_t)bwr.read_size > msg_cap)
            return -1;
        int n = deliver(s, tid, msg + (uint32_t)bwr.read_buffer,
                        (uint32_t)bwr.read_size);
        if (n < 0)
            return -1;
        read_used = (uint32_t)n;
    }
    bwr.read_consumed = read_used;

    memcpy(msg, &bwr, sizeof(bwr));
    return 0;
}
