#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00159E40();                            /* extern */
M2C_UNK func_0015A488(M2C_UNK *);                   /* extern */
M2C_UNK func_001DA82C(M2C_UNK *);                   /* extern */
M2C_UNK func_001E9524();                            /* extern */
M2C_UNK func_001E95F8();                            /* extern */
M2C_UNK func_0024CF38();                            /* extern */
M2C_UNK func_00252C20(s32);                         /* extern */
s32 func_00252E1C();                                /* extern */
M2C_UNK func_00254280(s32);                         /* extern */
M2C_UNK func_0026CBC4();                            /* extern */
M2C_UNK func_0026CC30();                            /* extern */
M2C_UNK func_0026EB34();                            /* extern */
M2C_UNK func_00283E5C();                            /* extern */
M2C_UNK func_0028FB88(f32);                         /* extern */
M2C_UNK func_0028FC0C();                            /* extern */
M2C_UNK func_0031A52C();                            /* extern */
M2C_UNK func_00363164();                            /* extern */
M2C_UNK func_0038AB40();                            /* extern */
M2C_UNK func_0049A688(M2C_UNK *);                   /* extern */
extern f32 D_00635488;
extern M2C_UNK D_00635530;
extern u8 D_00635548;
extern s32 (***D_0063D564)(M2C_UNK);
extern s32 D_0064943C;
extern s32 (*D_006A3638)(M2C_UNK **);
extern s32 (*D_006A3878)(M2C_UNK **);
extern s32 (*D_006A5B48)(M2C_UNK **);
extern s8 D_0072C7A0;
extern M2C_UNK D_00771798;

void func_0015B750(void) {
    func_0031A52C();
    func_00254280(D_0064943C);
    func_00283E5C();
    func_0024CF38();
    func_001E9524();
    func_0028FB88(D_00635488);
    func_0028FC0C();
    func_0026EB34();
    func_0038AB40();
    func_00159E40();
    func_0015A488(&D_00635530);
    func_001E95F8();
    if (D_00635548 == 0) {
        func_0026CC30();
    }
    func_0026CBC4();
    func_00363164();
    if (D_0072C7A0 == 0) {
        func_0049A688(&D_00771798);
        D_0072C7A0 = 1;
    }
    func_001DA82C(&D_00771798);
    func_00252C20(func_00252E1C());
}
