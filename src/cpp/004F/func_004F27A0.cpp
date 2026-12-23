#include "common.h"

struct Name {
    s64 text[4] __attribute__((aligned(16)));
    inline Name(const char *s);
};

/* Playback settings. */
struct Game {
    s32 mode;
    u8 pad[0x10];
    f32 rate;
};

struct Demo {
    s32 owner, index;
    char path[0x40];
    s32 frame;
};

/* One value for each of the six demos. */
struct Table {
    s32 v[6];
};

extern "C" {
extern Game D_00649910;
extern const char *D_006AE890[];
extern void *D_00649674;
extern bool D_006354E0, D_006354E1, D_006354F6;
extern const Table D_006E9A70, D_006E9AB0;
extern const char D_006E9AC8[], D_006E9AE8[], D_006E9B00[];
int snprintf(char *, u32, const char *, ...);
void Octaword_fromText(Name *, const char *);
void func_002707C8();
void func_002376B0();
void func_00363A68();
void func_00363AA0();
void *func_002716BC();
/* matching device: the matched definition declares the name address as s32. */
void func_00371424(void *, const Name &, s32);
void func_00255284(void *, const Name &, u8);
void func_00203154(s32);
void func_0036F584();
void func_00359CE4();
}

inline Name::Name(const char *s) { Octaword_fromText(this, s); }

static inline void set(void *flags, const Name &name, s32 value)
{
    /* matching device: set up the table and the value before passing the name. */
    register void *to asm("a0") = flags;
    register s32 on asm("a2") = value;
    asm("" : "+r"(to), "+r"(on) : : "a1");
    func_00371424(to, name, on);
}

/* Starts a recorded demo: opens its recording, sets the stage flags and loads the stage.
   Names are inferred from the strings and the field accesses. */
extern "C" void func_004F27A0(Demo *self, s32 owner, s32 index)
{
    self->owner = owner;
    self->index = index;
    self->frame = 0;
    snprintf(self->path, sizeof(self->path), D_006E9AC8, index + 1);
    func_002707C8();
    func_002376B0();
    D_00649910.rate = 100.0f;
    if (index < 3) {
        D_00649910.mode = 0;
        func_00363A68();
    } else {
        D_00649910.mode = 1;
        func_00363AA0();
    }
    void *flags = func_002716BC();
    set(flags, Name(D_006E9AE8), 1);
    {
        Name name(D_006E9B00);
        Table t = D_006E9A70;
        func_00371424(flags, name, t.v[self->index]);
    }
    func_00255284(D_00649674, Name(D_006AE890[self->index]), 0);
    {
        Table t = D_006E9AB0;
        func_00203154(t.v[self->index]);
    }
    D_006354F6 = true;
    D_006354E0 = true;
    D_006354E1 = false;
    func_0036F584();
    func_00359CE4();
}
