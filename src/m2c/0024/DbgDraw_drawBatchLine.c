#include "common.h"

/* Inferred from the packet on the stack and its first virtual call. */
typedef struct Packet Packet;
struct Packet {
    u64 *(**vt)(Packet *, u64 *);
    u8 flags[3];
    s128 first, second;
};

typedef struct {
    u8 pad;
    u8 disabled;
    u8 pad2[10];
    u64 *cursor;
} Context;

extern Context D_0073F210;
extern u64 *(*DebugPrimitive_BatchLine_vtable[])(Packet *, u64 *);
extern u64 *(*DebugPrimitive_vtable[])(Packet *, u64 *);
u64 *dmaPacket_addGsRegister(u64 *, u64, u64);
/* The call passes the flag address to this empty cleanup routine. */
void DebugPrimitiveFlags_destruct(u8 *);

s128 simd_withW(s128, f32);

/* Draws a line between two points at once, in the color set last; only between the begin and the end of a series of
 * lines. */
void DbgDraw_drawBatchLine(void *self, s128 first, s128 second)
{
    Context *ctx = &D_0073F210;
    Packet p;
    u64 *next;
    u64 **cursor = &ctx->cursor;

    if (!ctx->disabled) {
        u8 *flags = p.flags;
        Packet *packet = &p;
        u64 mode;
        u64 command;

        p.vt = DebugPrimitive_BatchLine_vtable;
        p.flags[0] = 1;
        p.flags[1] = 1;
        p.flags[2] = 0;
        /* matching device: reload the initialized packet flags after the conversions. */
        asm("" : "+m"(p.flags));
        p.first = simd_withW(first, 1.0f);
        p.second = simd_withW(second, 1.0f);
        mode = 0x11001;
        if (p.flags[1])
            mode = 0x11000;
        next = ctx->cursor;
        if (p.flags[0]) {
            command = mode | 0x60000;
        } else {
            /* matching device: keep the two mode masks on separate paths. */
            asm("" : : "r"(mode));
            command = mode | 0x20000;
        }
        next = dmaPacket_addGsRegister(next, 71, command);
        next = dmaPacket_addGsRegister(next, 66, flags[2] ? 42 : 68);
        *cursor = packet->vt[0](packet, next);
        p.vt = DebugPrimitive_vtable;
        DebugPrimitiveFlags_destruct(flags);
    }
}
