#include "common.h"

extern "C" char VSnow_vtable[];
extern "C" s32 EntityOwnedEffectList_destruct(void *) throw();
extern "C" s32 EntityState_destruct_base(void *);

struct M { u8 pad[4]; ~M() { EntityOwnedEffectList_destruct(this); } };
struct B { u8 pad[0x44]; ~B() { EntityState_destruct_base(this); } };
struct VSnow : B { M m; ~VSnow() { *(void **)this = VSnow_vtable; } };

extern "C" void VSnow_destruct(VSnow *self) {
    self->~VSnow();
}
