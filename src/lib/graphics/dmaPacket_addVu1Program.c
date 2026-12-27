#include "common.h"

typedef struct {
    u32 w[4];
} __attribute__((aligned(16))) Q;

extern u8 D_00629140[];
extern u8 D_0062C77F[];
extern Q D_00720C80;
extern Q D_00720C90;

static inline void SetTag(u64 *t, u32 qwc, u32 id, void *addr)
{
    t[1] = 0;
    t[0] = ((u64)(u32)addr << 32) | (u64)qwc | ((u64)id << 28);
}

static inline u64 MakeTag(u32 qwc, u32 id)
{
    return (u64)qwc | ((u64)id << 28);
}

u8 *dmaPacket_addVu1Program(u8 *p)
{
    u8 *tag;
    Q tmp;

    SetTag((u64 *)p, (u32)(D_0062C77F - D_00629140) >> 4, 3, D_00629140);
    p += 16;
    tag = p;
    p += 8;
    *(u32 *)p = 0;
    p += 4;
    *(u32 *)p = 0x31000000;
    p += 4;
    tmp = D_00720C80;
    *(Q *)p = tmp;
    p += 16;
    *(u32 *)p = 0;
    p += 4;
    *(u32 *)p = 0;
    p += 4;
    *(u32 *)p = 0;
    p += 4;
    *(u32 *)p = 0x30000000;
    p += 4;
    tmp = D_00720C90;
    *(Q *)p = tmp;
    p += 16;
    *(u64 *)tag = MakeTag((u32)(p - tag - 16) >> 4, 1);
    return p;
}
