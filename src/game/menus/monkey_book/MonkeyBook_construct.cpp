/* A part of src/game/menus/monkey_book.cpp that matches only with another option of the compiler (see build.flags). */
#include "game/menus/monkey_book.h"

static const u32 BLACK = 0x80000000;    /* the color of the preview before there is a monkey */

extern "C" {
extern const void *MonkeyBook_vtable[], *BookPreviewView_vtable[];

/* Makes an empty book. The first draw or update loads it (MonkeyBook_open). */
void MonkeyBook_construct(MonkeyBook *self) throw()
{
    *(const void ***)self = MonkeyBook_vtable;
    self->preview.texture = -1;
    self->wasActive = false;
    self->preview.view.vtable = BookPreviewView_vtable;
    /* matching device: writes wasActive before the pointer. */
    asm("" : "+m"(self->wasActive));
    self->preview.view.preview = &self->preview;
    self->isActive = false;
    self->preview.color = BLACK;
    self->unknown_08 = 0;
    self->isOpen = false;
    self->preview.isOpen = false;
    self->preview.buffer = 0;
    MonkeyPage_construct(&self->page, &self->preview);
    MonkeyList_construct(&self->list, &self->page, &self->preview);
    StageChooser_construct(&self->stages, &self->list);
}

}
