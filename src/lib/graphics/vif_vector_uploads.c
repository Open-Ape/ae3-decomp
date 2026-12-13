#include "common.h"

/* The VIF stream issues FLUSHE before each V4-32 UNPACK. */
extern u64 *func_003AFD98(u64 *packet, s32 qwc, s32 id, void *addr, u32 vif0, u32 vif1);
extern void func_003BDC50(void *dst, const void *src);
extern void func_003BDC30(void *dst, const void *src);

u64 *func_003B2D30(u64 *packet, const void *source)
{
    u64 *payload = func_003AFD98(packet, 3, 0x10, NULL, 0x10000000, 0x6c0303ee);
    func_003BDC50(payload, source);
    return payload + 6;
}

u64 *func_003B2D90(u64 *packet, const void *source)
{
    u64 *payload = func_003AFD98(packet, 1, 0x10, NULL, 0x10000000, 0x6c0103f1);
    func_003BDC30(payload, source);
    return payload + 2;
}
