// InfraredRaysEntity_delete: deleting destructor of the class whose vtable is at 0x006B5580 (the non-deleting copy is
// InfraredRaysEntity_destruct).
#include "game/entity/InfraredRaysEntity.h"

extern "C" {
void func_005DFCE0(s32, s32, s32) throw();
void func_00525358(s32, s32, s32) throw();
void func_0037D6B8(void *) throw();
void func_005E3884(void *) throw();
void func_0052549C(s32, s32) throw();
void func_005DFD50(s32, s32) throw();
}

InfraredRaysEntity::~InfraredRaysEntity() throw()
{
    func_005DFCE0((s32)models, (s32)modelsEnd, 0);
    func_00525358((s32)parts, (s32)partsEnd, 0);
    func_0037D6B8(messages);
    func_005E3884(&trigger);
    func_0052549C((s32)parts, partsLimit - parts);
    func_005DFD50((s32)models, modelsLimit - models);
}
