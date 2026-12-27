#include "common.h"

extern "C" char VBrokenState_vtable[];
extern "C" s32 EntityOwnedEffectList_destruct(void *) throw();
extern "C" s32 EntityState_destruct_base(void *);

struct M { u8 pad[4]; ~M() { EntityOwnedEffectList_destruct(this); } };
struct B { u8 pad[0x48]; ~B() { EntityState_destruct_base(this); } };
struct VBrokenState : B { M m; ~VBrokenState() { *(void **)this = VBrokenState_vtable; } };

extern "C" void VBrokenState_destruct(VBrokenState *self) {
    self->~VBrokenState();
}
