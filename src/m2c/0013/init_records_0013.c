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

typedef struct {
    u8 pad[0x14];
    s32 unk14;
#ifndef VERSION_SCPS_15096
    f32 time;
#endif
    RecordState *group;
    f32 anim_length;
    s32 start_mark;
    s32 end_mark;
    f32 anim_frame;
    s32 tenths;
    s32 seconds;
    s32 tens;
} Timer;

void func_001323A0(void *arg0) {
    Timer *timer = arg0;
    RecordState *current;
    RecordState *state;

    func_00288498(0xE, 0x40, 0);
    state = allocate_record_state();
    timer->group = state;
    if (D_006A3320 == NULL) {
        D_006A3320 = _Znwj(1);
    }
    func_0038D2DC(state, func_0038FCC4(D_006A3320, &D_006C8878, &D_006C8860, &D_006C8870));
    func_0038D610(state, 0xE);
    func_0038D280(timer->group);
    func_0038DA5C(timer->group, 4);
    current = timer->group;
    timer->anim_length = (f32) (M2C_FIELD(current->resource, f32 *, 8) - 1.0f);
    timer->start_mark = func_0038E4BC(current, &D_006C8880);
    timer->end_mark = func_0038E4BC(timer->group, &D_006C8890);
    timer->tenths = func_0038E4BC(timer->group, &D_006C88A0);
    timer->seconds = func_0038E4BC(timer->group, &D_006C88A8);
    timer->tens = func_0038E4BC(timer->group, &D_006C88B0);
    timer->anim_frame = 0.0f;
    timer->unk14 = 0;
    func_00132708(arg0);
}

void func_001324FC(void *arg0) {
    Timer *timer = arg0;
    RecordState *current;
    RecordState *state;

    func_00288498(0xE, 0x40, 0);
    state = allocate_record_state();
    timer->group = state;
    if (D_006A3320 == NULL) {
        D_006A3320 = _Znwj(1);
    }
    func_0038D2DC(state, func_0038FCC4(D_006A3320, &D_006C8878, &D_006C8860, &D_006C8870));
    func_0038D610(state, 0xE);
    func_0038D280(timer->group);
    func_0038DA5C(timer->group, 4);
    current = timer->group;
    timer->anim_length = (f32) (M2C_FIELD(current->resource, f32 *, 8) - 1.0f);
    timer->start_mark = func_0038E4BC(current, &D_006C8880);
    timer->end_mark = func_0038E4BC(timer->group, &D_006C8890);
    timer->tenths = func_0038E4BC(timer->group, &D_006C88A0);
    timer->seconds = func_0038E4BC(timer->group, &D_006C88A8);
    timer->tens = func_0038E4BC(timer->group, &D_006C88B0);
    timer->anim_frame = 0.0f;
    timer->unk14 = 0;
    func_00132708(arg0);
}
