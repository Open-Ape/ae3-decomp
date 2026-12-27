#include "common.h"

typedef struct { void *h0; s32 h4; s32 h8; u8 pad[0xC]; } E;
typedef struct { E e[2]; u8 pad[0x10]; s32 h40; s32 h44; } S;
s32 Ipicture_startDecoding(void *, void *);

/* Starts decoding in the alternate picture buffer if available and records the pending input only on success. */
s32 enemy_MonkeyRobotDisplay_tryStartDecoding(S *p, s32 v) {
    s32 k;
    E *e;
    if (p->h44 != 0) {
        return 0;
    }
    k = p->h40 ^ 1;
    e = &p->e[k];
    if (e->h0 == NULL) {
        return 0;
    }
    if (e->h8 >= 0) {
        return 0;
    }
    if (Ipicture_startDecoding(e, v) == 0) {
        return 0;
    }
    p->h44 = v;
    p->h40 = k;
    return 1;
}
