#include "common.h"

extern "C" char boss_bossBase_006A54E8_vtable[];
extern "C" s32 func_0023F9A0(void *) throw();
extern "C" s32 boss_bossBase_destruct_base(void *);

struct M { u8 pad[4]; ~M() { func_0023F9A0(this); } };
struct B { u8 pad[0x198]; ~B() { boss_bossBase_destruct_base(this); } };
struct boss_bossBase_006A54E8 : B { M m; ~boss_bossBase_006A54E8() { *(void **)this = boss_bossBase_006A54E8_vtable; } };

extern "C" void boss_bossBase_006A54E8_destruct(boss_bossBase_006A54E8 *self) {
    self->~boss_bossBase_006A54E8();
}
