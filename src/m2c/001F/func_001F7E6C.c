#include "common.h"
#include "m2c_macros.h"
void func_001F792C();
void func_00256CD0();
M2C_UNK func_00257C78();
void func_0025B550(void *);
void func_0028E6A4();
typedef struct { s32 a, b; } Pair;
void *func_004D10A8(void *, s32, Pair, s32);
extern M2C_UNK D_006AD8B8;
extern Pair D_006DD090;
extern M2C_UNK D_006DD098;

typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));
typedef float v4sf __attribute__((vector_size(16)));
void func_001F7E6C(void *arg0) {
    s32 var_s2;
    s32 var_s3;
    s32 var_s4;
    void *var_s0;
    void *var_s0_2;
    void *var_s2_2;

    var_s0 = arg0 + 0x77C;
    var_s2 = 1;
    func_0025B550(arg0);
    M2C_FIELD(arg0, s32 *, 0x238) = 0;
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006AD8B8;
    func_0028E6A4(arg0 + 0x23C);
    M2C_FIELD(arg0, s32 *, 0x750) = 0;
    func_001F792C(arg0 + 0x75C);
    do {
        var_s2 -= 1;
        func_00256CD0(var_s0);
        var_s0 += 0x1C;
    } while (var_s2 != -1);
    var_s2_2 = arg0 + 0x7B4;
    var_s4 = 1;
    do {
        var_s0_2 = var_s2_2;
        var_s3 = 4;
loop_4:
        var_s3 -= 1;
        func_00256CD0(var_s0_2);
        var_s0_2 += 0x1C;
        if (var_s3 != -1) {
            goto loop_4;
        }
        var_s4 -= 1;
        var_s2_2 += 0x8C;
    } while (var_s4 != var_s3);
    func_00257C78(arg0 + 0x990);
    func_004D10A8(arg0, (s32)&D_006DD098, D_006DD090, 0x10);
}
