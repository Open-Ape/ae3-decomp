#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001015D0(s32);                         /* extern */
M2C_UNK func_0020B3B8(void *);                      /* extern */
s32 func_0028A31C();                                /* extern */
M2C_UNK func_0028ACAC(s32);                         /* extern */
M2C_UNK func_0031C378(s32);                         /* extern */
M2C_UNK func_003214CC(void *);                      /* extern */
M2C_UNK func_00323938(s32, M2C_UNK);                /* extern */
M2C_UNK func_0033A1D0(void *);                      /* extern */
M2C_UNK func_00343738(s32);                         /* extern */
M2C_UNK func_00344728(void *);                      /* extern */
M2C_UNK func_00349B2C(s32, M2C_UNK *);              /* extern */
M2C_UNK func_0034CB08();                            /* extern */
s32 func_00351218();                                /* extern */
M2C_UNK func_00351358(M2C_UNK **);                  /* extern */
M2C_UNK func_00352A28();                            /* extern */
M2C_UNK func_00352E0C();                            /* extern */
M2C_UNK func_003555C4(s32);                         /* extern */
M2C_UNK func_00356BB4(M2C_UNK);                     /* extern */
M2C_UNK func_00358388(M2C_UNK *, void *);           /* extern */
M2C_UNK func_00381724();                            /* extern */
M2C_UNK func_00381810(s32);                         /* extern */
M2C_UNK func_0041A3B0(M2C_UNK **);                  /* extern */
M2C_UNK memmove(s32, s32, s32);               /* extern */
M2C_UNK func_0049C148(void **);                     /* extern */
M2C_UNK func_004A0410(void *);                      /* extern */
M2C_UNK func_005ACCE0(M2C_UNK);                     /* extern */
M2C_UNK func_005B00C0(s32 *, s32 *);                /* extern */
M2C_UNK func_005B0894();                            /* extern */
M2C_UNK func_005B4AD8();                            /* extern */
M2C_UNK func_00626C68(void *);                      /* extern */
M2C_UNK func_00626C70(void *);                      /* extern */
M2C_UNK func_00626D48(s32, void *);                 /* extern */
M2C_UNK func_00626FB0(s32, s32);                    /* extern */
M2C_UNK func_006271F8(void *);                      /* extern */
M2C_UNK func_00627718(s32, s32);                    /* extern */
M2C_UNK func_00627FC0(void *, void *);              /* extern */
void func_005B4AB8(s32 arg1, M2C_UNK);              /* static */
extern s32 D_00697C34;
extern s32 D_00697CF8;
extern M2C_UNK D_006A2E98;
extern M2C_UNK D_006AD860;
extern M2C_UNK D_006B1BC0;
extern M2C_UNK D_006B34D0;
extern M2C_UNK D_006B3520;
extern M2C_UNK D_006B3618;
extern M2C_UNK D_006B36A0;
extern M2C_UNK D_006B36F0;
extern M2C_UNK D_006B3710;
extern M2C_UNK D_006B3750;
extern M2C_UNK D_006B3778;
extern M2C_UNK D_006B3798;
extern M2C_UNK D_006B3970;
extern M2C_UNK D_006B3990;
extern M2C_UNK D_006B39C8;
extern M2C_UNK D_006B3A18;
extern M2C_UNK D_006B3AB8;
extern M2C_UNK D_006B3AE0;
extern M2C_UNK D_006B3B70;
extern M2C_UNK D_006B3BA8;
extern M2C_UNK D_006B3CB8;
extern M2C_UNK D_006B3CE0;
extern M2C_UNK D_006B3D50;
extern M2C_UNK D_006B3D70;
extern M2C_UNK D_00710918;
extern M2C_UNK D_00710968;
extern M2C_UNK D_00713910;
extern M2C_UNK D_00713928;
extern u8 D_0072BFB4;
/*
Decompilation failure in function func_005B30B0:
Cannot find branch target .L005B309C
*/

static inline __attribute__((always_inline)) void destroy(M2C_UNK **arg0, int release) {
    s32 temp_t6;
    void *temp_t6_2;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B3710;
    temp_t6 = M2C_FIELD(arg0, s32 *, 0x34);
    if (temp_t6 != 0) {
        func_00381810(temp_t6);
    }
    temp_t6_2 = M2C_FIELD(arg0, void **, 0x20);
    M2C_FIELD(temp_t6_2, s8 *, 0x478) = 1;
    func_00344728(temp_t6_2);
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B1BC0;
    func_00351358(arg0);
    if (release)
        func_0041A3B0(arg0);
}

void func_005ACA10(M2C_UNK **arg0) {
    destroy(arg0, 0);
}

void func_005ACA78(M2C_UNK **arg0) {
    destroy(arg0, 1);
}
