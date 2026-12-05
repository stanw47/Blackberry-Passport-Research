#ifndef BINDER_CORE_H
#define BINDER_CORE_H

#include <stdint.h>
#include <stddef.h>

struct binder_state;

size_t binder_state_size(void);
void binder_state_init(struct binder_state *s);
int binder_thread_register(struct binder_state *s, int tid);
int binder_thread_for_pid(struct binder_state *s, int pid);
int binder_thread_exit(struct binder_state *s, int tid);
int binder_set_context_mgr(struct binder_state *s, int tid,
                           uint64_t ptr, uint64_t cookie);
int binder_node_create(struct binder_state *s, int tid,
                       uint64_t ptr, uint64_t cookie, uint32_t *handle);
int binder_write_read(struct binder_state *s, int tid, uint8_t *msg,
                      uint32_t msg_len, uint32_t msg_cap);

#endif
