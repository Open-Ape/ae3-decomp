#include "common.h"

/* Layouts are inferred from the constructor's stores. The pointer and integer types matter: they
 * decide which loads and stores the compiler may reorder. */
struct State { void *handler, *adjustment; };
struct Params { s32 value[4]; s32 last; };
struct Head { s32 value[4]; };
struct Owner {
    u8 pad0[4];
    void *key;
    u8 pad8[0xA8];
    u128 previous, position;
};
struct Part { void *vtable; u8 pad4[8]; void *action; };
struct Action {
    void *vtable;
    u8 pad4[0xC];
    u128 base;
    void *key;
    s32 unk24;
    u8 unk28, unk29, unk2A;
    Owner *owner;
    State state;
    Head head;
    s32 last;
    u8 pad4C[0xC];
    s32 unk58, unk5C, unk60, unk64, unk68, unk6C;
    u128 offset;
    u8 pad80[4];
    void *id;
    u8 pad88[4];
    s32 unk8C;
    Part part;
};

extern "C" {
extern char D_006B1FA8[], D_006B1FC8[];
extern const u128 D_0070A9C0;
extern const State D_0070A9D0;
void func_0032143C(Part *, s32);
}

/* Constructs the action, attaches its part and moves the owner to the start position. */
extern "C" void func_00585BA4(Action *self, Owner *owner, const Params *params, u128 position, u128 offset, void *id)
{
    void *key = owner->key;
    u128 base = D_0070A9C0;
    self->unk28 = 0;
    self->unk29 = 0;
    self->unk2A = 0;
    void *handler = D_0070A9D0.handler;
    void *adjustment = D_0070A9D0.adjustment;
    self->key = key;
    self->base = base;
    self->vtable = D_006B1FA8;
    self->owner = owner;
    self->state.handler = handler;
    self->state.adjustment = adjustment;
    self->head = *(const Head *)params->value;
    s32 last = params->last;
    self->offset = offset;
    self->id = id;
    self->last = last;
    self->unk24 = 0;
    self->unk58 = 0;
    self->unk5C = 0;
    self->unk60 = 0;
    self->unk64 = 0;
    self->unk68 = 0;
    self->unk6C = 0;
    self->unk8C = 0;
    func_0032143C(&self->part, 0x65);
    Owner *parent = self->owner;
    parent->previous = position;
    parent->position = position;
    self->part.action = self;
    self->part.vtable = D_006B1FC8;
}
