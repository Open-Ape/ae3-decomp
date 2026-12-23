#include "common.h"

extern "C" char boss_StreamManagerGA2_vtable[];
extern "C" s32 func_0010B334(void *) throw();
extern "C" s32 boss_bossBase_destruct_base(void *);

struct M { u8 pad[4]; ~M() { func_0010B334(this); } };
struct B { u8 pad[0x12c]; ~B() { boss_bossBase_destruct_base(this); } };
struct boss_StreamManagerGA2 : B { M m; ~boss_StreamManagerGA2() { *(void **)this = boss_StreamManagerGA2_vtable; } };

extern "C" void boss_StreamManagerGA2_destruct(boss_StreamManagerGA2 *self) {
    self->~boss_StreamManagerGA2();
}
