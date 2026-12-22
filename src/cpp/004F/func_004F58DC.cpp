/*
 * Constructor of a timed effect object. It looks its parameter block up by name, copies the tuning values, position
 * and direction, and starts the first effect and sound at that position.
 */
#include "common.h"

/* Layout and field names inferred from the parameter copies and calls. */
struct Pair { s32 a[4], b[4]; } __attribute__((aligned(16)));
struct Handle { u16 index, generation; };
struct Params {
    u8 pad00[0x60];
    Pair first;
    u8 pad80[0x20];
    Pair second;
    f32 time;
    u8 padC4[4];
    f32 scale, start, end, step;
};
struct Object {
    void **methods;
    u8 pad04[0x54];
    s32 state;
    f32 start, prev, step, end;
    u8 pad6C[4];
    u128 position, direction;
    f32 time;
    s32 owner;
    s64 serial;
    bool active;
    Params *params;
};

extern "C" {
extern s64 D_006A2F28;
extern void *D_006AE8E0[];
extern const char D_006E9DC8[], D_006E9DD8[];
void func_0020AE70(Object *, const char *, s32, s32, s32);
s32 func_001D4D14();
s32 func_00246F88(const char *, s32);
void func_0035AB88(Pair *, const char *);
/* matching device: the pair is passed by address and the result is used as a pointer; the definition returns a word. */
Params *func_001D4CD0(s32, Pair *);
/* matching device: the result is ignored here, and the signed direction keeps the order of the argument moves. */
void func_00238C80(Handle *, u128, Pair *, s128, f32);
s32 func_00238D48(u128, Pair *);

void func_004F58DC(Object *self, s32 id, const char *name, u128 position, s128 direction, s32 owner)
{
    Pair pair;
    func_0020AE70(self, D_006E9DC8, 0xB0, id, 7);
    self->methods = D_006AE8E0;
    self->owner = owner;
    s64 serial = D_006A2F28++;
    self->serial = serial;
    s32 table = func_00246F88(D_006E9DD8, func_001D4D14());
    func_0035AB88(&pair, name);
    Params *params = func_001D4CD0(table, &pair);
    self->active = true;
    self->state = 0;
    self->params = params;
    self->prev = self->step;
    pair = params->first;
    self->time = params->time;
    self->start = params->start;
    self->position = position;
    self->step = params->step;
    self->end = params->end;
    self->direction = direction;
    Handle result;
    func_00238C80(&result, position, &pair, direction, params->scale);
    pair = self->params->second;
    func_00238D48(self->position, &pair);
}
}
