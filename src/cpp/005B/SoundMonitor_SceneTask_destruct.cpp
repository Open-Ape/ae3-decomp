#include "common.h"

extern "C" char SoundMonitor_SceneTask_vtable[];
extern "C" s32 StateStack_destruct(void *) throw();
extern "C" s32 CTask_destruct_base(void *);

struct M { u8 pad[4]; ~M() { StateStack_destruct(this); } };
struct B { u8 pad[0x18]; ~B() { CTask_destruct_base(this); } };
struct C : B { M m; ~C() { *(void **)this = SoundMonitor_SceneTask_vtable; } };

/* Destroys the debug task for scenes with its stack of states. */
extern "C" void SoundMonitor_SceneTask_destruct(C *self) {
    self->~C();
}
