#include "common.h"

typedef struct {
    u16 length;
    u16 reserved;
    u16 protocol;
    u8 source;
    u8 destination;
} sceDeci2Hdr;

typedef struct {
    sceDeci2Hdr hdr;
    u32 id;
} TtyPacket;

typedef struct {
    volatile s32 socket;
    volatile s32 unk4;
    volatile s32 unk8;
    volatile s32 unkC;
    TtyPacket *wbuf;
    void *rbuf;
    s32 sema;
} TtyData;

extern TtyData D_0076A110;
extern u8 D_0076A140[];
extern u8 D_0076A280[];

void FlushCache(s32);
s32 sceDeci2Open(u16 protocol, void *opt, void (*handler)(s32, s32, void *));
void sceTtyHandler(s32 event, s32 param, void *opt);
s32 QueueInit(s32);

s32 sceTtyInit(void)
{
    TtyData *t;
    TtyPacket *p;

    FlushCache(0);
    t = &D_0076A110;
    D_0076A110.socket = sceDeci2Open(0x210, t, sceTtyHandler);
    if (D_0076A110.socket < 0) {
        return 0;
    }
    t->unkC = 0;
    t->unk4 = 0;
    t->unk8 = 0;
    t->rbuf = (void *)((u32)D_0076A280 | 0x20000000);
    t->wbuf = p = (TtyPacket *)((u32)D_0076A140 | 0x20000000);
    p->hdr.protocol = 0x210;
    p->hdr.source = 'E';
    p->hdr.destination = 'H';
    p->hdr.reserved = 0;
    p->id = 0;
    t->sema = QueueInit(0x100);
    return 1;
}
