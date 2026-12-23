#include "common.h"

/* Inferred from the packet on the stack and its first virtual call. */
typedef struct Packet Packet;
struct Packet {
    u64 *(**vt)(Packet *, u64 *);
    u8 flags[3];
    s128 point;
};

typedef struct {
    u8 pad;
    u8 disabled;
    u8 pad2[10];
    u64 *cursor;
} Context;

extern Context D_0073F210;
extern u64 *(*D_006AF100[])(Packet *, u64 *);
extern u64 *(*D_006AF178[])(Packet *, u64 *);
u64 *func_003AFE58(u64 *, u64, u64);
/* The call passes the flag address to this empty cleanup routine. */
void func_00505DD0(u8 *);

void func_00248280(void *self, s128 point)
{
    Context *ctx = &D_0073F210;
    Packet p;
    u64 *next;

    if (!ctx->disabled) {
        p.vt = D_006AF100;
        p.flags[0] = 1;
        p.flags[1] = 1;
        p.flags[2] = 0;
        p.point = point;
        next = func_003AFE58(ctx->cursor, 71, 0x71000);
        next = func_003AFE58(next, 66, p.flags[2] ? 42 : 68);
        ctx->cursor = p.vt[0](&p, next);
        p.vt = D_006AF178;
        func_00505DD0(p.flags);
    }
}
