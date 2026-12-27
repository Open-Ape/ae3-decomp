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
extern u64 *(*DebugPrimitive_BatchColor_vtable[])(Packet *, u64 *);
extern u64 *(*DebugPrimitive_vtable[])(Packet *, u64 *);
u64 *dmaPacket_addGsRegister(u64 *, u64, u64);
/* The call passes the flag address to this empty cleanup routine. */
void DebugPrimitiveFlags_destruct(u8 *);

/* Sets the color for the following lines of a series that is drawn at once. */
void DbgDraw_setBatchColor(void *self, s128 point)
{
    Context *ctx = &D_0073F210;
    Packet p;
    u64 *next;

    if (!ctx->disabled) {
        p.vt = DebugPrimitive_BatchColor_vtable;
        p.flags[0] = 1;
        p.flags[1] = 1;
        p.flags[2] = 0;
        p.point = point;
        next = dmaPacket_addGsRegister(ctx->cursor, 71, 0x71000);
        next = dmaPacket_addGsRegister(next, 66, p.flags[2] ? 42 : 68);
        ctx->cursor = p.vt[0](&p, next);
        p.vt = DebugPrimitive_vtable;
        DebugPrimitiveFlags_destruct(p.flags);
    }
}
