/*
 * GameLayoutSet_takePicture: a part of src/game/screen/layout_set.cpp that stays a file of its own.
 * matching device: its number 1.0 would be the last constant of that file, and the zeros behind it count as a difference.
 */
#include "game/screen/layout_set.h"

extern "C" {
void Layout_clearFlags(Layout *self, s32 flags);                    /* takes away bits of all pictures (PictureFlag) */
s32 Layout_findPictureOrFirst(Layout *self, const char *picture);           /* the number of a picture; 0 if there is none of that name */

void GameLayoutSet_takePicture(LayoutSet *self, s32 slot, s32 ownerSlot, const char *picture)
{
    LayoutSlots *slots = &self->slots;
    if (slots->layouts[ownerSlot]) {
        if (slots->layouts[slot] && slots->pictures[slot] == WHOLE_LAYOUT)
            GameLayoutSet_remove(self, slot);
        slots->layouts[slot] = slots->layouts[ownerSlot];
        Layout_clearFlags(slots->layouts[slot], PICTURE_SHOWN);
        slots->modes[slot] = LAYOUT_STILL;
        slots->tracks[slot] = TRACK_PLACE | TRACK_TEXTURE | TRACK_SIZE | TRACK_OPACITY;
        slots->pictures[slot] = Layout_findPictureOrFirst(slots->layouts[slot], picture);
        slots->steps[slot] = 1.0f;
        slots->ends[slot] = slots->layouts[slot]->file->length - 1.0f;
        slots->starts[slot] = 0;
        slots->times[slot] = 0;
        slots->offsetX[slot] = 0;
        slots->offsetY[slot] = 0;
    }
}

}
