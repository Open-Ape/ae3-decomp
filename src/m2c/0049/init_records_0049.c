#include "common.h"
#include "m2c_macros.h"
#include "record_state.h"

M2C_UNK func_00288498(M2C_UNK, M2C_UNK, M2C_UNK);
void func_0038D280(RecordState *);
void func_0038D2DC(RecordState *, void *);
M2C_UNK func_0038D610(RecordState *, s32);
void func_0038DA5C(RecordState *, s32);
void *func_0038FCC4(void *, const void *, const void *, const void *);

extern void *D_006A3320;
extern M2C_UNK D_006CB9C0;
extern M2C_UNK D_006CB9D8;
extern M2C_UNK D_006CB9E0;

void func_00499A68(void *arg0) {
    s32 *var_t6;
    s32 var_t5;
    RecordState *state;

    var_t5 = 7;
    var_t6 = arg0 + 0x18;
    do {
        *var_t6 = 0;
        var_t5 -= 1;
        var_t6 += 1;
    } while (var_t5 != -1);
    func_00288498(0x11, 0x10, 0);
    state = allocate_record_state();
    M2C_FIELD(arg0, RecordState **, 0) = state;
    if (D_006A3320 == NULL) {
        D_006A3320 = _Znwj(1);
    }
    func_0038D2DC(state, func_0038FCC4(D_006A3320, &D_006CB9E0, &D_006CB9C0, &D_006CB9D8));
    func_0038D610(state, 0x11);
    func_0038DA5C(M2C_FIELD(arg0, RecordState **, 0), 0xC);
    func_0038D280(M2C_FIELD(arg0, RecordState **, 0));
    M2C_FIELD(arg0, s32 *, 0x14) = 0;
    M2C_FIELD(arg0, s32 *, 0x10) = 0;
    M2C_FIELD(arg0, s32 *, 8) = 1;
    M2C_FIELD(arg0, s32 *, 0xC) = 0;
    M2C_FIELD(arg0, f32 *, 4) = (f32) (M2C_FIELD(M2C_FIELD(arg0, RecordState **, 0)->resource, f32 *, 8) - 1.0f);
}
