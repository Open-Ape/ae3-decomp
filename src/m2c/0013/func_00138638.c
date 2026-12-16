#include "cinema_state.h"
#include "record_state.h"
#include "m2c_macros.h"

extern void *D_006A3320;
void *func_0038FCC4(void *, const void *, const void *, const void *);
void func_0038D2DC(RecordState *, void *);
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
typedef struct { u128 a, b; } Name;
s32 func_00362178(const Name *);
void func_0013273C(void *, f32, f32, f32);
void func_00133D8C(s32);
s32 func_0026CC60(void);
void func_0013296C(CinemaState *, void (*)(void));
void func_0013AEB0(void);
void func_00138A5C(void);

extern char D_006C90A8[], D_006C90C0[], D_006C9190[], D_006C8B88[], D_00699D38[];
extern RecordState *D_007305F0;
extern void *D_006A59F8;
extern Name D_006C9170;
extern s32 D_00730450, D_00730600;
extern f32 D_007305F4, D_007305F8;
extern u8 D_007305FC, D_006326B0;

static inline u8 skipped(void)
{
    if (D_006326B0)
        return func_0026CC60() ^ 1;
    return 0;
}

static inline void release(void)
{
    RecordState *state;
    func_0038D4FC(D_007305F0);
    state = D_007305F0;
    if (state) {
        func_0038D4FC(state);
        _ZdlPv(state);
    }
}

void func_00138638(void)
{
    Name name;
    if (start(cinema())) {
        RecordState *state = allocate_record_state();
        D_007305F0 = state;
        if (!D_006A3320)
            D_006A3320 = _Znwj(1);
        func_0038D2DC(state, func_0038FCC4(D_006A3320, D_006C9190, D_006C90A8, D_006C90C0));
        func_0038D610(state, 16);
        func_0038DA5C(D_007305F0, 12);
        D_007305F4 = M2C_FIELD(D_007305F0->resource, f32 *, 8) - 1.0f;
        D_007305F8 = 0;
        D_007305FC = 0;
        func_00125F60(func_00497C90(0), 0, D_006C8B88, 0, -1.0f);
        func_00125E90(func_00497C90(0), 8);
        D_00730600 = 0;
    }
    cinema();
    if (in_phase(cinema(), 1)) {
        if (D_006326B0)
            return;
        func_0038AA78(D_00699D38, 0);
        if (++D_00730600 == 101) {
            name = D_006C9170;
            func_00362178(&name);
        }
    }
    if (in_phase(cinema(), 2)) {
        func_0013273C(D_006A59F8, 0.0f, 0.0f, 1.0f);
        func_0038D9CC(D_007305F0, 8);
        func_0038EFC8(D_007305F0, D_007305F8);
        if (D_007305F4 <= D_007305F8) {
            D_007305FC = 1;
            D_007305F8 -= D_007305F4;
        } else {
            D_007305F8 += 1.0f;
        }
    }
    if (in_phase(cinema(), 3)) {
        func_00133D8C(D_00730450);
        if (skipped()) {
            release();
            func_0013296C(cinema(), func_0013AEB0);
        }
        if (D_007305FC) {
            release();
            func_0013296C(cinema(), func_00138A5C);
        }
    }
}
