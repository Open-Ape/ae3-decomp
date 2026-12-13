#include "common.h"
#include "m2c_macros.h"
#include "record_state.h"

void func_0038D2DC(RecordState *, void *);
M2C_UNK func_0038D610(RecordState *, s32);
void func_0038DA5C(RecordState *, s32);
s32 func_0038E4BC(RecordState *, M2C_UNK *);
void *func_0038FCC4(void *, const void *, const void *, const void *);
extern void *D_006A3320;
extern M2C_UNK D_006F69C0;
extern M2C_UNK D_006F69C8;
extern M2C_UNK D_006F7228;
extern M2C_UNK D_006F7238;
extern M2C_UNK D_006F7240;
extern M2C_UNK D_006F7248;
extern M2C_UNK D_006F7250;
void func_0038E0F4(RecordState *, s32);
void func_0038D280(RecordState *);
extern M2C_UNK D_006F74A8;

void func_002B1DB4(void *arg0) {
    RecordState *current;
    RecordState *state;

    state = allocate_record_state();
    M2C_FIELD(arg0, RecordState **, 0) = state;
    if (D_006A3320 == NULL) {
        D_006A3320 = _Znwj(1);
    }
    func_0038D2DC(state, func_0038FCC4(D_006A3320, &D_006F7228, &D_006F69C0, &D_006F69C8));
    func_0038D610(state, 7);
    func_0038DA5C(M2C_FIELD(arg0, RecordState **, 0), 4);
    current = M2C_FIELD(arg0, RecordState **, 0);
    M2C_FIELD(arg0, f32 *, 8) = (f32) (M2C_FIELD(current->resource, f32 *, 8) - 1.0f);
    M2C_FIELD(arg0, s32 *, 0x1C) = func_0038E4BC(current, &D_006F7238);
    M2C_FIELD(arg0, s32 *, 0x20) = func_0038E4BC(M2C_FIELD(arg0, RecordState **, 0), &D_006F7240);
    M2C_FIELD(arg0, s32 *, 0x24) = func_0038E4BC(M2C_FIELD(arg0, RecordState **, 0), &D_006F7248);
    M2C_FIELD(arg0, s32 *, 0x28) = func_0038E4BC(M2C_FIELD(arg0, RecordState **, 0), &D_006F7250);
    M2C_FIELD(arg0, s32 *, 0x14) = -1;
}

void func_002B1EE0(void *arg0) {
    RecordState *current;
    RecordState *state;

    state = allocate_record_state();
    M2C_FIELD(arg0, RecordState **, 0) = state;
    if (D_006A3320 == NULL) {
        D_006A3320 = _Znwj(1);
    }
    func_0038D2DC(state, func_0038FCC4(D_006A3320, &D_006F7228, &D_006F69C0, &D_006F69C8));
    func_0038D610(state, 7);
    func_0038DA5C(M2C_FIELD(arg0, RecordState **, 0), 4);
    current = M2C_FIELD(arg0, RecordState **, 0);
    M2C_FIELD(arg0, f32 *, 8) = (f32) (M2C_FIELD(current->resource, f32 *, 8) - 1.0f);
    M2C_FIELD(arg0, s32 *, 0x1C) = func_0038E4BC(current, &D_006F7238);
    M2C_FIELD(arg0, s32 *, 0x20) = func_0038E4BC(M2C_FIELD(arg0, RecordState **, 0), &D_006F7240);
    M2C_FIELD(arg0, s32 *, 0x24) = func_0038E4BC(M2C_FIELD(arg0, RecordState **, 0), &D_006F7248);
    M2C_FIELD(arg0, s32 *, 0x28) = func_0038E4BC(M2C_FIELD(arg0, RecordState **, 0), &D_006F7250);
    M2C_FIELD(arg0, s32 *, 0x14) = -1;
}

void func_002B3BD8(RecordState **arg0) {
    RecordState *state;

    state = allocate_record_state();
    *arg0 = state;
    if (D_006A3320 == NULL) {
        D_006A3320 = _Znwj(1);
    }
    func_0038D2DC(state, func_0038FCC4(D_006A3320, &D_006F74A8, &D_006F69C0, &D_006F69C8));
    func_0038D610(state, 4);
    func_0038DA5C(*arg0, 0xC);
    func_0038E0F4(*arg0, 5);
    func_0038D280(*arg0);
}

void func_002B3CA0(RecordState **arg0) {
    RecordState *state;

    state = allocate_record_state();
    *arg0 = state;
    if (D_006A3320 == NULL) {
        D_006A3320 = _Znwj(1);
    }
    func_0038D2DC(state, func_0038FCC4(D_006A3320, &D_006F74A8, &D_006F69C0, &D_006F69C8));
    func_0038D610(state, 4);
    func_0038DA5C(*arg0, 0xC);
    func_0038E0F4(*arg0, 5);
    func_0038D280(*arg0);
}
