#include "common.h"
#include "m2c_macros.h"

s32 func_002716BC();                                /* extern */
M2C_UNK func_0027F67C(void *);                      /* extern */
M2C_UNK func_00288498(M2C_UNK, M2C_UNK, M2C_UNK);   /* extern */
s32 func_0028A31C();                                /* extern */
s32 func_0028A508(s32, s32);                        /* extern */
M2C_UNK func_0028A554(s32, s32, void *, u16 *);     /* extern */
s32 func_002C204C(s32, M2C_UNK, M2C_UNK);           /* extern */
void *func_002C5D4C();                                /* extern */
s32 func_002CC128(s32);                             /* extern */
s32 func_002CC630(s32);                             /* extern */
s32 func_002CF078(s32, s128 *, M2C_UNK);            /* extern */
s32 func_002D2B88(s32, M2C_UNK);                    /* extern */
M2C_UNK func_0032DD38(s32, s32, M2C_UNK, M2C_UNK);  /* extern */
s32 func_0033F41C(void *, void *, s32, f32, s32);   /* extern */
void *func_00344D90(void *);                        /* extern */
f32 func_00344DC4(void *);                          /* extern */
M2C_UNK func_00344DEC(void *);                      /* extern */
M2C_UNK func_003494F4(s32, s128, M2C_UNK);          /* extern */
M2C_UNK func_003499BC(void *, M2C_UNK);             /* extern */
s32 func_00350B0C(s32);                             /* extern */
M2C_UNK func_00356708(void *, f32, f32);            /* extern */
M2C_UNK func_0035AB88(s128 *, M2C_UNK *);           /* extern */
s32 func_0036EDAC(s32, M2C_UNK *, M2C_UNK *);       /* extern */
s32 func_003713F8(s32, s128 *);                     /* extern */
M2C_UNK func_003714A0(M2C_UNK *, s32, s128 *);      /* extern */
M2C_UNK func_0037A6DC(f32 *, f32);                  /* extern */
f32 func_0037A6E4(s32);                             /* extern */
s128 func_0037A948();                               /* extern */
M2C_UNK func_0037A974(s128);                        /* extern */
M2C_UNK func_0041A3B0(void *);                      /* extern */
M2C_UNK func_00428B80(M2C_UNK *);                   /* extern */
f32 func_00428C18(M2C_UNK *);                       /* extern */
s32 func_00428C48(s32, M2C_UNK *);                  /* extern */
M2C_UNK func_0042BDA0(M2C_UNK *, M2C_UNK, M2C_UNK *, s32); /* extern */
M2C_UNK func_0051DA48(void ***, void ***, void **); /* extern */
M2C_UNK func_00523008(void *);                      /* extern */
M2C_UNK func_0052301C(void *);                      /* extern */
M2C_UNK func_0057375C(s32, s128 *);                 /* extern */
s32 strcmp(M2C_UNK *, M2C_UNK *);                   /* extern */
extern f32 D_00635488;
extern s32 D_00691FD8;
extern s32 D_00691FDC;
extern s32 D_006999FC;
extern M2C_UNK D_006ED5E8;
extern M2C_UNK D_006EE7E8;
extern M2C_UNK D_006EF6F8;
extern M2C_UNK D_006EF738;
extern M2C_UNK D_006EF748;
extern M2C_UNK D_006EF758;
extern M2C_UNK D_006EF768;
extern M2C_UNK D_006FD880;
extern M2C_UNK D_006FD8A0;
extern M2C_UNK D_006FD8C0;
extern M2C_UNK D_006FD8C8;
extern M2C_UNK D_006FD8D0;
extern M2C_UNK D_006FD8D8;
extern M2C_UNK D_006FD8E0;
extern M2C_UNK D_006FD8E8;
extern M2C_UNK D_006FD8F0;
extern M2C_UNK D_00708170;
extern M2C_UNK D_007081A0;
extern f32 D_0070A0B0;
extern f32 D_0070A0BC;
extern f32 D_0070A0C0;
extern f32 D_0070A0C4;
extern f32 D_0070A0C8;
extern f32 D_0071CA7C;
extern s8 D_0072D4B8;
extern M2C_UNK D_00772748;
extern M2C_UNK func_00291148;

void func_00595250(s32 arg0) {
    s32 temp_a1;
    s32 temp_v0;
    s32 var_s0;

    var_s0 = 0;
    do {
        temp_v0 = func_00350B0C(1 << var_s0);
        temp_a1 = var_s0;
        var_s0 += 1;
        if (temp_v0 != 0) {
            func_0032DD38(arg0, temp_a1, 1, 0);
        }
    } while (var_s0 < 2);
}
