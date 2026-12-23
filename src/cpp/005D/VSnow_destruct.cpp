#include "common.h"

extern "C" char VSnow_vtable[];
extern "C" s32 func_00378D08(void *) throw();
extern "C" s32 func_00378190(void *);

struct M { u8 pad[4]; ~M() { func_00378D08(this); } };
struct B { u8 pad[0x44]; ~B() { func_00378190(this); } };
struct VSnow : B { M m; ~VSnow() { *(void **)this = VSnow_vtable; } };

extern "C" void VSnow_destruct(VSnow *self) {
    self->~VSnow();
}
