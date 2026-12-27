/* A part of the gallery (../gallery.cpp). matching device: this function needs -fno-cse-follow-jumps, because the two directions
 * of the search calculate the same values twice. */
#include "game/menus/gallery_internal.h"

/* The next thing (direction 1) or the one before (-1) that the player has. It stops at the end of the group; index itself is the
 * result if there is none. */
s32 galleryItems_findNext(s32 firstItem, s32 count, s32 index, s32 direction)
{
    const PlayerStatus *status = &playerStatus;
    s32 item;

    if (direction > 0) {
        /* matching device: the register. */
        register s32 i asm("t6");
        for (i = 1; i < count; i++) {
            item = (index + i) % count;
            if (item == 0)
                break;
            if (movedBy(status, firstItem + item)->collected[0])
                return item;
        }
    } else {
        s32 last = count - 1;
        for (s32 i = last; i > 0; i--) {
            item = (index + i) % count;
            if (item == last)
                goto notFound;
            if (movedBy(status, firstItem + item)->collected[0])
                return item;
        }
        return index;
    }
notFound:
    /* matching device: keep this end apart from the one above. */
    __asm__ volatile("" ::: "memory");
    return index;
}
