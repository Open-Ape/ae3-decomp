#include "common.h"
#include "m2c_macros.h"

M2C_UNK AdjustTime();                               /* extern */
M2C_UNK Sg2SepSetParam(M2C_UNK, M2C_UNK, M2C_UNK, f32); /* extern */
s32 __muldi3(s32, s32);                             /* extern */
s32 deflate(M2C_UNK);                               /* extern */
M2C_UNK fill_window(void *);                        /* extern */
M2C_UNK flush_pending(void *);                      /* extern */
M2C_UNK func_003D4F80(void *, s32, s32, s32);       /* extern */
s32 func_003F9BF0(void *);                          /* extern */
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
s32 func_004007C8();                                /* extern */
s32 func_00400890(s32);                             /* extern */
s32 func_00400B58(s32);                             /* extern */
void *func_00403410(s32);                           /* extern */
M2C_UNK func_004037C0(s32);                         /* extern */
s32 func_00403808();                                /* extern */
u64 func_00422D30(u64, u64);                    /* extern */
M2C_UNK printf(M2C_UNK *);                          /* extern */
M2C_UNK sprintf(void *, M2C_UNK *, s32, f32);       /* extern */
M2C_UNK strcat(s8 *, void *);                       /* extern */
extern M2C_UNK D_0069DB80;
extern M2C_UNK D_0069E1E0;
extern M2C_UNK D_00722058;
extern M2C_UNK D_007220D8;
extern M2C_UNK D_00727838;
extern M2C_UNK D_00727860;
extern f32 D_0072C4A4;
extern s32 D_0072C4CC;
extern f32 D_0072C4D0;
extern s32 D_0072C4D4;
extern s32 D_0072C604;
extern s32 D_0072C608;
extern s32 D_0072C610;
extern void *D_0072C618;
extern s32 D_0072C61C;
extern s32 D_00746D18;
extern s32 D_00746D1C;
extern s32 D_00746D20;
extern void *D_00746DF8;
extern M2C_UNK D_00746FB0;
extern M2C_UNK D_0074B700;
/*
Decompilation failure in function func_003C17B0:
Found jr instruction at _chunk_445.s line 238, but the corresponding jump table is not provided.
Please include it in the input .s file(s), or in an additional file.
*/
/*
Decompilation failure in function func_003F7850:
Cannot find branch target func_003F7850
*/

void func_003BDB10(void *arg0, f32 fparg0, f32 fparg1, f32 fparg2, f32 fparg3) {
    M2C_FIELD(arg0, f32 *, 0) = fparg0;
    M2C_FIELD(arg0, f32 *, 4) = fparg1;
    M2C_FIELD(arg0, f32 *, 8) = fparg2;
    M2C_FIELD(arg0, f32 *, 0xC) = fparg3;
}
