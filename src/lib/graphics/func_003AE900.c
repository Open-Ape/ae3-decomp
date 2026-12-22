#include "common.h"

/* A colour followed by two (distance, alpha) pairs. Field names are inferred. */
typedef union {
    u128 q;
    struct { f32 nearZ, nearAlpha, farZ, farAlpha; } f;
} FogRange;
typedef struct { u128 color; FogRange range; } Fog;
typedef struct { f32 x, y, bias, slope; u64 rgb; u32 next; } FogArgs;

s32 func_003B3CE0(void *, s32);
u32 *func_003B3D80(char *);
u32 *func_003AEA18(u32 *, FogArgs *);
s32 func_003B3D88(char *, u32 *);

/* Clamp a colour to 0..1, scale it to 255 and pack its first three lanes into 24 bits. */
static inline u32 pack_color(const u128 *color)
{
    u32 rgb;

    /* matching device: the VU0 clamp and conversion and the MMI packs have no C equivalent. */
    __asm__(
        "lqc2 $vf6,0(%1)\n\t"
        "vmaxx.xyzw $vf6,$vf6,$vf0x\n\t"
        "vminiw.xyzw $vf6,$vf6,$vf0w\n\t"
        "qmtc2 %2,$vf5\n\t"
        "vmulx.xyzw $vf6,$vf6,$vf5x\n\t"
        "vftoi0.xyzw $vf4,$vf6\n\t"
        "qmfc2 %0,$vf4\n\t"
        "ppach %0,$0,%0\n\t"
        "ppacb %0,$0,%0"
        : "=&r"(rgb) : "r"(color), "r"(0x437F0000));
    return rgb << 8 >> 8;
}

/* Build the fog values from a colour and two distances, then link them into the packet chain. */
FogArgs *func_003AE900(char *work, Fog *fog)
{
    FogArgs *p = (FogArgs *)func_003B3CE0(work, 2);
    f32 one = 1.0f;
    f32 nearZ, nearValue, farZ, farValue, d;
    u32 *start;

    p->rgb = pack_color(&fog->color);
    farValue = (one - fog->range.f.farAlpha) * 255.0f;
    farZ = fog->range.f.farZ;
    nearZ = fog->range.f.nearZ;
    nearValue = (one - fog->range.f.nearAlpha) * 255.0f;
    d = (farZ * (nearValue - farValue)) / (farZ - nearZ);
    p->x = 0;
    p->y = 0;
    p->slope = nearZ * d;
    p->bias = nearValue - d;
    start = func_003B3D80(work);
    p->next = (u32)start << 4 >> 4;
    func_003B3D88(work, func_003AEA18(start, p));
    return p;
}
