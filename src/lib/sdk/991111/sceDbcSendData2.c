#include "common.h"

typedef struct {
    s32 a;
    s32 b;
    s32 size;
    u8 data[0xB4];
} DbcSendBuf;

typedef struct {
    u8 pad[0x28];
} DbcClient;

extern s32 DPRINT(const char *fmt, ...);
extern s32 WaitSema(s32 sema);
extern s32 SignalSema(s32 sema);
extern s32 sceSifCheckStatRpc(DbcClient *cd);
extern s32 sceSifCallRpc(DbcClient *cd, s32 fno, s32 mode, void *send, s32 ssize, void *recv, s32 rsize, void *end, void *endp);

extern char D_00728200[];
extern char D_00728230[];
extern char D_00728250[];
extern s32 D_00757E00;
extern s32 D_0069E334;
extern DbcSendBuf D_00757BC0[];
extern DbcClient D_007559B8[];

s32 sceDbcSendData2(s32 a, s32 b, s32 *size, u8 *data) {
    DbcSendBuf *p;
    s32 i;

    if (*size > 0x80) {
        DPRINT(D_00728200, *size);
        return 0;
    }
    WaitSema(D_00757E00);
    D_0069E334++;
    if (D_0069E334 >= 2)
        D_0069E334 = 0;
    p = &D_00757BC0[D_0069E334];
    p->a = a;
    p->b = b;
    p->size = *size;
    for (i = 0; i < *size; i++)
        p->data[i] = data[i];
    if (sceSifCheckStatRpc(&D_007559B8[D_0069E334]) == 1) {
        DPRINT(D_00728230);
        SignalSema(D_00757E00);
        return 0;
    }
    if (sceSifCallRpc(&D_007559B8[D_0069E334], D_0069E334, 1, &D_00757BC0[D_0069E334], 0x90,
                      &D_00757BC0[D_0069E334], 0x90, 0, 0) < 0) {
        DPRINT(D_00728250);
        SignalSema(D_00757E00);
        return 0;
    }
    SignalSema(D_00757E00);
    return 1;
}
