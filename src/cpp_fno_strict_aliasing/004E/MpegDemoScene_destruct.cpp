/* matching device: -fno-strict-aliasing orders the guard and member stores */
#include "mpeg2_stream.h"

struct Child { virtual ~Child(); };
struct Obj {
    void *vt;
    u8 pad[0x34];
    u8 group[0x68];
    u8 member[0x7C];
    Child *first, *second;
};
extern "C" {
extern char MpegDemoScene_vtable[], Scene_vtable[];
void mpegDemo_destroyMovie();
void screen_setFlickerFilter(u8);
void TextMessage_destruct(void *);
void NamedLayout_free(void *);
void Mpeg2Stream_close(Mpeg2Stream *);
void Layout_clear(void *);
}

/* Closes the film and its subtitles or credits and switches the flicker filter of the picture on again. */
extern "C" void MpegDemoScene_destruct(Obj *self)
{
    void *group = self->group;
    self->vt = MpegDemoScene_vtable;
    Mpeg2Stream_close(&getMovie<mpegDemo_destroyMovie>());
    delete self->first;
    delete self->second;
    screen_setFlickerFilter(1);
    TextMessage_destruct(self->member);
    NamedLayout_free(group);
    Layout_clear(group);
    self->vt = Scene_vtable;
}
