#include "common.h"

extern "C" char VBrokenState_vtable[];
extern "C" s32 func_00378D08(void *) throw();
extern "C" s32 func_00378190(void *);

struct M { u8 pad[4]; ~M() { func_00378D08(this); } };
struct B { u8 pad[0x48]; ~B() { func_00378190(this); } };
struct VBrokenState : B { M m; ~VBrokenState() { *(void **)this = VBrokenState_vtable; } };

extern "C" void VBrokenState_destruct(VBrokenState *self) {
    self->~VBrokenState();
}
