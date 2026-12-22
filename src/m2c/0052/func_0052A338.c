#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0035AB88();           /* extern */
M2C_UNK (***func_0036EDAC(s32, M2C_UNK *, M2C_UNK *))(M2C_UNK); /* extern */
M2C_UNK (***func_0051DA94(M2C_UNK (***)(M2C_UNK), void *))(M2C_UNK); /* extern */
M2C_UNK (***func_0051DB00(M2C_UNK (***)(M2C_UNK), void *))(M2C_UNK); /* extern */
M2C_UNK (***func_0051DB6C(M2C_UNK (***)(M2C_UNK), void *))(M2C_UNK); /* extern */
M2C_UNK (***func_0051DBD8(M2C_UNK (***)(M2C_UNK), void *))(M2C_UNK); /* extern */
M2C_UNK (***func_0051DC44(M2C_UNK (***)(M2C_UNK), void *))(M2C_UNK); /* extern */
extern M2C_UNK D_006AFFC8;
extern M2C_UNK D_006F1250;
extern M2C_UNK D_006F1268;
extern M2C_UNK D_006F1280;
extern M2C_UNK D_006F12A0;
extern M2C_UNK D_006F12B8;
extern M2C_UNK D_006F12C8;
extern M2C_UNK D_006F12E0;

typedef struct {
    void *vt;
    s8 b4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    u8 pad[0x48];
    u8 s60[0x20];
    u8 s80[0x20];
    u8 sA0[0x20];
    u8 sC0[0x20];
    u8 sE0[0x20];
    u8 s100[0x20];
    u8 s120[0x20];
} S52A338;

void func_0052A338(S52A338 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    arg0->f8 = arg1;
    arg0->vt = &D_006AFFC8;
    arg0->fC = arg2;
    arg0->f10 = arg3;
    arg0->f14 = arg4;
    arg0->b4 = 0;
    func_0035AB88(arg0->s60, &D_006F1250);
    func_0035AB88(arg0->s80, &D_006F1268);
    func_0035AB88(arg0->sA0, &D_006F1280);
    func_0035AB88(arg0->sC0, &D_006F12A0);
    func_0035AB88(arg0->sE0, &D_006F12B8);
    func_0035AB88(arg0->s100, &D_006F12C8);
    func_0035AB88(arg0->s120, &D_006F12E0);
}
