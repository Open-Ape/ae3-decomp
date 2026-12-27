#include "common.h"

/* The VIF stream issues FLUSHE before each V4-32 UNPACK. */
extern u64 *dmaPacket_addTag(u64 *packet, s32 qwc, s32 id, s64 addr, u32 vif0, s64 vif1);
extern void I3dMatrix_copy(void *dst, const void *src);
extern void I3dVector_copy(void *dst, const void *src);

u64 *dmaPacket_addBillboardAxes(u64 *packet, const void *source)
{
    u64 *payload = dmaPacket_addTag(packet, 3, 0x10, 0, 0x10000000, 0x6c0303ee);
    I3dMatrix_copy(payload, source);
    return payload + 6;
}

u64 *dmaPacket_addBillboardTexRect(u64 *packet, const void *source)
{
    u64 *payload = dmaPacket_addTag(packet, 1, 0x10, 0, 0x10000000, 0x6c0103f1);
    I3dVector_copy(payload, source);
    return payload + 2;
}
