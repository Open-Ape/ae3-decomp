#include "common.h"

/* SIF RPC packet free: zero rpc_id (0x18), clear the "allocated" bit 0 of rec_id (0x10).
 * Built with EE GCC 2.9-991111 (-O2 -G0), which keeps the mask 0xFFFFFFFE as lui/ori. */
typedef struct {
    u8 hdr[0x10];
    u32 rec_id;
    u32 pkt_addr;
    s32 rpc_id;
} SifRpcPkt;

void _sceRpcFreePacket(SifRpcPkt *pkt)
{
    pkt->rpc_id = 0;
    pkt->rec_id &= ~1;
}
