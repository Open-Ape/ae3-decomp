#include "common.h"
#include "m2c_macros.h"

M2C_UNK __sinit(void *);                            /* extern */
M2C_UNK _fwalk(M2C_UNK *);                          /* extern */
s32 func_00162078();                                /* extern */
s32 func_00166380();                   /* extern */
M2C_UNK func_00180A5C();             /* extern */
M2C_UNK func_0018904C();             /* extern */
M2C_UNK func_0018B5E8();             /* extern */
M2C_UNK func_0027A6A4();                         /* extern */
M2C_UNK func_002C3A58();                         /* extern */
M2C_UNK func_002C3AE8();                         /* extern */
M2C_UNK func_00325584();                    /* extern */
void *func_0033F144(void *);                             /* extern */
M2C_UNK func_00344728();                  /* extern */
M2C_UNK func_00344760();                  /* extern */
M2C_UNK func_0036843C();                            /* extern */
M2C_UNK func_003FBCE8();      /* extern */
M2C_UNK func_004154B0();                      /* extern */
s64 func_00423E88();                        /* extern */
M2C_UNK func_004318B0();    /* extern */
s64 func_004328C0();              /* extern */
M2C_UNK func_00433F10();  /* extern */
s32 func_004361C8();                             /* extern */
void func_00432A30();            /* static */
extern s32 D_00697060;
extern s32 D_0069706C;
extern void *D_006A1300;
extern M2C_UNK D_006B7CCC;
extern M2C_UNK D_006B7D18;
extern M2C_UNK D_0072B1E8;
extern s32 D_0072D660;
extern M2C_UNK fflush;
/*
Decompilation failure in function func_004A15B4:
Cannot find branch target .L004A15A0
*/

void func_006041AC(void *arg0, s32 arg1) {
    void **temp_t7;

    temp_t7 = M2C_FIELD(arg0, void ***, 8);
    if (temp_t7 != NULL) {
        M2C_FIELD(*temp_t7, void (**)(void **, s32, s32), 4)(temp_t7, M2C_FIELD(arg0, s32 *, 4), arg1);
    }
}
