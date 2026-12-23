#include "common.h"

typedef struct {
    u8 b0;
    u8 b1;
    u8 b2;
    u8 b3;
    u16 h4;
    u16 h6;
    u32 w8;
    void *wC;
} IpuArg;

extern volatile s32 D_0062EB90;
extern IpuArg *D_0062EB94;
extern volatile s32 D_0062EBAC;
extern s32 D_0072D840;

s32 DIntr(void);
s32 EIntr(void);
void func_00100E64(IpuArg *a);

void func_00101298(void) {
    s32 s;

    if (D_0062EB90 < 0) {
        return;
    }
    s = DIntr();
    if (D_0062EBAC < 0) {
        s32 i = D_0062EB90;
        IpuArg *p = &D_0062EB94[i];

        D_0062EBAC = p->b1;
        D_0072D840 = D_0062EB90;
        func_00100E64(&D_0062EB94[D_0062EBAC]);
    }
    if (s) {
        EIntr();
    }
}
