#include "common.h"
typedef struct { u8 b[64]; } E;
typedef struct {
    u8 pad0[0x14];
    E *buf;
    s32 count;
    u8 pad1c[0x24 - 0x1C];
    s32 index;
} Ring;
E *_sceRpcGetFPacket(Ring *p) {
    s32 i = p->index % p->count;
    E *r = &p->buf[i];
    p->index = i + 1;
    return r;
}
