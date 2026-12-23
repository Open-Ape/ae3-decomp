#include "common.h"

typedef struct {
    u8 pad[0x1C];
    u8 *pkt_table;
    s32 pkt_table_len;
} RpcData;

void *_sceRpcGetFPacket(RpcData *rpc_data);

void *_sceRpcGetFPacket2(RpcData *rpc_data, s32 rid)
{
    if (rid < 0 || rid >= rpc_data->pkt_table_len) {
        return _sceRpcGetFPacket(rpc_data);
    }
    return rpc_data->pkt_table + rid * 64;
}
