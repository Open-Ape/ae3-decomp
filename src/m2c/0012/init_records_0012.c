#include "common.h"
#include "m2c_macros.h"
#include "record_state.h"

M2C_UNK func_00288498(M2C_UNK, M2C_UNK, M2C_UNK);
void func_0038D280(RecordState *);
void func_0038D2DC(RecordState *, void *);
M2C_UNK func_0038D610(RecordState *, s32);
void func_0038DA5C(RecordState *, s32);
void *func_0038FCC4(void *, const void *, const void *, const void *);
M2C_UNK func_00125E98(void *);
extern void *D_006A3320;
extern M2C_UNK D_006C60B0;
extern M2C_UNK D_006C60C0;
extern M2C_UNK D_006C60C8;

void func_00124D4C(void *arg0) {
    RecordState *current;
    RecordState *state;

    M2C_FIELD(arg0, s32 *, 0) = 0;
    M2C_FIELD(arg0, s32 *, 4) = 0;
    func_00288498(3, 0x40, 0x10);
    state = allocate_record_state();
    M2C_FIELD(arg0, RecordState **, 8) = state;
    if (D_006A3320 == NULL) {
        D_006A3320 = _Znwj(1);
    }
    func_0038D2DC(state, func_0038FCC4(D_006A3320, &D_006C60C8, &D_006C60B0, &D_006C60C0));
    func_0038D610(state, 3);
    func_0038DA5C(M2C_FIELD(arg0, RecordState **, 8), 0xC);
    current = M2C_FIELD(arg0, RecordState **, 8);
    M2C_FIELD(arg0, f32 *, 0x1C) = (f32) (M2C_FIELD(current->resource, f32 *, 8) - 1.0f);
    func_0038D280(current);
    func_00125E98(arg0);
}

void func_00124E44(void *arg0) {
    RecordState *current;
    RecordState *state;

    M2C_FIELD(arg0, s32 *, 0) = 0;
    M2C_FIELD(arg0, s32 *, 4) = 0;
    func_00288498(3, 0x40, 0x10);
    state = allocate_record_state();
    M2C_FIELD(arg0, RecordState **, 8) = state;
    if (D_006A3320 == NULL) {
        D_006A3320 = _Znwj(1);
    }
    func_0038D2DC(state, func_0038FCC4(D_006A3320, &D_006C60C8, &D_006C60B0, &D_006C60C0));
    func_0038D610(state, 3);
    func_0038DA5C(M2C_FIELD(arg0, RecordState **, 8), 0xC);
    current = M2C_FIELD(arg0, RecordState **, 8);
    M2C_FIELD(arg0, f32 *, 0x1C) = (f32) (M2C_FIELD(current->resource, f32 *, 8) - 1.0f);
    func_0038D280(current);
    func_00125E98(arg0);
}
