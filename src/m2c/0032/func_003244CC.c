#include "common.h"
#include "m2c_macros.h"

typedef struct { u128 lo, hi; } Key;
void * _Znwj(u32);
M2C_UNK func_00255284();
M2C_UNK func_0033BFB8();
void func_00344E3C();
s32 func_00350D00();
s32 func_00351418();
void Octaword_fromText(void *, const char *);
int strcmp(const char *, const char *);
extern s32 D_00649674;
extern const char D_00709BB8[];

M2C_UNK **func_003244CC(void *arg0, void *arg1) {
    u8 sp[0x40] __attribute__((aligned(16)));
    M2C_UNK **var_s0;
    void *var_s1;
    void *var_s2;
    void *var_s3;

    var_s3 = arg0;
    var_s2 = arg1;
    if (strcmp((const char *)func_00351418(arg1, 5), D_00709BB8) != 0) {
        Octaword_fromText(sp, var_s2 + 3);
        func_00255284(D_00649674, sp, 0);
    }
    var_s1 = (sp + 0x20);
    var_s0 = _Znwj(0x70);
    *(Key *)sp = *(const Key *)var_s2;
    func_00350D00(var_s1, 0, 0);
    func_0033BFB8(var_s0, sp, var_s1, 2);
    func_00344E3C(M2C_FIELD(var_s3, s32 *, 4), var_s0);
    return var_s0;
}
