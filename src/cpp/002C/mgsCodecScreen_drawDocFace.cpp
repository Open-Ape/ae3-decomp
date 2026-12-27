#include "common.h"

struct Group;

struct Track {
    s32 id;
    s32 max;
    s32 frame;
};

struct Info {
    u8 pad[0x30];
    bool on;
};

struct Obj {
    u8 pad[0x244];
    s32 id2;
    u8 pad248[4];
    s32 frame2;
    u8 pad250[4];
    Track t;
    u8 pad260[0x28];
    Group *group;
    u8 pad28C[0x38];
    Info *info;
};

extern "C" {
void Layout_setPictureFrame(Group *, s32, f32) throw();
void Layout_setFlags(Group *, s32) throw();
}

/* Shows the picture of the "doc", probably the professor, in the first call; after the tag "docface" in the text the
 * face changes over five frames. */
extern "C" void mgsCodecScreen_drawDocFace(Obj *o)
{
    Layout_setPictureFrame(o->group, o->t.id, (f32)o->t.frame);
    if (++o->t.frame > o->t.max)
        o->t.frame = 0;
    if (o->info != 0 && o->info->on) {
        s32 last = 5;
        Layout_setPictureFrame(o->group, o->id2, (f32)o->frame2);
        if (++o->frame2 > last)
            o->frame2 = last;
    }
    Layout_setFlags(o->group, 8);
}
