/*
 * QNX port: byte-wise, endian-independent Internet checksum.
 *
 * The original portable cksum() in this file sums native 16-bit words and
 * miscomputes on QNX/ARM (the guest's valid TCP SYN was rejected).  TinyEMU
 * never spans more than one mbuf here, so a simple big-endian byte loop is
 * both correct and adequate.
 *
 * Original file: Copyright (c) 1988, 1992, 1993 The Regents of the
 * University of California; BSD-3-Clause.  This replacement keeps the same
 * interface and is provided under the same terms.
 */
#include "slirp.h"

int cksum(struct mbuf *m, int len)
{
    uint32_t sum = 0;
    const uint8_t *p;
    int i, n;

    if (!m || m->m_len <= 0)
        return 0;
    p = mtod(m, const uint8_t *);
    n = m->m_len;
    if (len < n)
        n = len;

    for (i = 0; i + 1 < n; i += 2)
        sum += ((uint32_t)p[i] << 8) | p[i + 1];
    if (i < n)
        sum += (uint32_t)p[i] << 8;

    while (sum >> 16)
        sum = (sum & 0xffff) + (sum >> 16);
    return (~sum) & 0xffff;
}
