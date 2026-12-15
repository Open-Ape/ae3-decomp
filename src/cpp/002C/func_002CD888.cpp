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
void func_0038F028(Group *, s32, f32) throw();
void func_0038D9CC(Group *, s32) throw();
}

extern "C" void func_002CD888(Obj *o)
{
    func_0038F028(o->group, o->t.id, (f32)o->t.frame);
    if (++o->t.frame > o->t.max)
        o->t.frame = 0;
    if (o->info != 0 && o->info->on) {
        s32 last = 5;
        func_0038F028(o->group, o->id2, (f32)o->frame2);
        if (++o->frame2 > last)
            o->frame2 = last;
    }
    func_0038D9CC(o->group, 8);
}
