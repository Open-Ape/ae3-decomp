#include "common.h"
#include "m2c_macros.h"

void _ZdlPv(void *);
void *_Znwj(M2C_UNK);
void func_00244548();
void func_00244788();
void func_0036F150();
void func_0036F178();

void func_004F2C3C(void *arg0) {
    struct { void ***it; void *owner; } frame;
    void ***temp_t7;
    void ***temp_t7_2;
    void ***var_a0;
    void **temp_a0;
    void *temp_s0;
    void *temp_v0;

    func_00244548(arg0);
    temp_s0 = M2C_FIELD(arg0, void **, 4);
    if (temp_s0 != NULL) {
        func_0036F178(temp_s0);
        _ZdlPv(temp_s0);
    }
    temp_v0 = _Znwj(0x10);
    func_0036F150(temp_v0, 8, 0x10, 0);
    temp_t7 = M2C_FIELD(arg0, void ****, 8);
    M2C_FIELD(arg0, void **, 4) = temp_v0;
    frame.it = temp_t7;
    var_a0 = temp_t7;
    frame.owner = arg0;
    if (var_a0 != M2C_FIELD(arg0, void ****, 0xC)) {
        do {
            temp_a0 = *var_a0;
            M2C_FIELD(*temp_a0, void (**)(void **, void **), 4)(temp_a0, &frame.owner);
            temp_t7_2 = frame.it + 1;
            frame.it = temp_t7_2;
            var_a0 = temp_t7_2;
        } while (temp_t7_2 != M2C_FIELD(arg0, void ****, 0xC));
    }
    func_00244788(arg0);
    M2C_FIELD(arg0, _Bool *, 0x14) = 0;
}
