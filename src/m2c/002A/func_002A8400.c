#include "common.h"
#include "record_state.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    s32 count;
    f32 w;
    _Bool active;
} Slot002A8400;

typedef struct {
    u128 name[2];
    _Bool f20;
    _Bool f21;
    _Bool f22;
    _Bool f23;
    _Bool f24;
    _Bool f25;
    Slot002A8400 slots[4];
    RecordState *state;
} Obj002A8400;

void func_0038D2DC(RecordState *, void *);
void func_0038D610(RecordState *, s32);

#define CLEAR_SLOT(slot) \
    (slot).x = zero;     \
    (slot).y = zero;     \
    (slot).z = zero;     \
    (slot).count = 0;    \
    (slot).w = zero;     \
    (slot).active = 0

/* The constructor is kept twice in retail (base-object and complete-object copies). */
static inline __attribute__((always_inline)) void construct(Obj002A8400 *self, const u128 *name, void *resource, s32 count) {
    RecordState *state;
    f32 zero = 0;

    self->name[0] = name[0];
    self->name[1] = name[1];
    self->f20 = 1;
    self->f21 = 1;
    self->f22 = 1;
    self->f23 = 1;
    self->f24 = 0;
    self->f25 = 1;
    CLEAR_SLOT(self->slots[0]);
    CLEAR_SLOT(self->slots[1]);
    CLEAR_SLOT(self->slots[2]);
    CLEAR_SLOT(self->slots[3]);
    state = allocate_record_state();
    self->state = state;
    func_0038D2DC(state, resource);
    func_0038D610(state, count);
}

void func_002A8400(Obj002A8400 *self, const u128 *name, void *resource, s32 count) {
    construct(self, name, resource, count);
}

void func_002A850C(Obj002A8400 *self, const u128 *name, void *resource, s32 count) {
    construct(self, name, resource, count);
}
