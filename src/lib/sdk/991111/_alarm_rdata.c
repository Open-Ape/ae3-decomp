#include "common.h"

s32 isceSifSendCmd(u32 cid, void *packet, s32 packet_size, void *src, void *dest, s32 size);

typedef struct {
    u8 pad[0x24];
    void *src;
    void *dest;
    s32 size;
} RdataPkt;

s32 _alarm_rdata(s32 id, u16 time, void *unused, RdataPkt *pkt)
{
    if (isceSifSendCmd(0x80000008, pkt, 0x40, pkt->src, pkt->dest, pkt->size) == 0) {
        return 0x800;
    }
    return 0;
}
