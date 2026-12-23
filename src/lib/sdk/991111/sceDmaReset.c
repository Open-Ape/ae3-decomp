#include "common.h"

typedef struct {
    volatile u32 chcr;
    u32 p0[3];
    volatile u32 madr;
    u32 p1[3];
    volatile u32 qwc;
    u32 p2[3];
    volatile u32 tadr;
    u32 p3[3];
    volatile u32 as0;
    u32 p4[3];
    volatile u32 as1;
    u32 p5[3];
    u32 p6[8];
    volatile u32 sadr;
} sceDmaChcr;

typedef struct {
    u8 sts;
    u8 std;
    u8 mfd;
    u8 rcyc;
    u16 rbsr;
    u16 rbor;
    u32 pad[3];
} sceDmaEnv;

#define D_CTRL (*(volatile u32 *)0x1000E000)
#define D_STAT (*(volatile u32 *)0x1000E010)

extern s32 D_007288D0[];
extern sceDmaChcr *D_0069E5D0[];

s32 memclr(void *p, s32 n);
s32 sceDmaPutEnv(sceDmaEnv *env);

s32 sceDmaReset(s32 mode) {
    sceDmaEnv env;
    s32 ret;
    s32 i;

    ret = D_CTRL & 1;
    for (i = 0; i < 10; i++) {
        if (D_007288D0[i] != 0) {
            D_0069E5D0[i]->sadr = 0;
            D_0069E5D0[i]->chcr = 0;
            D_0069E5D0[i]->tadr = 0;
            D_0069E5D0[i]->madr = 0;
            D_0069E5D0[i]->as1 = 0;
            D_0069E5D0[i]->as0 = 0;
        }
    }
    D_STAT = 0xFF1F;
    *(u32 *)0x1000E010 = D_STAT & 0xFF1F0000;
    memclr(&env, sizeof(env));
    sceDmaPutEnv(&env);
    if (mode == 1) {
        D_CTRL = D_CTRL | 1;
    }
    return ret;
}
