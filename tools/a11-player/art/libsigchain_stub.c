/* libsigchain_stub.c — minimal ABI-compatible replacement for A11 libsigchain.
 *
 * ART calls these to install its crash handler chain.  On QNX the real
 * libsigchain cannot find the runtime's SetSpecialSignalHandlerFn (QNX's
 * dlsym(RTLD_DEFAULT) does not search a PIE), so it logs and the subsequent
 * signal path re-enters.  The stub accept the registrations and lets the
 * probe's own fault handlers remain installed.
 */
#include <stddef.h>

int AddSpecialSignalHandlerFn(int signal, void *fn) { (void)signal; (void)fn; return 0; }
int RemoveSpecialSignalHandlerFn(int signal, void *fn) { (void)signal; (void)fn; return 0; }
int EnsureFrontOfChain(int signal) { (void)signal; return 0; }
int SkipAddSignalHandler(int signal) { (void)signal; return 0; }

void async_safe_write_log(int prio, const char *tag, const char *msg)
{
    (void)prio; (void)tag; (void)msg;
}

int async_safe_format_log(int prio, const char *tag, const char *fmt, ...)
{
    (void)prio; (void)tag; (void)fmt;
    return 0;
}

int async_safe_format_log_va_list(int prio, const char *tag, const char *fmt,
                                  void *ap)
{
    (void)prio; (void)tag; (void)fmt; (void)ap;
    return 0;
}

int async_safe_format_fd(int fd, const char *fmt, ...)
{
    (void)fd; (void)fmt;
    return 0;
}

int async_safe_format_fd_va_list(int fd, const char *fmt, void *ap)
{
    (void)fd; (void)fmt; (void)ap;
    return 0;
}

int async_safe_format_buffer(char *buf, size_t size, const char *fmt, ...)
{
    (void)buf; (void)size; (void)fmt;
    return 0;
}

int async_safe_format_buffer_va_list(char *buf, size_t size, const char *fmt,
                                     void *ap)
{
    (void)buf; (void)size; (void)fmt; (void)ap;
    return 0;
}

void async_safe_fatal_no_abort(const char *fmt, ...) { (void)fmt; }
void async_safe_fatal_va_list(const char *tag, const char *fmt, void *ap)
{
    (void)tag; (void)fmt; (void)ap;
}
int Send(int fd, const char *msg) { (void)fd; (void)msg; return 0; }
