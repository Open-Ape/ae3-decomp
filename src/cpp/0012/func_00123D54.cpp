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
void func_0038ADB4(Display *);
/* matching device: the first argument is a pointer; the definition declares it u32. */
void func_0038B048(Display *, s32);
void func_0038D4FC(Picture *);
void func_0038C3E8(Window *);
void func_0038C18C(Window *);
extern Display *D_006A5B08;
}

static inline Display *display()
{
    if (!D_006A5B08) {
        Display *made = (Display *)_Znwj(0x1000);
        func_0038ADB4(made);
        D_006A5B08 = made;
    }
    return D_006A5B08;
}

static inline void Release(Display *panel, s16 &slot)
{
    if (slot != -1) {
        func_0038B048(panel, slot);
        slot = -1;
    }
}

static inline void Delete(Picture *&p)
{
    func_0038D4FC(p);
    Picture *old = p;
    if (old) {
        func_0038D4FC(old);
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

extern "C" void func_00123D54(FilmMenu *self)
{
    Display *panel = display();
    for (s32 i = 0; i < 7; i++) {
        Delete(*(Picture **)((i << 2) + (u32)self->rows));
        Release(panel, self->titles[i]);
        Release(panel, self->stages[i]);
    }
    ReleaseText(self, panel);
    Delete(self->frame);
    func_0038C3E8(self->window);
    Window *window = self->window;
    if (window) {
        func_0038C18C(window);
        _ZdlPv(window);
    }
}
