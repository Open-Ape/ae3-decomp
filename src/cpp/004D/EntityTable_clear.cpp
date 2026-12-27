#include "common.h"
#include "game/objects/EntityTable.h"

extern "C" void Entity_kill(void *);

struct Obj_004DD1EC {
    virtual ~Obj_004DD1EC();
    u8 pad4[0x48];
    u32 state;
    bool IsIdle() { return state < 2; }
};

extern "C" void EntityTable_clear(EntityTable *self)
{
    Obj_004DD1EC **p = (Obj_004DD1EC **)self->entries;
    Obj_004DD1EC **end = (Obj_004DD1EC **)self->entries + 256;

    for (; p != end; p++) {
        if (*p != 0) {
            if ((*p)->IsIdle()) {
                Entity_kill(*p);
            }
            delete *p;
            *p = 0;
        }
    }
}
