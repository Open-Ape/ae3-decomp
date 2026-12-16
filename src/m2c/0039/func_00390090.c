#include "common.h"
#include "m2c_macros.h"

s32 DIntr();                                        /* extern */
f32 __floatdisf(s32);                               /* extern */
s32 __muldi3(s32, s32);                             /* extern */
s32 func_00236878();                                /* extern */
s32 func_00236928();                                /* extern */
M2C_UNK func_002478EC(M2C_UNK *);                   /* extern */
M2C_UNK func_00247A9C(M2C_UNK *, s128, M2C_UNK, s128); /* extern */
s32 func_00284178();                                /* extern */
M2C_UNK func_0036D844(M2C_UNK **, M2C_UNK **, s32); /* extern */
M2C_UNK func_0036E178(void *, s32, s32);            /* extern */
void *func_0036E368(s32);                           /* extern */
M2C_UNK func_0036E8B8(void *);                      /* extern */
s128 func_0036F83C(void *);                         /* extern */
M2C_UNK func_00390F7C();                            /* extern */
M2C_UNK func_003AFC08(void *);                      /* extern */
s32 func_003AFE58(s32, M2C_UNK, s32);               /* extern */
s32 func_003AFEA8(s32, s32);                        /* extern */
void *func_003B2420(s32, s128 *, s32, M2C_UNK);       /* extern */
s32 func_003B40F8(M2C_UNK, M2C_UNK, M2C_UNK);       /* extern */
M2C_UNK func_003B76D0(s32, s32);                    /* extern */
s32 func_003B7740(s32, M2C_UNK);                    /* extern */
M2C_UNK func_003B7798(s32, s32);                    /* extern */
s32 func_003B7A00(s32, void *, f32, s32, s32);      /* extern */
M2C_UNK func_003B81A8(void *);                      /* extern */
void *func_003B85B8(void *, void *);                /* extern */
M2C_UNK func_003B9758(s32, s32, s32, s32);          /* extern */
M2C_UNK func_003B99B8(s32);                         /* extern */
M2C_UNK func_003BD2E0(s128 *, s32);                 /* extern */
M2C_UNK func_003BD338(s128 *, void *, f32);         /* extern */
M2C_UNK func_003BD398(s128 *, s128 *, s32);         /* extern */
M2C_UNK func_003BD3B0(s128 *, M2C_UNK *, s128 *);   /* extern */
f32 func_003BD470(void *, s128 *);                  /* extern */
f32 func_003C0A48(void *, s128 *);                  /* extern */
f32 func_003C1470(void *, s32, s32, void *);        /* extern */
s32 func_003C3A18(void *, s32, s128, void *);       /* extern */
s32 func_003F90D0(s32);                             /* extern */
s32 func_003F9BF0(void *);                          /* extern */
M2C_UNK func_003FC268(s32);                         /* extern */
M2C_UNK func_003FC6F8(s32);                         /* extern */
s32 func_003FD318(s32);                             /* extern */
s32 func_003FD380(s32);                             /* extern */
M2C_UNK func_003FE360(M2C_UNK, s32, s32, s32);      /* extern */
M2C_UNK func_003FE480(s32, s32);                    /* extern */
M2C_UNK func_003FE5D0(s32, s32, s32);               /* extern */
M2C_UNK func_003FE6D0(s32, s64);                    /* extern */
M2C_UNK func_003FE748(s32, s32);                    /* extern */
M2C_UNK func_003FE7A0(s32, s32);                    /* extern */
M2C_UNK func_003FE7F8(s32, s32);                    /* extern */
M2C_UNK func_003FE850(s32, s32);                    /* extern */
M2C_UNK func_003FE8C8(s32, s32);                    /* extern */
M2C_UNK func_003FE940(s32, u8);                     /* extern */
M2C_UNK func_003FE998(s32, u8);                     /* extern */
M2C_UNK func_003FE9E8(s32, s32);                    /* extern */
M2C_UNK func_003FEA40(s32, s32, s32, u8);           /* extern */
M2C_UNK func_003FEBC0(s32, s32);                    /* extern */
M2C_UNK func_003FEC18(s32, u16, u16);               /* extern */
M2C_UNK func_003FECA8(s32, s16, s16);               /* extern */
M2C_UNK func_003FED58(s32);                         /* extern */
M2C_UNK func_003FEDA0(s32, s32);                    /* extern */
M2C_UNK func_003FEDF8(s32, s32);                    /* extern */
M2C_UNK func_003FEEA8(s32, s32);                    /* extern */
M2C_UNK func_003FEFA0(s32, s32);                    /* extern */
M2C_UNK func_003FF088(s32, s32);                    /* extern */
M2C_UNK func_003FF948(s32, s32);                    /* extern */
M2C_UNK func_003FFA78(s32, s32);                    /* extern */
M2C_UNK func_003FFAE8(s32, s32);                    /* extern */
s32 func_00400890(s32);                             /* extern */
s32 func_00400B58(s32);                             /* extern */
M2C_UNK func_00403118(M2C_UNK *);                   /* extern */
void *func_00403410(s32);                           /* extern */
s32 func_00403808(s32, s32);                        /* extern */
M2C_UNK func_0041A3D8(void *);                      /* extern */
s32 func_0041B800(M2C_UNK);                         /* extern */
void *func_0041B8B0(s32);                           /* extern */
s64 func_00422D30(s32, M2C_UNK);                    /* extern */
M2C_UNK func_004387C8(M2C_UNK *);                   /* extern */
M2C_UNK func_0043FBF0();                            /* extern */
M2C_UNK func_00441F40(s128 *);                      /* extern */
s128 func_0044BD80(M2C_UNK, M2C_UNK, M2C_UNK);      /* extern */
M2C_UNK func_004E3D9C(M2C_UNK **, M2C_UNK *);       /* extern */
M2C_UNK func_005EF340(s32, s32);                    /* extern */
M2C_UNK memcpy(void *, void *, s32);                /* extern */
s32 sh_iterator(M2C_UNK *);                         /* extern */
s32 sh_next_class();                                /* extern */
M2C_UNK slot_on_se(u8, u8, M2C_UNK *);              /* extern */
extern void *D_00649434;
extern M2C_UNK D_00698238;
extern s32 D_00699D74;
extern M2C_UNK D_0069E1A0;
extern M2C_UNK D_006B40F0;
extern M2C_UNK D_006B4108;
extern M2C_UNK *D_006B4120;
extern M2C_UNK D_006B4138;
extern f32 D_007157C8;
extern f32 D_007157CC;
extern f32 D_0071FCE0;
extern f32 D_0071FCE4;
extern f32 D_0071FCE8;
extern s64 D_00720C70;
extern f32 D_00721768;
extern M2C_UNK D_00727828;
extern M2C_UNK D_0072C170;
extern s32 D_0072C4B8;
extern M2C_UNK D_0072C4C0;
extern s32 D_0072C61C;
extern s32 D_0072C638;
extern s32 D_0072C63C;
extern s32 D_0072C640;
extern s8 D_0072C6C8;
extern M2C_UNK D_0072C6E0;
extern u32 D_00744DB4;
extern u32 D_00744DB8;
extern M2C_UNK D_00746FB0;
extern M2C_UNK D_0074B500;
extern M2C_UNK D_0074B600;
/*
Decompilation failure in function func_003DFC98:
Found jr instruction at _chunk_1765.s line 2409, but the corresponding jump table is not provided.
Please include it in the input .s file(s), or in an additional file.
*/
/*
Decompilation failure in function func_003E1288:
Found jr instruction at _chunk_1765.s line 2767, but the corresponding jump table is not provided.
Please include it in the input .s file(s), or in an additional file.
*/

void func_00390090(void) {
    if (D_00699D74 != 0) {
        func_00390F7C();
    }
}
