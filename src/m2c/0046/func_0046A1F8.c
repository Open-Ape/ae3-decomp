#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001015D0();                            /* extern */
M2C_UNK func_00103CE8(M2C_UNK **);                  /* extern */
M2C_UNK func_00103DD8();                            /* extern */
M2C_UNK func_001043E8(void *, M2C_UNK, M2C_UNK);    /* extern */
s32 func_00107118(M2C_UNK, s32, s32, s32);          /* extern */
M2C_UNK func_00108930(void *);                      /* extern */
M2C_UNK func_00108DE8(s32);                         /* extern */
M2C_UNK func_0010ACA8(s32);                         /* extern */
M2C_UNK func_0010B094(void *, M2C_UNK);             /* extern */
M2C_UNK func_0010CD14(s32);                         /* extern */
M2C_UNK func_0010CD9C(void *);                      /* extern */
M2C_UNK func_0010CE28(void *);                      /* extern */
M2C_UNK func_0010D040(s32);                         /* extern */
M2C_UNK func_0010D608(void *);                      /* extern */
M2C_UNK func_0010DF0C(s32);                         /* extern */
M2C_UNK func_00111C04();                            /* extern */
M2C_UNK func_00165220(void *);                      /* extern */
M2C_UNK func_00203244(M2C_UNK);                     /* extern */
M2C_UNK func_0020AF68();                            /* extern */
M2C_UNK func_00275BC4(M2C_UNK **);                  /* extern */
M2C_UNK func_002762BC(s32, M2C_UNK);                /* extern */
M2C_UNK func_002767F4(s32);                         /* extern */
s32 func_00276B68(M2C_UNK, s32);                    /* extern */
M2C_UNK func_002773D4(s32, M2C_UNK, s32);           /* extern */
M2C_UNK func_0035AB88(void *, M2C_UNK *);           /* extern */
M2C_UNK func_0041A3B0(M2C_UNK **);                  /* extern */
M2C_UNK func_00464490(s32);                         /* extern */
M2C_UNK func_004644BC(s32);                         /* extern */
M2C_UNK func_0046456C(s32);                         /* extern */
M2C_UNK func_0046461C(s32);                         /* extern */
M2C_UNK func_00464A60(s32);                         /* extern */
M2C_UNK func_00464AC4(s32);                         /* extern */
M2C_UNK func_00464AE4(s32);                         /* extern */
M2C_UNK func_00464B0C(s32);                         /* extern */
M2C_UNK func_00464B34(s32);                         /* extern */
M2C_UNK func_00464B54(s32);                         /* extern */
M2C_UNK func_00464B74(s32);                         /* extern */
M2C_UNK func_00464C00(s32);                         /* extern */
M2C_UNK func_00468FC8();                            /* extern */
M2C_UNK func_004690B4();                            /* extern */
M2C_UNK func_0046E594(s32);                         /* extern */
M2C_UNK func_0046E678(s32);                         /* extern */
M2C_UNK func_0046F190(s32);                         /* extern */
M2C_UNK func_0046F224(s32);                         /* extern */
M2C_UNK func_0046F7B8(s32);                         /* extern */
M2C_UNK func_0046F81C(s32);                         /* extern */
M2C_UNK func_0046F83C(s32);                         /* extern */
M2C_UNK func_0046F864(s32);                         /* extern */
M2C_UNK func_0046F88C(s32);                         /* extern */
M2C_UNK func_0046F8AC(s32);                         /* extern */
M2C_UNK func_00478438(s32);                         /* extern */
M2C_UNK func_00478984(s32);                         /* extern */
extern M2C_UNK D_006A2E98;
extern M2C_UNK D_006A31D0;
extern M2C_UNK D_006A3280;
extern M2C_UNK D_006A32A8;
extern M2C_UNK D_006A4508;
extern M2C_UNK D_006A4620;
extern M2C_UNK D_006A4670;
extern M2C_UNK D_006A46B8;
extern M2C_UNK D_006A4700;
extern M2C_UNK D_006A4748;
extern M2C_UNK D_006A4790;
extern M2C_UNK D_006A47D0;
extern M2C_UNK D_006A47F0;
extern M2C_UNK D_006A47F8;
extern M2C_UNK D_006A4800;
extern M2C_UNK D_006A4858;
extern M2C_UNK D_006A4870;
extern M2C_UNK D_006A48B8;
extern M2C_UNK D_006A4900;
extern M2C_UNK D_006A4948;
extern M2C_UNK D_006A49A0;
extern M2C_UNK D_006A49B0;
extern M2C_UNK D_006A49C0;
extern M2C_UNK D_006A4B00;
extern M2C_UNK D_006A4B78;
extern M2C_UNK D_006A4B80;
extern M2C_UNK D_006A4C08;
extern M2C_UNK D_006A4C50;
extern M2C_UNK D_006A4C98;
extern M2C_UNK D_006A4CD8;
extern M2C_UNK D_006A4CE0;
extern M2C_UNK D_006A4CE8;
extern M2C_UNK D_006A4CF8;
extern M2C_UNK D_006A4EB0;
extern M2C_UNK D_006BDAE0;
extern M2C_UNK D_006BF080;
/*
Decompilation failure in function func_00463258:
Cannot find branch target .L00463244
*/
/*
Decompilation failure in function func_0046327C:
Cannot find branch target .L00463268
*/

static inline __attribute__((always_inline)) void destroy(M2C_UNK **arg0, int release) {
    *arg0 = &D_006A46B8;
    func_00203244(0);
    func_00103CE8(arg0);
    if (release)
        func_0041A3B0(arg0);
}

void func_0046A1BC(M2C_UNK **arg0) {
    destroy(arg0, 0);
}

void func_0046A1F8(M2C_UNK **arg0) {
    destroy(arg0, 1);
}
