/*
 * Constructor of a timed effect object. It looks its parameter block up by name, copies the tuning values, position
 * and direction, and starts the first effect and sound at that position.
 */
#include "game/entity/ExploadeEntity.h"

struct Pair { s32 a[4], b[4]; } __attribute__((aligned(16)));
struct Handle { u16 index, generation; };

extern "C" {
extern s64 D_006A2F28;
extern void *ExploadeEntity_vtable[];
extern const char D_006E9DC8[], D_006E9DD8[];
void Entity_construct_base(ExploadeEntity *, const char *, s32, s32, s32);
s32 func_001D4D14();
s32 func_00246F88(const char *, s32);
void Octaword_fromText(Pair *, const char *);
/* matching device: the pair is passed by address and the result is used as a pointer; the definition returns a word. */
ExploadeEntityParams *func_001D4CD0(s32, Pair *);
/* matching device: the result is ignored here, and the signed direction keeps the order of the argument moves. */
void func_00238C80(Handle *, u128, Pair *, s128, f32);
s32 func_00238D48(u128, Pair *);

/* matching device: (u128 &) reads or writes a vector as a quadword, which keeps the order of the loads and stores. */
void ExploadeEntity_construct(ExploadeEntity *self, s32 id, const char *name, u128 position, s128 direction, s32 owner)
{
    Pair pair;
    Entity_construct_base(self, D_006E9DC8, 0xB0, id, 7);
    *(void ***)self = ExploadeEntity_vtable;
    self->source = (Entity *)owner;
    s64 serial = D_006A2F28++;
    self->serial = serial;
    s32 table = func_00246F88(D_006E9DD8, func_001D4D14());
    Octaword_fromText(&pair, name);
    ExploadeEntityParams *params = func_001D4CD0(table, &pair);
    self->wallsStopIt = true;
    self->time = 0;
    self->params = params;
    self->radius = self->startRadius;
    pair = (const Pair &)params->startEffect;
    self->minCosine = params->minCosine;
    self->duration = params->duration;
    (u128 &)self->location = position;
    self->startRadius = params->startRadius;
    self->endRadius = params->endRadius;
    (u128 &)self->direction = direction;
    Handle result;
    func_00238C80(&result, position, &pair, direction, params->scale);
    pair = (const Pair &)self->params->startSound;
    func_00238D48((u128)self->location, &pair);
}
}
