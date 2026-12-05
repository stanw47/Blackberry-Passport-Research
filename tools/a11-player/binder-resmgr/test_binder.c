/* test_binder.c — host round-trip test for the binder core.
 *
 * Exercises: context-manager registration, BC_TRANSACTION -> BR_TRANSACTION
 * delivery to the owner thread, BC_REPLY -> BR_REPLY back to the sender, and
 * the unknown-handle failure path.
 */
#include "binder_abi.h"
#include "binder_core.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MSG_CAP 1024
#define WRITE_OFF 48
#define READ_OFF 512

static int failures;

#define CHECK(cond, msg) do { \
    if (!(cond)) { printf("FAIL: %s\n", msg); failures++; } \
    else { printf("ok: %s\n", msg); } \
} while (0)

static void msg_init(uint8_t *m, uint32_t read_size)
{
    memset(m, 0, MSG_CAP);
    struct binder_write_read bwr;
    memset(&bwr, 0, sizeof(bwr));
    bwr.read_size = read_size;
    bwr.read_buffer = read_size ? READ_OFF : 0;
    memcpy(m, &bwr, sizeof(bwr));
}

static uint32_t put_txn(uint8_t *m, uint32_t cmd, uint32_t handle,
                        uint64_t ptr, uint32_t code,
                        const void *data, uint32_t len)
{
    uint32_t off = WRITE_OFF;
    memcpy(m + off, &cmd, 4);
    off += 4;

    struct binder_transaction_data txn;
    memset(&txn, 0, sizeof(txn));
    if (cmd == BC_REPLY)
        txn.target.ptr = ptr;
    else
        txn.target.handle = handle;
    txn.code = code;
    txn.data_size = len;
    txn.data.ptr.buffer = off + sizeof(txn);   /* offset into the message */
    memcpy(m + off, &txn, sizeof(txn));
    off += sizeof(txn);
    if (len)
        memcpy(m + off, data, len);
    /* The payload lives outside the write stream; data.ptr.buffer addresses it
     * by message offset, so write_size counts only command + header. */
    return 4 + (uint32_t)sizeof(txn);
}

static void build(uint8_t *m, uint32_t cmd, uint32_t handle, uint64_t ptr,
                  uint32_t code, const void *data, uint32_t len,
                  uint32_t read_size)
{
    msg_init(m, read_size);
    uint32_t w = put_txn(m, cmd, handle, ptr, code, data, len);
    struct binder_write_read *b = (struct binder_write_read *)m;
    b->write_size = w;
    b->write_buffer = WRITE_OFF;
}

static struct binder_transaction_data *read_txn(uint8_t *m, uint32_t *cmd_out)
{
    uint32_t cmd;
    memcpy(&cmd, m + READ_OFF, 4);
    if (cmd_out)
        *cmd_out = cmd;
    return (struct binder_transaction_data *)(m + READ_OFF + 4);
}

int main(void)
{
    struct binder_state *s = (struct binder_state *)malloc(binder_state_size());
    uint8_t *msg = (uint8_t *)malloc(MSG_CAP);
    if (!s || !msg)
        return 2;

    binder_state_init(s);
    binder_thread_register(s, 0);   /* server */
    binder_thread_register(s, 1);   /* client */

    CHECK(binder_set_context_mgr(s, 0, 0x1000, 0x2000) == 0,
          "server registers as context manager (handle 0)");

    /* client -> handle 0 */
    build(msg, BC_TRANSACTION, 0, 0, 42, "hello", 5, 256);
    CHECK(binder_write_read(s, 1, msg, MSG_CAP, MSG_CAP) == 0, "client send ok");
    struct binder_write_read *bwr = (struct binder_write_read *)msg;
    CHECK(bwr->read_consumed == 0, "client gets no immediate reply");

    /* server reads */
    msg_init(msg, 256);
    CHECK(binder_write_read(s, 0, msg, MSG_CAP, MSG_CAP) == 0, "server read ok");
    bwr = (struct binder_write_read *)msg;
    uint32_t cmd = 0;
    struct binder_transaction_data *t = read_txn(msg, &cmd);
    CHECK(bwr->read_consumed > 0, "server received a transaction");
    CHECK(cmd == BR_TRANSACTION, "command is BR_TRANSACTION");
    CHECK(t->code == 42, "transaction code preserved");
    CHECK(t->data_size == 5, "payload size preserved");
    CHECK(memcmp(msg + READ_OFF + t->data.ptr.buffer, "hello", 5) == 0,
          "payload delivered at a message offset");
    CHECK(t->target.ptr == 0x1000, "transaction target is the server node pointer");

    /* server replies */
    uint64_t node_ptr = t->target.ptr;
    build(msg, BC_REPLY, 0, node_ptr, 42, "world", 5, 0);
    CHECK(binder_write_read(s, 0, msg, MSG_CAP, MSG_CAP) == 0, "server reply ok");

    /* client reads the reply */
    msg_init(msg, 256);
    CHECK(binder_write_read(s, 1, msg, MSG_CAP, MSG_CAP) == 0, "client read ok");
    bwr = (struct binder_write_read *)msg;
    t = read_txn(msg, &cmd);
    CHECK(cmd == BR_REPLY, "command is BR_REPLY");
    CHECK(t->data_size == 5, "reply payload size preserved");
    CHECK(memcmp(msg + READ_OFF + t->data.ptr.buffer, "world", 5) == 0,
          "reply payload delivered to the originating thread");

    /* unknown handle -> BR_FAILED_REPLY to the sender */
    build(msg, BC_TRANSACTION, 99, 0, 7, "x", 1, 0);
    CHECK(binder_write_read(s, 1, msg, MSG_CAP, MSG_CAP) == 0, "send to bad handle ok");
    msg_init(msg, 256);
    CHECK(binder_write_read(s, 1, msg, MSG_CAP, MSG_CAP) == 0, "client read (fail) ok");
    t = read_txn(msg, &cmd);
    CHECK(cmd == BR_FAILED_REPLY, "unknown handle yields BR_FAILED_REPLY");

    printf(failures ? "\nRESULT: %d FAILURE(S)\n" : "\nRESULT: ALL PASS\n", failures);
    return failures ? 1 : 0;
}
