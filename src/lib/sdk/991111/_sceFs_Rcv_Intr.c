#include "common.h"

/* EE fileio RPC receive handler (Sony libkernl, EE GCC 2.9-991111 -O2).
 * Picks the receive buffer for this packet, reads it uncached, copies the reply data back to the caller and
 * wakes the waiting thread (iSignalSema, or clears it from the wait list when the semaphore id is negative). */

typedef struct {
    int n1;
    int n2;
    char *p1;
    char *p2;
    unsigned char b1[64];
    unsigned char b2[64];
} _sceFsAlign;

extern int D_006A1820;
extern int D_006A1818;
extern u8 D_0076CC40[][0x440];
extern volatile int D_006A1798[32];

void *memcpy(void *, const void *, unsigned int);
int iSignalSema(int sema);

void _sceFs_Rcv_Intr(int *pkt, void *param)
{
    int id;
    int i;
    char *buf;
    int sema;
    int cmd;
    void *dst;
    int size;
    void *dst2;
    unsigned int size2;
    char *p;
    char *u;

    id = 0;
    if (D_006A1820)
        id = pkt[3];
    {
        /* uncached view of the receive buffer; the id variable is reused for the KSEG mask */
        u32 t = (u32)D_0076CC40[id];
        D_006A1818 = id;
        id = 0x20000000;
        buf = (char *)(t | id);
    }
    memcpy(&sema, buf, 4);
    memcpy(&cmd, buf + 4, 4);
    memcpy(&dst, buf + 8, 4);
    memcpy(&size, buf + 12, 4);
    if (sema >= 0)
        memcpy(dst, buf + 16, size);

    switch (cmd) {
    case 2: {
        _sceFsAlign *a = (_sceFsAlign *)(buf + 20);
        if (a->n1 > 0) {
            p = a->p1;
            u = (char *)((u32)p | 0x20000000);
            for (i = 0; i < a->n1; i++) {
                unsigned char c = a->b1[i];
                u[i] = c;
                p[i] = c;
            }
        }
        if (a->n2 > 0) {
            p = a->p2;
            u = (char *)((u32)p | 0x20000000);
            for (i = 0; i < a->n2; i++) {
                unsigned char c = a->b2[i];
                u[i] = c;
                p[i] = c;
            }
        }
        break;
    }
    case 11:
        if (*(int *)dst > 0) {
            memcpy(&dst2, buf + 20, 4);
            memcpy(dst2, buf + 24, 0x144);
        }
        break;
    case 12:
        memcpy(&dst2, buf + 20, 4);
        memcpy(dst2, buf + 24, 0x40);
        break;
    case 23:
    case 25:
    case 26:
        memcpy(&dst2, buf + 20, 4);
        memcpy(&size2, buf + 24, 4);
        if (size2 > 0x400)
            size2 = 0x400;
        memcpy(dst2, buf + 28, size2);
        break;
    }

    if (sema < 0) {
        sema = -sema;
        i = 0;
        while (i < 32) {
            if (D_006A1798[i] == sema) {
                D_006A1798[i] = -1;
                break;
            }
            i++;
        }
    } else {
        iSignalSema(sema);
    }
}
