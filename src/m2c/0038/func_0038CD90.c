#include "common.h"
#include "record_state.h"

typedef struct {
    _Bool ready;
    s32 f04;
    s32 f08;
    RecordState *state;
} Obj0038CD90;

s32 func_00288498(s32, s32, s32);
void func_0038D2DC(RecordState *, void *);
void func_0038D610(RecordState *, s32);
void func_0038DA5C(RecordState *, s32);
void *func_0038FCC4(void *, const void *, const void *, const void *);
extern void *D_006A3320;
extern void *D_00699D58;
extern char D_0071E110[];
extern char D_0071E118[];
extern s32 D_00745EA4;

/* The constructor is kept twice in retail (base-object and complete-object copies). */
static inline void construct(Obj0038CD90 *self) {
    RecordState *state;

    func_00288498(0x20, 0x10, 0x10);
    state = allocate_record_state();
    self->state = state;
    if (D_006A3320 == NULL) {
        D_006A3320 = _Znwj(1);
    }
    func_0038D2DC(state, func_0038FCC4(D_006A3320, D_00699D58, D_0071E110, D_0071E118));
    func_0038D610(state, 0x20);
    func_0038DA5C(self->state, 4);
    self->f04 = 0;
    self->ready = 0;
    D_00745EA4 = 0;
}

void func_0038CD90(Obj0038CD90 *self) {
    construct(self);
}

void func_0038CE68(Obj0038CD90 *self) {
    construct(self);
}
