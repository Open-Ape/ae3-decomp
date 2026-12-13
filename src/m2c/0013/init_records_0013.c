#include "common.h"
#include "m2c_macros.h"
#include "record_state.h"

M2C_UNK func_00132708(void *);
M2C_UNK func_00288498(M2C_UNK, M2C_UNK, M2C_UNK);
void func_0038D280(RecordState *);
void func_0038D2DC(RecordState *, void *);
M2C_UNK func_0038D610(RecordState *, s32);
void func_0038DA5C(RecordState *, s32);
s32 func_0038E4BC(RecordState *, M2C_UNK *);
void *func_0038FCC4(void *, const void *, const void *, const void *);
extern void *D_006A3320;
extern M2C_UNK D_006C8860;
extern M2C_UNK D_006C8870;
extern M2C_UNK D_006C8878;
extern M2C_UNK D_006C8880;
extern M2C_UNK D_006C8890;
extern M2C_UNK D_006C88A0;
extern M2C_UNK D_006C88A8;
extern M2C_UNK D_006C88B0;

void func_001323A0(void *arg0) {
    RecordState *current;
    RecordState *state;

    func_00288498(0xE, 0x40, 0);
    state = allocate_record_state();
    M2C_FIELD(arg0, RecordState **, 0x1C) = state;
    if (D_006A3320 == NULL) {
        D_006A3320 = _Znwj(1);
    }
    func_0038D2DC(state, func_0038FCC4(D_006A3320, &D_006C8878, &D_006C8860, &D_006C8870));
    func_0038D610(state, 0xE);
    func_0038D280(M2C_FIELD(arg0, RecordState **, 0x1C));
    func_0038DA5C(M2C_FIELD(arg0, RecordState **, 0x1C), 4);
    current = M2C_FIELD(arg0, RecordState **, 0x1C);
    M2C_FIELD(arg0, f32 *, 0x20) = (f32) (M2C_FIELD(current->resource, f32 *, 8) - 1.0f);
    M2C_FIELD(arg0, s32 *, 0x24) = func_0038E4BC(current, &D_006C8880);
    M2C_FIELD(arg0, s32 *, 0x28) = func_0038E4BC(M2C_FIELD(arg0, RecordState **, 0x1C), &D_006C8890);
    M2C_FIELD(arg0, s32 *, 0x30) = func_0038E4BC(M2C_FIELD(arg0, RecordState **, 0x1C), &D_006C88A0);
    M2C_FIELD(arg0, s32 *, 0x34) = func_0038E4BC(M2C_FIELD(arg0, RecordState **, 0x1C), &D_006C88A8);
    M2C_FIELD(arg0, s32 *, 0x38) = func_0038E4BC(M2C_FIELD(arg0, RecordState **, 0x1C), &D_006C88B0);
    M2C_FIELD(arg0, s32 *, 0x2C) = 0;
    M2C_FIELD(arg0, s32 *, 0x14) = 0;
    func_00132708(arg0);
}

void func_001324FC(void *arg0) {
    RecordState *current;
    RecordState *state;

    func_00288498(0xE, 0x40, 0);
    state = allocate_record_state();
    M2C_FIELD(arg0, RecordState **, 0x1C) = state;
    if (D_006A3320 == NULL) {
        D_006A3320 = _Znwj(1);
    }
    func_0038D2DC(state, func_0038FCC4(D_006A3320, &D_006C8878, &D_006C8860, &D_006C8870));
    func_0038D610(state, 0xE);
    func_0038D280(M2C_FIELD(arg0, RecordState **, 0x1C));
    func_0038DA5C(M2C_FIELD(arg0, RecordState **, 0x1C), 4);
    current = M2C_FIELD(arg0, RecordState **, 0x1C);
    M2C_FIELD(arg0, f32 *, 0x20) = (f32) (M2C_FIELD(current->resource, f32 *, 8) - 1.0f);
    M2C_FIELD(arg0, s32 *, 0x24) = func_0038E4BC(current, &D_006C8880);
    M2C_FIELD(arg0, s32 *, 0x28) = func_0038E4BC(M2C_FIELD(arg0, RecordState **, 0x1C), &D_006C8890);
    M2C_FIELD(arg0, s32 *, 0x30) = func_0038E4BC(M2C_FIELD(arg0, RecordState **, 0x1C), &D_006C88A0);
    M2C_FIELD(arg0, s32 *, 0x34) = func_0038E4BC(M2C_FIELD(arg0, RecordState **, 0x1C), &D_006C88A8);
    M2C_FIELD(arg0, s32 *, 0x38) = func_0038E4BC(M2C_FIELD(arg0, RecordState **, 0x1C), &D_006C88B0);
    M2C_FIELD(arg0, s32 *, 0x2C) = 0;
    M2C_FIELD(arg0, s32 *, 0x14) = 0;
    func_00132708(arg0);
}
