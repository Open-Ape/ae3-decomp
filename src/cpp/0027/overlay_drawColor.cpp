#include "common.h"

struct Vec4;

struct ElemRef {
    Vec4 *const p;
    const s32 i;
    ElemRef(Vec4 *p_, s32 i_) : p(p_), i(i_) {}
    operator f32() const;
};

struct Vec4 {
    u128 q;
    ElemRef operator[](s32 i) { return ElemRef(this, i); }
};

inline ElemRef::operator f32() const
{
    u128 t;
    /* matching device: extract the selected lane with mtsab and qfsrv. */
    __asm__("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(i * 4), "r"(p->q));
    f32 f;
    /* matching device: read the low word as a scalar. */
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(t));
    return f;
}

extern "C" {
u64 *dmaPacket_addTag(u64 *, s32, s32, s64, u32, s64);
u64 *dmaPacket_addGsRegister(u64 *, u64, u64);
u32 RenderContext_beginLastPacket(void *);
s32 RenderContext_endLastPacket(void *, s32);
extern s32 pictureHeight;
}

struct Point {
    u8 pad[0x20];
    Vec4 pos;
};

extern "C" void overlay_drawColor(void *self, Point *point, u64 color)
{
    u8 opaque = 0;
    if (point->pos[2] >= 0.99f) {
        opaque = 1;
    }

    u64 *p = (u64 *)RenderContext_beginLastPacket(self);
    s64 width = pictureHeight;
    u64 blend = 1;
    if (!opaque) {
        color = (color & 0xFF000000ULL) | (0xFFFFFF - (color & 0xFFFFFF));
        blend = 0x81;
    }
    p = dmaPacket_addGsRegister(p, 0x42, blend);
    p = dmaPacket_addGsRegister(p, 0x47, 0x31001);
    p = dmaPacket_addTag(p, 3, 0x10, 0, 0, 0x50000003);
    p[3] = color;
    u64 half = (u64)width >> 1;
    p[0] = (0x11ULL << 58) | 0x8001;
    p[1] = 0x5510;
    p[4] = ((0x800 - half) << 20) | 0x7000;
    p[5] = ((0x800 + half) << 20) | 0x9000;
    p[2] = 0x46;
    /* matching device: keep the packet cursor increment separate from the argument move. */
    register u64 *end asm("a1");
    p += 6;
    __asm__("move %0,%1" : "=r"(end) : "r"(p));
    RenderContext_endLastPacket(self, (s32)end);
}
