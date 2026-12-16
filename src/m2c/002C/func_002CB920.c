#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0024025C(s32);                         /* extern */
M2C_UNK func_00240640();                            /* extern */
M2C_UNK func_0026CCF0(f32);                         /* extern */
struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *); /* extern */
M2C_UNK func_002BAE14(M2C_UNK *);                   /* extern */
M2C_UNK func_002BAF7C(M2C_UNK *);                   /* extern */
M2C_UNK func_002C3BC8(s32);                         /* extern */
M2C_UNK func_002C3C18(s32);                         /* extern */
s32 func_002E1E20(void *);                          /* extern */
M2C_UNK func_0035AB88(void *, M2C_UNK *);           /* extern */
M2C_UNK func_00362178(void *);                      /* extern */
M2C_UNK func_0036252C(void *, s128, M2C_UNK, M2C_UNK, f32); /* extern */
s32 func_0038AA78(M2C_UNK *, M2C_UNK);              /* extern */
M2C_UNK func_0038D4FC(void *);                      /* extern */
M2C_UNK func_0038DA38(s32, f32, M2C_UNK);           /* extern */
M2C_UNK func_0038F028(s32, f32, f32);               /* extern */
M2C_UNK func_0038F440(s32, f32, f32);               /* extern */
M2C_UNK func_0041A3B0(void *);                      /* extern */
M2C_UNK func_00441F40(s128 *);                      /* extern */
f32 func_0054F6A4(void *, f32, M2C_UNK, s128, s128); /* extern */
extern f32 D_00635488;
extern M2C_UNK D_00699D38;
extern M2C_UNK D_006F9BA8;
extern M2C_UNK D_006F9BB8;
extern M2C_UNK D_006F9BC8;
extern f32 D_006F9BD4;
extern M2C_UNK D_006FD950;
extern M2C_UNK D_006FD970;
extern M2C_UNK D_006FD990;
extern f32 D_006FD9A4;
extern f32 D_006FD9A8;
extern f32 D_006FD9AC;
extern f32 D_006FD9B0;
extern M2C_UNK D_006FD9E0;
extern M2C_UNK D_006FDA30;
extern f32 D_006FDA50;
extern M2C_UNK D_006FDAE0;
extern f32 D_006FDB00;
extern M2C_UNK D_006FDB90;
extern f32 D_006FDBB0;
extern f32 D_006FDBB4;
extern f32 D_006FDBB8;
extern M2C_UNK D_006FDC20;
extern M2C_UNK D_006FDC40;
extern f32 D_006FDC60;
extern f32 D_006FDC64;
extern f32 D_006FDC68;
extern f32 D_006FDC6C;
extern M2C_UNK D_007406A8;
extern M2C_UNK func_002D9E98;
extern M2C_UNK func_002DA070;
extern M2C_UNK func_002DA284;
extern M2C_UNK func_002DA95C;
extern M2C_UNK func_002DAD5C;
extern M2C_UNK func_002DB288;
extern M2C_UNK func_002DB45C;
extern M2C_UNK func_002DE070;
/*
Decompilation failure in function func_002D1C5C:
Found jr instruction at _chunk_453.s line 432, but the corresponding jump table is not provided.
Please include it in the input .s file(s), or in an additional file.
*/
/*
Decompilation failure in function func_002D3480:
Found jr instruction at _chunk_453.s line 658, but the corresponding jump table is not provided.
Please include it in the input .s file(s), or in an additional file.
*/
/*
Decompilation failure in function func_002D89D8:
Found jr instruction at _chunk_453.s line 837, but the corresponding jump table is not provided.
Please include it in the input .s file(s), or in an additional file.
*/

void func_002CB920(void *arg0) {
    s32 temp_t7_3;
    void *temp_s0;
    void *temp_s0_2;
    void *temp_t7;
    void *temp_t7_2;

    temp_t7 = M2C_FIELD(arg0, void **, 0x184);
    if (temp_t7 != NULL) {
        func_0038D4FC(temp_t7);
        temp_s0 = M2C_FIELD(arg0, void **, 0x184);
        if (temp_s0 != NULL) {
            func_0038D4FC(temp_s0);
            func_0041A3B0(temp_s0);
        }
    }
    temp_t7_2 = M2C_FIELD(arg0, void **, 0x188);
    if (temp_t7_2 != NULL) {
        func_0038D4FC(temp_t7_2);
        temp_s0_2 = M2C_FIELD(arg0, void **, 0x188);
        if (temp_s0_2 != NULL) {
            func_0038D4FC(temp_s0_2);
            func_0041A3B0(temp_s0_2);
        }
    }
    temp_t7_3 = M2C_FIELD(arg0, s32 *, 0x180);
    if (temp_t7_3 != 0) {
        func_0024025C(temp_t7_3);
    }
    func_00240640();
    func_0041A3B0(arg0);
}
