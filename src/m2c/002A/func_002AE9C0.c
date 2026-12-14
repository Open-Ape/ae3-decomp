#include "common.h"
#include "record_state.h"

typedef struct {
    RecordState *state;
    _Bool active;
    f32 f08;
    f32 f0C;
    f32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
    f32 f20;
    f32 f24;
} Obj002AE9C0;

typedef struct {
    s32 f00;
    s32 f04;
    f32 f08;
} Resource002AE9C0;

void func_0038D2DC(RecordState *, void *);
void func_0038D610(RecordState *, s32);
void func_0038DA5C(RecordState *, s32);
void func_0038E0F4(RecordState *, s32);
s32 func_0038E4BC(RecordState *, const void *);
void *func_0038FCC4(void *, const void *, const void *, const void *);
extern void *D_006A3320;
extern char D_006F69C0[];
extern char D_006F69C8[];
extern char D_006F69F8[];
extern char D_006F6A00[];
extern char D_006F6EA8[];

/* The constructor is kept twice in retail (base-object and complete-object copies). */
static inline void construct(Obj002AE9C0 *self) {
    RecordState *state;

    state = allocate_record_state();
    self->state = state;
    if (D_006A3320 == NULL) {
        D_006A3320 = _Znwj(1);
    }
    func_0038D2DC(state, func_0038FCC4(D_006A3320, D_006F6EA8, D_006F69C0, D_006F69C8));
    func_0038D610(state, 4);
    func_0038DA5C(self->state, 0xC);
    func_0038E0F4(self->state, 5);
    self->active = 1;
    state = self->state;
    self->f10 = ((Resource002AE9C0 *)state->resource)->f08;
    self->f0C = 0.0f;
    self->f08 = 0.0f;
    self->f14 = func_0038E4BC(state, D_006F69F8);
    self->f18 = func_0038E4BC(self->state, D_006F6A00);
    {
        f32 zero = 0;

        self->f24 = zero;
        self->f20 = zero;
    }
}

void func_002AE9C0(Obj002AE9C0 *self) {
    construct(self);
}

void func_002AEAD4(Obj002AE9C0 *self) {
    construct(self);
}
