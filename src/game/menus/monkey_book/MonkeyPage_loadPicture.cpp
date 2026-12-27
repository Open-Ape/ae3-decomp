/* A part of src/game/menus/monkey_book.cpp that matches only with another option of the compiler (see build.flags). */
#include "game/menus/monkey_book.h"

extern "C" {
s32 ipicture_readSize(void *picture, s32 *width, s32 *height);
s32 Ipicture_startDecoding(BookImage *, void *picture);  /* begins to unpack the picture, returns whether it could */

/*
 * Begins to unpack a picture of a stage into the image that is not shown. MonkeyPage_draw changes to it when it is ready. Does
 * nothing while another picture is on its way.
 */
s32 MonkeyPage_loadPicture(MonkeyPage *self, void *picture)
{
    s32 width, height;
    s32 result = 0;
    if (self->shownImage == self->nextImage) {
        if (ipicture_readSize(picture, &width, &height) == 1) {
            s32 other = self->shownImage ^ 1;
            self->nextImage = other;
            result = Ipicture_startDecoding(&self->images[other], picture);
        } else {
            result = 0;
        }
    }
    return result;
}
}
