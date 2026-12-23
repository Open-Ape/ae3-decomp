#include "common.h"

extern "C" char boss_Explosion_vtable[];
extern "C" s32 func_0010CE28(void *) throw();
extern "C" s32 boss_bossBase_destruct_base(void *);

struct M { u8 pad[4]; ~M() { func_0010CE28(this); } };
struct B { u8 pad[0x160]; ~B() { boss_bossBase_destruct_base(this); } };
struct boss_Explosion : B { M m; ~boss_Explosion() { *(void **)this = boss_Explosion_vtable; } };

extern "C" void boss_Explosion_destruct(boss_Explosion *self) {
    self->~boss_Explosion();
}
