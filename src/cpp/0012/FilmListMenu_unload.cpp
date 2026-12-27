#include "common.h"

struct Display;


struct Picture;
struct Window;

/* Display slots of the film menu; -1 marks a free slot. */
struct FilmMenu {
    Picture *frame;
    u8 pad4[4];
    Picture *rows[7];
    s16 titles[7];
    s16 stages[7];
    s32 mode;
    s32 layer;
    s32 cursor;
    s32 top;
    s16 comment;
    s16 apes[4];
    s16 place;
    Window *window;
};

extern "C" {
void *_Znwj(u32);
void _ZdlPv(void *);
void WindowManager_construct(Display *);
/* matching device: the first argument is a pointer; the definition declares it u32. */
void WindowManager_close(Display *, s32);
void Layout_clear(Picture *);
void MenuPointer_unload(Window *);
void MenuPointer_destruct(Window *);
extern Display *windowManager;
}

static inline Display *display()
{
    if (!windowManager) {
        Display *made = (Display *)_Znwj(0x1000);
        WindowManager_construct(made);
        windowManager = made;
    }
    return windowManager;
}

static inline void Release(Display *panel, s16 &slot)
{
    if (slot != -1) {
        WindowManager_close(panel, slot);
        slot = -1;
    }
}

static inline void Delete(Picture *&p)
{
    Layout_clear(p);
    Picture *old = p;
    if (old) {
        Layout_clear(old);
        _ZdlPv(old);
    }
}

static inline void ReleaseText(FilmMenu *self, Display *panel)
{
    Release(panel, self->comment);
    Release(panel, self->apes[0]);
    Release(panel, self->apes[1]);
    Release(panel, self->apes[2]);
    Release(panel, self->apes[3]);
    Release(panel, self->place);
}

/* Removes the pictures, texts and pointer of the film list when the player leaves it. */
extern "C" void FilmListMenu_unload(FilmMenu *self)
{
    Display *panel = display();
    for (s32 i = 0; i < 7; i++) {
        Delete(*(Picture **)((i << 2) + (u32)self->rows));
        Release(panel, self->titles[i]);
        Release(panel, self->stages[i]);
    }
    ReleaseText(self, panel);
    Delete(self->frame);
    MenuPointer_unload(self->window);
    Window *window = self->window;
    if (window) {
        MenuPointer_destruct(window);
        _ZdlPv(window);
    }
}
