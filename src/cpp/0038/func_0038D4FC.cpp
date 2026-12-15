#include "common.h"

struct UiSprite {
    virtual ~UiSprite();
    u32 flags;
};

struct UiSlot {
    UiSprite *sprite;
    u8 rest[20];
};

struct UiGroup {
    struct Layout { u32 magic; u8 count; } *layout;
    u8 *data;
    UiSlot *slots;
};

extern "C" void func_0038D4FC(UiGroup *group)
{
    if (group->data) {
        for (s32 i = 0; i < group->layout->count; i++) {
            UiSprite *sprite = group->slots[i].sprite;
            sprite->flags &= ~7;
            delete sprite;
            group->slots[i].sprite = 0;
        }
        delete[] group->data;
        group->data = 0;
    }
    if (group->slots) {
        delete[] group->slots;
        group->slots = 0;
    }
}
