#include "common.h"

typedef struct Obj Obj;
typedef struct Self Self;

typedef s32 (*ObjMethod)(Obj *self, Self *owner, s32 id, u8 *ok, s32 arg);

typedef struct ObjVtbl {
    char pad[0x24];
    ObjMethod fn20;
} ObjVtbl;

struct Obj {
    ObjVtbl *vtbl;
};

struct Self {
    s32 f0;
    Obj *f4;
};

/* The callee returns a value (ignored here); declaring it void changes the argument register order. */
extern s32 enemy_ActionMachine_enter(Self *self, s32 v);

/* The virtual call goes through an inline wrapper; written directly, the vtable lands in t7 instead of t6. */
static inline s32 Obj_call20(Obj *o, Self *owner, s32 id, u8 *ok, s32 arg) {
    return o->vtbl->fn20(o, owner, id, ok, arg);
}

/* Sends the complete event to the current action state, attempts the returned transition and reports the event's
 * acceptance flag. */
u8 enemy_ActionMachine_complete(Self *self, s32 arg1) {
    u8 ok = 1;
    enemy_ActionMachine_enter(self, Obj_call20(self->f4, self, self->f0, &ok, arg1));
    return ok;
}
