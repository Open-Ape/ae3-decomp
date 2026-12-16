/* matching device: -O2 -G0 -fno-guess-branch-probability preserves instruction ordering and register allocation. */
#include "common.h"
#include "m2c_macros.h"

void _ZdlPv(void *);
void func_0016525C();
void * func_0016533C();
void func_003214CC();
void func_003489A8();
void func_00349B50();
void func_00349CB8();
void func_00351358();
void func_003555C4();
extern M2C_UNK D_006B1BC0;
extern M2C_UNK D_006B3278;
extern M2C_UNK D_006B3298;
extern M2C_UNK D_0070F988;
extern M2C_UNK D_0070FAB8;

void func_005A352C(void *arg0) {
    void *temp_s0_2;
    s32 var_s4;
    void *temp_s0;
    void *temp_s3;
    void *var_s2;

    temp_s0 = arg0 + 0xC0;
    var_s2 = arg0 + 0xC4;
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B3278;
    var_s4 = 1;
    temp_s3 = M2C_FIELD(arg0, void **, 0x20);
    func_003555C4(temp_s3 + 0x10);
    func_003489A8(M2C_FIELD(arg0, void **, 0x20) + 0x3D0);
    *(s32 *)func_0016533C(temp_s0) = 0;
    func_0016525C(temp_s0, 1);
    func_0016525C(arg0 + 0xBC, 1);
    do {
        func_0016525C(var_s2, 1);
        var_s4 -= 1;
        var_s2 += 4;
    } while (var_s4 >= 0);
    temp_s0_2 = temp_s3 + 0x3D0;
    func_00349CB8(temp_s0_2, 0);
    M2C_FIELD(temp_s3, _Bool *, 0x851) = 0;
    func_00349B50(temp_s0_2, &D_0070FAB8);
    func_00349B50(temp_s0_2, &D_0070F988);
    M2C_FIELD(arg0, M2C_UNK **, 0xF0) = &D_006B3298;
    func_003214CC(arg0 + 0xF0);
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B1BC0;
    func_00351358(arg0);
    _ZdlPv(arg0);
}
