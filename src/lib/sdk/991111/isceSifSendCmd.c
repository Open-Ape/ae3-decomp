#include "common.h"

s32 _sceSifSendCmd(s32 cid, s32 mode, void *pkt, s32 pktsize, void *src, void *dest, s32 size);

s32 isceSifSendCmd(s32 cid, void *pkt, s32 pktsize, void *src, void *dest, s32 size)
{
    return _sceSifSendCmd(cid, 1, pkt, pktsize, src, dest, size);
}
