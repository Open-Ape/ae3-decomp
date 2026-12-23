// Resets a tracking state: clears its names, vectors and flags, stores the default name at 0x1A0 and sets the
// default timings.
#include "common.h"

/* matching device: a name word is written through a union with its characters, so its clears stay ordered against the
   float store at 0x244. */
union NameWord {
    char text[16];
    s128 q;
};
struct Name {
    NameWord lo, hi;
    Name() { lo.q = 0; hi.q = 0; }
};
/* The same two words, copied and cleared as plain quadwords. */
struct NameCopy {
    s128 lo, hi;
    void clear() { lo = 0; hi = 0; }
    void operator=(const Name &name)
    {
        lo = *(const s128 *)&name.lo;
        hi = *(const s128 *)&name.hi;
    }
};
struct Pair {
    s128 a, b;
    void clear() { a = 0; b = 0; }
};

struct State {
    NameWord name[2];
    u8 pad20[0x60];
    Pair f80;
    u8 padA0[0x20];
    Pair fC0, fE0;
    u8 pad100[0xA0];
    NameCopy f1A0;
    u8 pad1C0[0x20];
    Pair f1E0, f200;
    NameCopy f220;
    s32 f240;
    f32 f244;
    bool f248, f249, f24A, f24B;
    s32 f24C;
    f32 f250;
    u8 pad254[0xC];
    Pair f260, f280, f2A0;
    bool f2C0;
    u8 pad2C1[0xF];
    Pair f2D0, f2F0;
    f32 f310;
    u8 pad314[0xC];
    Pair f320, f340;
};

extern "C" {
extern const char D_006B8DE8[];
/* matching device: the name builder is declared with its result pointer as the first argument. */
void Octaword_fromText(Name *, const char *);

void func_00443378(State *self)
{
    self->f249 = false;
    self->f24C = 6;
    self->name[0].q = 0;
    self->name[1].q = 0;
    self->f244 = 6.0f;
    Name key;
    self->f220.clear();
    Octaword_fromText(&key, D_006B8DE8);
    self->f248 = false;
    self->f1A0 = key;
    self->f1E0.clear();
    self->f240 = 5;
    self->f200.clear();
    self->f80.clear();
    self->f2A0.a = 0;
    self->f250 = 0.2f;
    self->f2A0.b = 0;
    self->f280.a = 0;
    self->f310 = 3.0f;
    self->f280.b = 0;
    self->f260.clear();
    self->fE0.clear();
    self->fC0.clear();
    self->f2F0.clear();
    self->f2D0.clear();
    self->f24A = false;
    self->f24B = false;
    self->f2C0 = false;
    self->f320.clear();
    self->f340.clear();
}
}
