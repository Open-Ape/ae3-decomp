#include "common.h"
#include "game/objects/EntityTable.h"

s32 screen_isPictureDropped();
void EntityTable_draw(s32 arg0);

void EntityTable_onDraw(EntityTable *self) {
    if (screen_isPictureDropped() != 0) {
        return;
    }
    EntityTable_draw(self->unknown_4);
}
