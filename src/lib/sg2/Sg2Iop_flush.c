#include "common.h"

typedef struct {
    s32 a0;
    s32 a1;
    s32 a2;
    s32 a3;
    s32 state;
} SgReq;

typedef struct {
    u8 pad[0x184];
    s32 busy;
} SgRecv;

s32 DIntr(void);
s32 EIntr(void);
s32 Sg2Iop_queueCommand(s32, s32, s32, s32);
s32 sceSifCallRpc(void *, u32, u32, void *, s32, void *, s32, void *, void *);

extern SgReq D_0074B280[];
extern SgRecv D_0074B080;
extern u8 D_0074B240[];
extern u8 D_00747080[];
s32 D_0072C624;
s32 D_0072C628;
s32 D_0072C630;

void Sg2Iop_flush(void) {
    s32 old = DIntr();
    SgReq *r = &D_0074B280[D_0072C630];

    if (r->state == -1) {
        D_0074B080.busy = 1;
        r->state = -2;
        Sg2Iop_queueCommand(r->a0, r->a1, r->a2, r->a3);
    }
    if (old) {
        EIntr();
    }
    D_0072C628 = 0;
    sceSifCallRpc(D_0074B240, 0, 1, D_00747080, D_0072C624 << 4, &D_0074B080, 0x1C0, 0, 0);
    old = DIntr();
    D_0072C624 = 0;
    r = &D_0074B280[D_0072C630];
    if (r->state == -2 && D_0074B080.busy == 0) {
        r->state = 0;
        D_0072C630 = (D_0072C630 + 1) % 32;
    }
    if (old) {
        EIntr();
    }
}
