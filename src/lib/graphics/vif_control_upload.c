#include "common.h"

extern u64 *dmaPacket_addTag(u64 *packet, u16 qwc, u8 tag, s64 address, u32 vif0, s64 vif1);
extern void vu0_copyVector(u32 *out, const void *source);

/* Upload three V4-32 values, then two scalar words and MSCAL(1). */
u32 *dmaPacket_addMeshStart(u64 *packet, const void *source, u8 clipping, u32 value)
{
    u32 cursor = (u32)dmaPacket_addTag(packet, 4, 0x10, 0, 0x01000101, 0x6c038000);
    u32 *words = (u32 *)cursor;
    words[0] = 0x190;
    words[1] = 0x3f4;
    words[2] = 0x3f2;
    vu0_copyVector(words + 4, source);
    words[8] = 0;
    words[9] = clipping ? 0x8000 : 0;
    words[10] = 0;
    words[11] = value;
    words[12] = 0x60028003;
    words[13] = 0x15;
    words[14] = 0;
    words[15] = 0x14000001;
    cursor += 64;
    return (u32 *)cursor;
}
