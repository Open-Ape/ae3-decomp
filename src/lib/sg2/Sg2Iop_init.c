#include "common.h"

typedef struct {
    void *paddr;
    u32 pid;
    s32 tid;
    u32 mode;
    u32 command;
    void *buff;
    void *cbuff;
    void *func;
    void *para;
    void *serve;
} SifClient;

extern u8 D_00747080[];
extern SifClient D_0074B240;
extern u8 D_0074B280[];
s32 D_0072C624;
s32 D_0072C628;
s32 D_0072C62C;
s32 D_0072C630;

void *memset(void *, s32, u32);
s32 sceSifBindRpc(SifClient *, u32, s32);
s32 Sg2Callbacks_setAt(s32, void (*)());
void Sg2Iop_flush();

s32 Sg2Iop_init(void) {
    s32 i;

    memset(D_00747080, 0, 0x4000);
    D_0072C624 = 0;
    memset(D_0074B280, 0, 0x280);
    D_0072C630 = 0;
    D_0072C62C = 0;
    while (1) {
        if (sceSifBindRpc(&D_0074B240, 0x11223344, 0) < 0) {
            return -1;
        }
        for (i = 10000; i > 0; i--) {
        }
        if (D_0074B240.serve != 0) {
            break;
        }
    }
    Sg2Callbacks_setAt(4, Sg2Iop_flush);
    D_0072C628 = 1;
    return 0;
}
