#include "common.h"
#include "m2c_ee_packed.h"

/* Layouts inferred from the constructor's stores and calls. Field names are guesses. */
struct Name { s128 key[2]; };
struct Clip { s128 data[3]; };
struct VectorTrack {
    f32 time, duration;
    s32 curve, pad;
    s128 value, start, end;
};
struct ScalarTrack {
    f32 time, duration;
    s32 curve;
    f32 value, start, end;
};
struct Position {
    VectorTrack path;
    ScalarTrack height;
    u32 pad[2];
};
/* The side keeps its own type, so its store is independent of the integer fields. */
enum Side { LEFT, RIGHT };
struct Part { u8 pad[0x40]; s32 enabled; };
struct Node { u8 pad[0x140]; Part *part; };
struct Skeleton { u8 pad[8]; void *root; };
struct Pose { u8 pad[4]; Skeleton *skeleton; };
struct Figure { u8 pad0[4]; Pose *pose; u8 pad8[0x68]; };
struct Ninja {
    const char *table;
    u8 pad04[0x2C];
    s128 origin;
    u8 pad40[0x18];
    void *owner;
    Figure *figure;
    Position position;
    u8 padC0[0x270];
    void *items[2];
    u8 pad338[8];
    void *tracks[2];
    u8 pad348[0xC];
    Side side;
    s32 index;
    f32 clock;
    s32 delay, period;
    s64 serial;
    s32 state;
    f32 ground;
    bool hit;
    u8 pad379[0x27];
    s32 count;
    u8 pad3A4[0xC];
};

extern "C" {
extern f32 D_00635484;
extern const char D_006B28B8[], D_0070D158[], D_0070D160[], D_0070CF28[], D_0070D170[];
Name func_0035AB88(const char *);
Name func_00350D00(s32, const char *);
void func_0020AE70(Ninja *, const char *, s32, const Name *, s32);
void func_0033BFB8(Figure *, const Name &, const Name &, s32);
void func_003554D4(Position *);
void func_0031C628(void **, u32);
void func_003529DC(void **, u32);
f32 func_0044C3A8(s128);
s32 func_00350FA8(Clip *, const char *);
void *func_0031B15C(void *);
Node *func_0031AF8C(void *, Clip *, s32, f32);
void *_Znwj(u32);
}

static inline s128 SetY(s128 v, f32 y)
{
    s128 low;
    /* matching device: insert the new Y before restoring the upper pair. */
    __asm__("pextlw %0,%1,%2" : "=r"(low) : "r"(y), "r"(v));
    return m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), low);
}

extern "C" void func_00593268(Ninja *self, void *owner, s32 index, s128 position, bool right)
{
    {
        Name name = func_0035AB88(D_0070D158);
        func_0020AE70(self, D_0070D160, sizeof(Ninja), &name, 2);
    }
    self->table = D_006B28B8;
    self->owner = owner;
    Figure *figure = (Figure *)_Znwj(sizeof(Figure));
    func_0033BFB8(figure, func_00350D00(3, D_0070D158), func_0035AB88(D_0070CF28), 2);
    self->figure = figure;
    func_003554D4(&self->position);
    func_0031C628(self->items, 2);
    func_003529DC(self->tracks, 2);
    self->index = index;
    self->state = 3;
    self->serial = 0;
    self->ground = 0.0f;
    self->hit = false;
    self->count = 0;
    self->origin = position;
    s128 flat = SetY(position, 0.0f);
    self->position.path.start = self->position.path.end = self->position.path.value = flat;
    self->position.path.time = self->position.path.duration = 0.0f;
    f32 y = func_0044C3A8(position);
    self->position.height.start = self->position.height.end = self->position.height.value = y;
    self->position.height.time = self->position.height.duration = 0.0f;
    Clip clip;
    func_00350FA8(&clip, D_0070D170);
    func_0031AF8C(func_0031B15C(self->figure->pose->skeleton->root), &clip, 5, 1.0f)->part->enabled = 1;
    self->side = right ? RIGHT : LEFT;
    self->clock = 0.0f;
    self->delay = (s32)((index * 0.166667f + 0.24f) * D_00635484);
    self->period = (s32)(D_00635484 * 0.5f);
}
