#include "common.h"

extern void **D_00649434;
u32 func_003B7740(void *, f32);
u64 *func_003AFE58(u64 *, u64, u64);
u64 func_003B1248(s32, s32, s32);
u64 *func_003B0A48(u64 *, u64, u64, u64);
void func_003B7798(void *, u64 *);

void func_0031A888(s32 x, s32 y, s32 w, s32 h, u32 color, s32 z, s32 index)
{
    void *ctx = D_00649434[index];
    /* matching device: keep the packet pointer in s8 across both vertex conversions. */
    register u64 *packet asm("$30");
    u64 first, second;
    u64 rgba = color;

    packet = func_003AFE58((u64 *)func_003B7740(ctx, 0.0f), 0x42, 0x8000000044ULL);
    first = func_003B1248(x, y, z);
    second = func_003B1248(x + w, y + h, z);
    func_003B7798(ctx, func_003B0A48(packet, first, second, rgba));
}
