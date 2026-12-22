#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0035AB88();                /* extern */
char *strncpy(char *, const char *, unsigned int);              /* extern */
extern M2C_UNK D_006B00C8;
extern s8 D_006F0DB8;
extern s8 D_006F1250;
extern s8 D_006F12B8;
extern s8 D_006F12F8;
extern s8 D_006F1310;

typedef struct { void *vt; s32 f4; s32 f8; s32 fC; s8 f10; s32 f14; s32 f18; char name[0x40]; s32 f5C; s32 f60; s32 pad[3]; s128 f70; s128 f80; u8 c90[0x20]; u8 cB0[0x20]; u8 cD0[0x20]; u8 cF0[0x20]; u8 c110[0x20]; } S52A;
void func_0052A418(S52A *arg0, s32 arg1, s32 arg2, const char *arg3, s32 arg4, s32 arg5) {
    arg0->f4 = arg2;
    arg0->vt = &D_006B00C8;
    arg0->fC = -1;
    arg0->f18 = arg1;
    arg0->f14 = arg4;
    arg0->f60 = arg5;
    arg0->f70 = 0;
    arg0->f80 = 0;
    arg0->f8 = 0;
    arg0->f10 = 0;
    arg0->f5C = 0;
    func_0035AB88(arg0->c90, &D_006F12F8);
    func_0035AB88(arg0->cB0, &D_006F1250);
    func_0035AB88(arg0->cD0, &D_006F0DB8);
    func_0035AB88(arg0->cF0, &D_006F1310);
    func_0035AB88(arg0->c110, &D_006F12B8);
    strncpy(arg0->name, arg3, 0x40);
}
