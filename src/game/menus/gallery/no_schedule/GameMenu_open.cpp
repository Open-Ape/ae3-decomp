/* A part of the gallery (../../gallery.cpp). matching device: this function needs -fno-schedule-insns for the order of its
 * instructions. */
#include "game/menus/gallery_internal.h"

/* The three games can be chosen if the player has bought them. Without any of them a second message says so, and the menu closes
 * after it. */
void GameMenu_open(GameMenu *self)
{
    /* matching device: the register. */
    register u8 isOwned asm("t4");

    GalleryMenu_loadLayouts(self, GalleryMenu::UI_STATION_GALLERY);
    if (!isDemo()) {
        self->addCameras();
        self->available = 0;
        const PlayerStatus *status = &playerStatus;
        s32 i = 0;
        do {
            isOwned = movedBy(status, itemOf(self->entries, i).firstItem)->collected[0];
            GameMenu *place = movedBy(self, i);
            if (isOwned)
                self->available++;
            i++;
            *(u8 *)&place->isAvailable[0] = isOwned;
        } while (i < 3);
        GalleryMenu_chooseFirst(self);
    }
    if (isDemo()) {
        StationCommentSlot_add(&self->message, "area", "not_use01");
        return;
    }
    MessageHolder *message = &self->message;
    StationCommentSlot_startIfNew(message, "approach_game");
    if (self->available == 0)
        StationCommentSlot_add(message, "area", "c_u07");
}
