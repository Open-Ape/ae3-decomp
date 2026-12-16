#include "common.h"
#include "m2c_macros.h"
void func_00256CD0();
void func_002573CC();
void func_0025B550(void *);
void func_0028E6A4();
typedef struct { s32 a, b; } Pair;
void *func_0055520C(void *, s32, Pair, s32);
extern M2C_UNK D_006B09C8;
extern Pair D_00702C18;
extern M2C_UNK D_00702C20;

typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));
typedef float v4sf __attribute__((vector_size(16)));
void func_002FA154(void *arg0) {
    s32 *var_t5;
    s32 *var_t6;
    s32 var_a7;
    void *var_s0;
    s32 var_s2;
    s32 var_t4;

    var_s0 = arg0 + 0x830;
    func_0025B550(arg0);
    var_s2 = 2;
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B09C8;
    func_0028E6A4(arg0 + 0x238);
    M2C_FIELD(arg0, s32 *, 0x760) = 0;
    func_002573CC(arg0 + 0x770);
    do {
        var_s2 -= 1;
        func_00256CD0(var_s0);
        var_s0 += 0x1C;
    } while (var_s2 != -1);
    var_t5 = arg0 + 0x884;
    var_a7 = 2;
    do {
        var_t6 = var_t5;
        var_t4 = 2;
loop_4:
        *var_t6 = 0;
        var_t4 -= 1;
        var_t6++;
        if (var_t4 != -1) {
            goto loop_4;
        }
        var_a7 -= 1;
        var_t5 += 3;
    } while (var_a7 != var_t4);
    func_0055520C(arg0, (s32)&D_00702C20, D_00702C18, 0x10);
}
