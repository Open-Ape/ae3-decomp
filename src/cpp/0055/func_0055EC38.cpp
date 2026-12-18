#include "common.h"
#include "m2c_macros.h"

typedef struct { s128 a, b; } Name;
typedef struct State State;
struct State { struct { void (*unused)(State *); void (*destroy)(State *); } *vt; };
typedef struct { void *vt, *owner; State *state; s128 pos; u8 active; } Action;
extern "C" {
void func_00276538(s32, s128);
void func_002767F4(void *);
s32 func_00276B68(void *, Name *, s32, s32, f32);
f32 func_002773D4(void *, s32, s32);
State *func_0030D0DC(void *);
void func_003103A8(void *, s32);
s32 func_003161B8(void *, s32, u8, u8);
int func_003167B0(char *);
void func_003167E0(void **, s32);
int func_00316808(char *);
u8 func_00316814(char *);
void func_00316820(void **);
extern const Name D_00705320;

/* The owner, position and state pointer are inferred from their uses in the calls. */
s32 func_0055EC38(Action *self, s32 arg)
{
    void *owner = self->owner;
    char *manager = M2C_FIELD(owner, char **, 0x20);
    void *body = M2C_FIELD(owner, void **, 0x14);
    s32 active;

    if (func_003167B0(manager) == 1 && func_00316814(manager)) {
        func_00316820((void **)manager);
        if (func_00316808(manager) >= 3) {
            func_003167E0((void **)manager, 0);
            func_003103A8(owner, 0);
            self->active = 0;
        }
    }
    active = func_003167B0(manager);
    if (active == 1 && !self->active) {
        State *next;
        self->pos = M2C_FIELD(body, s128 *, 0x50);
        next = func_0030D0DC(owner);
        if (self->state)
            self->state->vt->destroy(self->state);
        self->state = next;
        func_003103A8(owner, 0);
        self->active = active;
    }
    State **slot = &self->state;
    if (*slot && func_003161B8(slot, arg, 0, 0))
        func_00276538((s32)body, self->pos);
    if (!self->state) {
        Name name;
        name = D_00705320;
        if (func_00276B68(body, &name, 0, 0, 0.0f))
            func_002767F4(body);
        func_002773D4(body, 0, 0);
    }
    return 0;
}
}
