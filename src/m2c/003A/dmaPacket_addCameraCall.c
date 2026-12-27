#include "common.h"

typedef union QWord {
    u64 d[2];
    u32 w[4];
} QWord;

typedef struct Obj3F8 {
    u8 pad0[0x3F8];
    u32 x3F8;
} Obj3F8;

typedef struct Ctx834 {
    u8 pad0[0x834];
    Obj3F8 *x834;
} Ctx834;

/* DMA "call" tag: ADDR in the upper word, ID 5 */
QWord *dmaPacket_addCameraCall(QWord *p, Ctx834 *c) {
    if (c->x834 != 0) {
        QWord *r = p + 1;
        p->d[0] = ((u64)c->x834->x3F8 << 32) | 0x50000000;
        p->d[1] = 0;
        return r;
    }
    return p;
}
