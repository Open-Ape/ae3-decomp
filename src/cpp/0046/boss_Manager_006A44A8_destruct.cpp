#include "common.h"

extern "C" char boss_Manager_006A44A8_vtable[];
extern "C" s32 func_004623A0(void *) throw();
extern "C" s32 boss_Manager_destruct_base(void *);

struct M { u8 pad[4]; ~M() { func_004623A0(this); } };
struct B { u8 pad[0x68]; ~B() { boss_Manager_destruct_base(this); } };
struct boss_Manager_006A44A8 : B { M m; ~boss_Manager_006A44A8() { *(void **)this = boss_Manager_006A44A8_vtable; } };

extern "C" void boss_Manager_006A44A8_destruct(boss_Manager_006A44A8 *self) {
    self->~boss_Manager_006A44A8();
}
