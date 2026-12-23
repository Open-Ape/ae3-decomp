#include "common.h"

typedef struct {
    u8 pad[0x14];
    s32 pkt_addr; /* 0x14 */
    s32 unk18;
    s32 client;   /* 0x1C */
    s32 cid;      /* 0x20 */
    void *server; /* 0x24 */
    void *buff;   /* 0x28 */
} SifRpcRendPkt;

typedef struct {
    u8 pad[0x14];
    s32 pkt_addr; /* 0x14 */
    s32 unk18;
    s32 client;   /* 0x1C */
    s32 sid;      /* 0x20 */
} SifRpcBindPkt;

typedef struct {
    s32 sid;
    void *func;
    void *buff;
} SifRpcServerData;

extern SifRpcRendPkt *_sceRpcGetFPacket(void *data);
extern SifRpcServerData *_search_svdata(s32 sid, void *data);
extern s32 isceSifSendCmd(s32 cid, void *pkt, s32 size, void *src, void *dst, s32 n);
extern s32 iSetTimerAlarm(u64 clock, void *handler, void *arg);
extern u64 _alarm_bind(s32 id, u64 t0, u64 t1, void *arg);

void _request_bind(SifRpcBindPkt *bind, void *data)
{
    SifRpcRendPkt *rend;
    SifRpcServerData *sd;
    s32 client, pkt_addr;

    rend = _sceRpcGetFPacket(data);
    pkt_addr = bind->pkt_addr;
    client = bind->client;
    rend->pkt_addr = pkt_addr;
    rend->client = client;
    rend->cid = 0x80000009;
    sd = _search_svdata(bind->sid, data);
    if (sd == NULL) {
        rend->server = NULL;
        rend->buff = NULL;
    } else {
        rend->server = sd;
        rend->buff = sd->buff;
    }
    if (isceSifSendCmd(0x80000008, rend, 0x40, 0, 0, 0) == 0) {
        iSetTimerAlarm(0x800, _alarm_bind, rend);
    }
}
