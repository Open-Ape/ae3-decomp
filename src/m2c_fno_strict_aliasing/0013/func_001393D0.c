#include "cinema_state.h"
#include "record_state.h"
#include "m2c_macros.h"

extern void *D_006A3320;
s32 func_0038FCC4(void *, const void *, const void *, const void *);
void func_0038D2DC(RecordState *, s32);
s32 func_0038D610(RecordState *, s32);
void func_0038DA5C(RecordState *, s32);
void func_0038D9CC(RecordState *, s32);
void func_0038EFC8(RecordState *, f32);
void func_0038D4FC(RecordState *);
void _ZdlPv(void *);
M2C_UNK **func_00497C90(s32);
void func_00125F60(void *, s32, void *, s32, f32);
void func_00125E90(void *, s32);
void *func_0038AA78(void *, s32);
/* The name is copied as two quadwords before the lookup. */
typedef struct { u128 a, b; } Name;
s32 func_00362178(const Name *);
void func_0013273C(void *, f32, f32, f32);
void func_00133D8C(s32);
s32 func_0026CC60(void);
void func_0013296C(CinemaState *, void (*)(void));
void func_0013AEB0(void);
void func_001397C4(void);

extern char D_006C90A8[], D_006C90C0[], D_006C9220[], D_006C8B88[], D_00699D38[];
extern RecordState *D_00730644;
extern void *D_006A59F8;
extern Name D_006C9200;
extern s32 D_00730454, D_00730650;
extern f32 D_00730648, D_0073064C;
extern u8 D_006326B0;

/* matching device: inline the short-circuit skip check inside the last phase. */
static inline u8 skipped(void)
{
    if (D_006326B0)
        return func_0026CC60() ^ 1;
    return 0;
}

/* matching device: inline both cleanup paths so each reloads the global after the call. */
static inline void release(void)
{
    RecordState *state;
    func_0038D4FC(D_00730644);
    state = D_00730644;
    if (state) {
        func_0038D4FC(state);
        _ZdlPv(state);
    }
}

void func_001393D0(void)
{
    /* matching device: -fno-strict-aliasing orders the timer stores before the name copy. */
    Name name;
    if (start(cinema())) {
        RecordState *state = allocate_record_state();
        D_00730644 = state;
        if (!D_006A3320)
            D_006A3320 = _Znwj(1);
        func_0038D2DC(state, func_0038FCC4(D_006A3320, D_006C9220, D_006C90A8, D_006C90C0));
        func_0038D610(state, 16);
        func_0038DA5C(D_00730644, 12);
        D_00730648 = M2C_FIELD(D_00730644->resource, f32 *, 8) - 1.0f;
        D_0073064C = 0;
        D_00730650 = -1;
        /* matching device: form the destination before copying both halves. */
        Name *ptr = &name;
        *ptr = D_006C9200;
        func_00362178(&name);
    }
    cinema();
    if (in_phase(cinema(), 1)) {
        if (D_006326B0)
            return;
        func_0038AA78(D_00699D38, 0);
    }
    if (in_phase(cinema(), 2)) {
        func_0013273C(D_006A59F8, 0.0f, 0.0f, 1.0f);
        func_0038D9CC(D_00730644, 8);
        func_0038EFC8(D_00730644, D_0073064C);
        if (D_00730650 == -1) {
            if (D_00730648 <= D_0073064C) {
                D_0073064C = D_00730648;
                D_00730650 = 60;
            } else {
                D_0073064C += 1.0f;
            }
        }
    }
    if (in_phase(cinema(), 3)) {
        func_00133D8C(D_00730454);
        if (skipped()) {
            release();
            func_0013296C(cinema(), func_0013AEB0);
        }
        if (!D_006326B0) {
            if (D_00730650 == 0) {
                release();
                func_0013296C(cinema(), func_001397C4);
            } else if (D_00730650 != -1) {
                --D_00730650;
            }
        }
    }
}
