#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00165220(void *);                      /* extern */
M2C_UNK func_0016525C(s32, M2C_UNK);                /* extern */
s32 *func_0016533C(void *);                         /* extern */
M2C_UNK func_0020B3B8(void *);                      /* extern */
M2C_UNK func_0020B944(s32);                         /* extern */
M2C_UNK func_0023CF94(void *);                      /* extern */
M2C_UNK func_0027F8B4(s32, void *);                 /* extern */
s32 func_00281870();                                /* extern */
s32 func_00281994(s32);                             /* extern */
M2C_UNK func_0031C378(s32);                         /* extern */
M2C_UNK func_0032143C(M2C_UNK);                     /* extern */
M2C_UNK func_003214CC(void *);                      /* extern */
M2C_UNK func_00323730(M2C_UNK **);                  /* extern */
M2C_UNK func_00323938(s32, M2C_UNK);                /* extern */
M2C_UNK func_00325A74(M2C_UNK **);                  /* extern */
s32 func_00325DB8();                                /* extern */
M2C_UNK func_00332734(M2C_UNK **);                  /* extern */
s32 func_003343EC(s32, M2C_UNK);                    /* extern */
s32 func_00334700(s32, s32);                        /* extern */
M2C_UNK func_003347C8(s32);                         /* extern */
M2C_UNK func_00335F9C(void *);                      /* extern */
M2C_UNK func_00338674(s32);                         /* extern */
M2C_UNK func_00338A04(s32, M2C_UNK);                /* extern */
M2C_UNK func_0033A1D0(void *);                      /* extern */
M2C_UNK func_0033A950(s32, s32);                    /* extern */
M2C_UNK func_0033B204(M2C_UNK **);                  /* extern */
M2C_UNK func_0033CF44();                            /* extern */
M2C_UNK func_0033D0E0(M2C_UNK **);                  /* extern */
s32 func_0033F5BC(s32);                             /* extern */
M2C_UNK func_00343FB8(void *);                      /* extern */
M2C_UNK func_00344644(s32, s32, M2C_UNK);           /* extern */
M2C_UNK func_003466E4(s32, M2C_UNK, M2C_UNK);       /* extern */
M2C_UNK func_00349CB8(s32, M2C_UNK);                /* extern */
s32 func_00351218(void *);                          /* extern */
M2C_UNK func_00351324(void *, s32);                 /* extern */
M2C_UNK func_00351358(M2C_UNK **);                  /* extern */
M2C_UNK func_00352A6C(void *);                      /* extern */
M2C_UNK func_00353694(void *);                      /* extern */
M2C_UNK func_00353704(void *);                      /* extern */
M2C_UNK func_0035377C(void *);                      /* extern */
M2C_UNK func_00356ECC(void *);                      /* extern */
M2C_UNK func_0041A3B0(M2C_UNK **);                  /* extern */
M2C_UNK func_00580FC4(void *);                      /* extern */
M2C_UNK func_0058DE6C(void *);                      /* extern */
M2C_UNK func_00596680(void *);                      /* extern */
M2C_UNK func_0059CBC8(s32);                         /* extern */
extern s32 D_006971D8;
extern s32 D_006971E0;
extern s32 D_00697208;
extern s32 D_00697210;
extern s32 D_00697214;
extern s8 D_00697218;
extern s32 D_0069721C;
extern s32 D_00697220;
extern s32 D_00697CF8;
extern M2C_UNK D_006A2E98;
extern M2C_UNK D_006B1BC0;
extern M2C_UNK D_006B2A40;
extern M2C_UNK D_006B2B68;
extern M2C_UNK D_006B2BA8;
extern M2C_UNK D_006B2C50;
extern M2C_UNK D_006B2C70;
extern M2C_UNK D_006B2C98;
extern M2C_UNK D_006B2CB8;
extern M2C_UNK D_006B2CE0;
extern M2C_UNK D_006B2D20;
extern M2C_UNK D_006B2D70;
extern M2C_UNK D_006B2D98;
extern M2C_UNK D_006B2DC0;
extern M2C_UNK D_006B2DE8;
extern M2C_UNK D_006B2EA8;
extern M2C_UNK D_006B2F00;
extern M2C_UNK D_006B2F28;
extern M2C_UNK D_006B2F50;
extern M2C_UNK D_006B2FE0;
extern M2C_UNK D_006B3028;
extern M2C_UNK D_006B30B0;
extern M2C_UNK D_006B30F0;
extern M2C_UNK D_006B3188;
extern M2C_UNK D_006B3210;
extern M2C_UNK D_006B3238;
extern M2C_UNK D_006B3298;
extern M2C_UNK D_006B3398;
extern M2C_UNK D_006B33B8;
extern M2C_UNK D_006B33E0;
extern M2C_UNK D_006B3400;
extern M2C_UNK D_006B3428;
extern M2C_UNK D_006B3448;
extern M2C_UNK D_006B34F8;
extern M2C_UNK D_006B3520;
extern M2C_UNK D_006B3548;
extern M2C_UNK D_006B3618;
extern M2C_UNK D_006B3CE0;
extern M2C_UNK D_0070D588;
extern M2C_UNK D_007107A0;
extern M2C_UNK D_007107F0;
extern M2C_UNK D_00710850;

static inline __attribute__((always_inline)) void destroy(M2C_UNK **arg0, int release) {
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B2D20;
    func_00349CB8(M2C_FIELD(arg0, s32 *, 0x20) + 0x3D0, 0);
    func_0016525C(D_006971E0 + 0xC0, 0);
    func_0031C378(D_00697CF8);
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B1BC0;
    func_00351358(arg0);
    if (release)
        func_0041A3B0(arg0);
}

void func_0059A25C(M2C_UNK **arg0) {
    destroy(arg0, 0);
}

void func_0059A2CC(M2C_UNK **arg0) {
    destroy(arg0, 1);
}
