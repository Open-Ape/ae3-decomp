/*
 * GameLayoutSet_getSprite: a part of src/game/screen/layout_set.cpp that stays a file of its own.
 * matching device: it needs -fno-schedule-insns, which leaves the loads where they are written.
 */
#include "game/screen/layout_set.h"

extern "C" {
s32 Layout_findPictureOrFirst(Layout *self, const char *picture);           /* the number of a picture; 0 if there is none of that name */
void *Layout_getSprite(Layout *self, s32 picture);                 /* its sprite */
}

/* The values of one slot, as in layout_set.cpp. */
struct LayoutSlot {
    Layout *layout;
    u8 pad004[0x180 - 0x004];
    s32 picture;                    /* 0x180 */
};

/* The sprite of a picture, so that the menu can change it itself; 0 if the slot is free. */
extern "C" void *GameLayoutSet_getSprite(LayoutSet *self, s32 slot, const char *picture)
{
    LayoutSlots *slots = &self->slots;
    LayoutSlot *entry = (LayoutSlot *)(slot * 4 + (u32)slots);
    void *sprite = 0;

    if (entry->layout != 0) {
        s32 number = entry->picture;
        /* matching device: the number goes into its register before the layout is read again. */
        register s32 wanted asm("a1") = number;
        Layout *layout = entry->layout;
        if (number == WHOLE_LAYOUT) {
            wanted = 0;
            if (picture != 0) {
                s32 found = Layout_findPictureOrFirst(layout, picture);
                layout = entry->layout;
                asm("" : "+r"(layout));
                wanted = found;
            }
        }
        sprite = Layout_getSprite(layout, wanted);
    }
    return sprite;
}
