#include "common.h"

typedef struct {
    s32 a0;
    s32 a1;
    s32 size;
    u8 data[0x80];
    s32 ret;
} RpcBuf;

extern s32 D_00757E00;
extern RpcBuf D_00755A40;
extern u8 D_00755940[];
extern char D_007282C0[];
extern s32 WaitSema(s32);
extern s32 SignalSema(s32);
extern s32 DPRINT(const char *, ...);
extern s32 sceSifCallRpc(void *, u32, u32, void *, s32, void *, s32, void *, void *);

s32 sceDbcReceiveData(s32 arg0, s32 arg1, s32 *size, u8 *out)
{
    RpcBuf *b;
    s32 ret;
    s32 i;

    WaitSema(D_00757E00);
    b = &D_00755A40;
    b->a0 = arg0;
    b->a1 = arg1;
    b->size = *size;
    if (sceSifCallRpc(D_00755940, 0x8000131A, 0, b, 0x90, b, 0x90, 0, 0) < 0) {
        DPRINT(D_007282C0);
        SignalSema(D_00757E00);
        return 0;
    }
    ret = b->ret;
    if (ret >= 0) {
        *size = b->size;
        for (i = 0; i < b->size; i++) {
            out[i] = b->data[i];
        }
        ret = b->ret;
    }
    SignalSema(D_00757E00);
    return ret;
}
