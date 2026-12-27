#include "common.h"
/* Each VU quadword holds four indices, with bit 15 set on marked entries. */
u32 *i3dStripBatch_packIndices(u32 *out, const u8 *marked, s32 count)
{
    s32 qwc = (u32)(count + 3) >> 2;
    s32 i, lane, index = 0;
    for (i = 0; i < qwc; i++) {
        u32 *qword = (u32 *)((u32)(i * 16) + (u32)out);
        for (lane = 3; lane >= 0; lane--) {
            *qword = marked[index] ? index + 0x8000 : index;
            index++;
            qword++;
        }
    }
    return out;
}
