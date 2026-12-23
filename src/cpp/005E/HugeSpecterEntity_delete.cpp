// HugeSpecterEntity_delete: deleting destructor of the class whose vtable is at 0x006B5290 (the non-deleting copy is
// HugeSpecterEntity_destruct).
#include "game/entity/HugeSpecterEntity.h"

extern "C" {
void func_00378B88(void *) throw();
void func_005DFCE0(s32, s32, s32) throw();
void func_0037D6B8(void *) throw();
void func_005DFD50(s32, s32) throw();
}

struct Item {
    ~Item() throw() { func_00378B88(this); }
};

HugeSpecterEntity::~HugeSpecterEntity() throw()
{
    delete (Item *)turnStates;
    delete (Item *)states;
    func_005DFCE0((s32)models, (s32)modelsEnd, 0);
    func_0037D6B8(messages);
    func_005DFD50((s32)models, modelsLimit - models);
}
