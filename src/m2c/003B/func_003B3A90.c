#include "common.h"
#include "m2c_macros.h"

s32 DIntr();                                        /* extern */
s8 XmlUtf8Encode(s32, u8 *);                        /* extern */
s32 errorProcessor(s32, s32, void *);               /* extern */
M2C_UNK func_001043E8(void *, s32, M2C_UNK);        /* extern */
M2C_UNK func_00104470(void *, M2C_UNK);             /* extern */
f32 func_001044B8(void *, M2C_UNK);                 /* extern */
s32 func_0036F508(M2C_UNK *, M2C_UNK, M2C_UNK);     /* extern */
M2C_UNK func_003AFC08(void *);                      /* extern */
s32 func_003AFE58(s32, M2C_UNK, s32);               /* extern */
s32 func_003AFEA8(s32, s32);                        /* extern */
void *func_003B2420(s32, s128 *, s32, M2C_UNK);       /* extern */
s32 func_003B3C58();                                /* extern */
M2C_UNK func_003B76D0(s32, s32);                    /* extern */
s32 func_003B7740(s32, M2C_UNK);                    /* extern */
M2C_UNK func_003B7798(s32, s32);                    /* extern */
s32 func_003B7A00(s32, void *, f32, s32, s32);      /* extern */
f32 func_003C1030(void *, s32, s32, M2C_UNK *);     /* extern */
s32 func_003D7050(void *, s32, s8);                 /* extern */
s32 func_003D7180(s32);                             /* extern */
M2C_UNK func_003FC6F8(s32);                         /* extern */
s32 func_00402AB0();                                /* extern */
M2C_UNK func_00403118(M2C_UNK *);                   /* extern */
void *func_00403410(s32);                           /* extern */
s32 func_00403808(s32);                             /* extern */
s32 *func_00412CB0(M2C_UNK);                        /* extern */
M2C_UNK func_00413280(s32 *, M2C_UNK, M2C_UNK);     /* extern */
M2C_UNK func_0041A3D8(void *);                      /* extern */
void *func_0041B8B0(s32);                           /* extern */
M2C_UNK func_004258A8(void *, M2C_UNK *, M2C_UNK);  /* extern */
s64 func_00425940(void *);                          /* extern */
s32 func_00425FB8(void *, M2C_UNK *);               /* extern */
s32 func_00426350(void *, M2C_UNK *);               /* extern */
M2C_UNK func_00428B28();                            /* extern */
s32 func_0042B9E0();                                /* extern */
M2C_UNK func_0043FBF0();                            /* extern */
M2C_UNK func_00441F40(s128 *);                      /* extern */
s128 func_0044BD80(s128, M2C_UNK, f32);             /* extern */
M2C_UNK memcpy(s32, s32, s32);                      /* extern */
M2C_UNK sceDmaSend(s32 *, s32);                     /* extern */
s32 sh_iterator();                                  /* extern */
s32 sh_next_class();                                /* extern */
extern void *D_00649434;
extern M2C_UNK D_00698E48;
extern f32 D_0069A4B0;
extern f32 D_006BE1D0;
extern f32 D_006C03CC;
extern f32 D_0071FCEC;
extern f32 D_0071FCF0;
extern f32 D_0071FCF4;
extern f32 D_00721758;
extern M2C_UNK D_0072C4C0;
/*
Decompilation failure in function func_003E06C0:
Found jr instruction at _chunk_457.s line 1241, but the corresponding jump table is not provided.
Please include it in the input .s file(s), or in an additional file.
*/
/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x5f0, 0x5f4, 0x5f8, 0x5fc, 0x600, 0x604, 0x608, 0x60c, 0x610, 0x614, 0x618, 0x61c, 0x620, 0x624, 0x628, 0x62c, 0x630, 0x634, 0x638, 0x63c, 0x640, 0x644, 0x648, 0x64c, 0x650, 0x654, 0x658, 0x65c, 0x660, 0x664, 0x668, 0x66c, 0x670, 0x674, 0x678, 0x67c, 0x6a0, 0x6a4, 0x6a8, 0x6ac, 0x6b0, 0x6b4, 0x6b8, 0x6bc, 0x6c0, 0x6c4, 0x6c8, 0x6cc, 0x6d0, 0x6d4], gap at: 0x680. */

s32 func_003B3A90(void) {
    s32 *temp_v0;
    s32 temp_s1;

    temp_s1 = func_003B3C58();
    temp_v0 = func_00412CB0(1);
    *temp_v0 |= 0x40;
    func_00413280(temp_v0, 0, 0);
    if (temp_s1 != 0) {
        sceDmaSend(temp_v0, temp_s1);
    }
    return 0;
}
