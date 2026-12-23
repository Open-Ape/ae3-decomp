// HeroSwitchEntity_delete: deleting destructor of the class whose vtable is at 0x006B5240 (the non-deleting copy is
// HeroSwitchEntity_destruct).
#include "game/entity/HeroSwitchEntity.h"

extern "C" {
void func_005DFCE0(s32, s32, s32) throw();
void func_00525358(s32, s32, s32) throw();
void func_005DF1FC(void *) throw();
void func_0037D6B8(void *) throw();
void func_0052549C(s32, s32) throw();
void func_005DFD50(s32, s32) throw();
}

HeroSwitchEntity::~HeroSwitchEntity() throw()
{
    func_005DFCE0((s32)models, (s32)modelsEnd, 0);
    func_00525358((s32)values, (s32)valuesEnd, 0);
    func_005DF1FC(&trigger);
    func_0037D6B8(messages);
    func_0052549C((s32)values, valuesLimit - values);
    func_005DFD50((s32)models, modelsLimit - models);
}
