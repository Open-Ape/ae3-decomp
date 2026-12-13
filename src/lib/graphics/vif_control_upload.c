#include "common.h"

extern u64 *func_003AFD98(u64 *packet, u16 qwc, u8 tag, u32 address, u32 vif0, u32 vif1);
extern void func_003BD2E0(u32 *out, const void *source);

/* Upload three V4-32 values, then two scalar words and MSCAL(1). */
u32 *func_003B57C0(u64 *packet, const void *source, u8 clipping, u32 value)
{
    u32 cursor = (u32)func_003AFD98(packet, 4, 0x10, 0, 0x01000101, 0x6c038000);
    u32 *words = (u32 *)cursor;
    words[0] = 0x190;
    words[1] = 0x3f4;
    words[2] = 0x3f2;
    func_003BD2E0(words + 4, source);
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
