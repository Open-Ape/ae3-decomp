#include "common.h"

typedef struct {
    u8 hdr[0x10];
    s32 cmd;
    s32 value;
} SifPkt;

extern SifPkt D_0063F840;
s32 sceSifSendCmd(u32 cid, void *pkt, s32 size, void *src, void *dst, s32 n);

s32 func_001DD130(void *self, s32 cmd, s32 value)
{
    D_0063F840.cmd = cmd;
    D_0063F840.value = value;
    return sceSifSendCmd(0x80000001, &D_0063F840, 0x18, 0, 0, 0);
}
