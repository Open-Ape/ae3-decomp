#include "common.h"
#include "m2c_macros.h"

s32 DIntr();                                        /* extern */
s32 func_0015DA88();                                /* extern */
M2C_UNK func_0015DAD0(s32, s64);                    /* extern */
M2C_UNK func_0015DAD8(s32, M2C_UNK, M2C_UNK);       /* extern */
M2C_UNK func_0015DAE0(s32, M2C_UNK);                /* extern */
M2C_UNK func_0015DAE8(s32, M2C_UNK *, M2C_UNK *);   /* extern */
s32 func_001C0148(s32);                             /* extern */
M2C_UNK *func_001C0160(s32, s32);                   /* extern */
s32 func_001C01C8();                                /* extern */
s32 func_001DD6B0();                                /* extern */
M2C_UNK func_001DD930(void **, s32, s32, M2C_UNK);  /* extern */
M2C_UNK func_001DDB60(void **);                     /* extern */
s32 func_001EFBA4(s32, M2C_UNK *);                  /* extern */
M2C_UNK func_001EFC78(s32, s32);                    /* extern */
s32 func_00246F88(M2C_UNK *, s32);                  /* extern */
M2C_UNK func_00359430(void **);                     /* extern */
M2C_UNK func_0035AB88(M2C_UNK *, M2C_UNK *);        /* extern */
M2C_UNK func_0035FE34(void **);                     /* extern */
M2C_UNK func_00360040(void **, void *, s32, M2C_UNK); /* extern */
s32 func_00360108(void **, u32, void *, s32);       /* extern */
M2C_UNK func_00361AD4(void **);                     /* extern */
s32 func_00363284();                                /* extern */
s32 func_00369918(s32);                             /* extern */
f32 func_0036DA14(f32);                             /* extern */
f32 func_0036DBF4(f32);                             /* extern */
s32 func_003704E8(s32);                             /* extern */
s32 func_0037052C(s32);                             /* extern */
M2C_UNK func_003746DC(s32);                         /* extern */
M2C_UNK func_00391184();                            /* extern */
s64 func_003B11D0(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, f32); /* extern */
s32 func_003F6440(s32, s32, M2C_UNK);               /* extern */
int func_003F64B8(s32);                             /* extern */
M2C_UNK func_00400528(M2C_UNK, M2C_UNK *);          /* extern */
M2C_UNK func_00400530(M2C_UNK, M2C_UNK *);          /* extern */
M2C_UNK func_00400700(M2C_UNK *);                   /* extern */
s32 func_00402E38(void *);                          /* extern */
M2C_UNK func_00402F18(s32, s32);                    /* extern */
M2C_UNK func_0041A3B0(void **);                     /* extern */
void **func_0041B800(M2C_UNK);                      /* extern */
M2C_UNK func_0041D658(f32);                         /* extern */
M2C_UNK func_00435A40(s32);                         /* extern */
M2C_UNK func_0043DF80(s32);                         /* extern */
M2C_UNK func_0043FBF0();                            /* extern */
void *func_0044E420(M2C_UNK);                       /* extern */
M2C_UNK func_004526F8(M2C_UNK *, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK func_004A0410(s32);                         /* extern */
M2C_UNK func_005B48B0(s32);                         /* extern */
M2C_UNK func_005B4A00(s32);                         /* extern */
void ***func_005B71DC(M2C_UNK *, void **);          /* extern */
M2C_UNK func_005B7314(M2C_UNK *, void *);           /* extern */
M2C_UNK func_005B7354(M2C_UNK *);                   /* extern */
M2C_UNK func_005B736C(M2C_UNK *);                   /* extern */
M2C_UNK func_005B738C(M2C_UNK *);                   /* extern */
M2C_UNK func_005D812C(void *);                      /* extern */
M2C_UNK func_00626C68(void **);                     /* extern */
M2C_UNK func_00626C70(M2C_UNK *);                   /* extern */
M2C_UNK func_00626D48(void *, M2C_UNK *);           /* extern */
M2C_UNK func_00626FB0(void **, void **);            /* extern */
M2C_UNK func_00627128(void **, M2C_UNK *, M2C_UNK *); /* extern */
M2C_UNK func_00627600(void **, s32, s32);           /* extern */
M2C_UNK func_00627718(void **, void **);            /* extern */
M2C_UNK iWakeupThread(s32);                         /* extern */
M2C_UNK memset(M2C_UNK *, M2C_UNK, M2C_UNK);        /* extern */
M2C_UNK sceGsSyncV(M2C_UNK);                        /* extern */
s32 sceSifAllocIopHeap(M2C_UNK);                    /* extern */
s32 strlen(s32);                                    /* extern */
extern s32 D_00697D60;
extern s32 D_00697D6C;
extern void *D_00697F10;
extern s32 D_00697F4C;
extern M2C_UNK D_00698120;
extern M2C_UNK D_00698238;
extern s32 D_00698E38;
extern s32 D_00698E3C;
extern s128 D_00699D90;
extern s128 D_00699DA0;
extern s128 D_00699DB0;
extern void **D_006B3EB0;
extern M2C_UNK D_00714140;
extern M2C_UNK D_00714968;
extern M2C_UNK D_00714BC0;
extern M2C_UNK D_007152B0;
extern M2C_UNK D_007152D8;
extern M2C_UNK D_007152E8;
extern M2C_UNK D_007152F8;
extern M2C_UNK D_00715300;
extern M2C_UNK D_00715308;
extern M2C_UNK D_00715348;
extern f32 D_0071534C;
extern M2C_UNK D_00715418;
extern f32 D_007157D8;
extern f32 D_007157DC;
extern f32 D_007157E0;
extern f32 D_007157E4;
extern f32 D_007157E8;
extern M2C_UNK D_0071A2E0;
extern M2C_UNK D_0071A2F0;
extern M2C_UNK D_0071A308;
extern M2C_UNK D_0071A320;
extern f32 D_0071E298;
extern f32 D_0071E29C;
extern f32 D_0071E2A0;
extern f32 D_0071E2A4;
extern f32 D_0071E2A8;
extern f32 D_0071E2AC;
extern f32 D_0071E2B0;
extern f32 D_0071E2B4;
extern f32 D_0071E2B8;
extern f32 D_0071E2C0;
extern f32 D_0071E2C4;
extern f32 D_0071E2CC;
extern u8 D_0072BFB4;
extern M2C_UNK D_00744D18;
extern M2C_UNK D_00744D28;
extern M2C_UNK D_00744D38;
extern void *D_00744D48;
extern void *D_00744D50;
extern void *D_00744D58;
extern void *D_00744D60;
extern void *D_00744D68;
extern s32 D_00744DB0;
extern s32 D_00744DB4;
extern s32 D_00744DB8;
extern void *D_00744DBC;
extern s32 D_00744DC0;
extern s32 D_00744DC4;
extern M2C_UNK D_00744DD0;
extern M2C_UNK D_007450B0;
extern M2C_UNK D_00745180;
extern M2C_UNK D_007451A0;
extern M2C_UNK D_007451C0;
extern M2C_UNK D_007451E0;
extern M2C_UNK D_00772900;

void func_00381454(s32 arg0, s32 arg1) {
    if (((arg1 ^ 0xFFFF) | (arg0 ^ 1)) == 0) {
        func_0035AB88(&D_00745180, &D_0071A2E0);
        func_0035AB88(&D_007451A0, &D_0071A2F0);
        func_0035AB88(&D_007451C0, &D_0071A308);
        func_0035AB88(&D_007451E0, &D_0071A320);
    }
}
