/* The option screen of the two-player ape fist game: rounds, time and life, with a camera and a menu cursor. */
#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

/* Pack four lanes. Both pairs stay quadwords until the final pack. */
static inline s128 Vec4(f32 x, f32 y, f32 z, f32 w)
{
    u128 xy, zw;
    /* matching device: pack the two low words of the coordinate pair. */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    /* matching device: pack the last two scalar lanes before interleaving. */
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (s128)__builtin_mips5900_ppacw((v4si)zw, (v4si)xy);
}

/* matching device: one more call level. The compiler forgets known values every 1,000 instructions, so the size of one
   table entry decides where the tables load their values again. */
static inline s128 PackEntry(f32 x, f32 y, f32 z, f32 w)
{
    return Vec4(x, y, z, w);
}

/* One table entry. */
struct Vector {
    s128 v;
    Vector(f32 x, f32 y, f32 z, f32 w) : v(PackEntry(x, y, z, w)) {}
};

struct Step;

struct Name {
    /* matching device: the characters share storage with two quadwords, so a name copy may alias any other object. */
    union {
        char text[32];
        struct { s128 a, b; };
    };
    Name() {}
    Name(const Name &o) : a(o.a), b(o.b) {}
};
extern "C" {
s32 func_0037052C(s32);
/* matching device: the matched definition returns the object address as an integer. */
void *func_003704E8(s32);
void func_001F0268(void *);
}
/* A handle to one line of on-screen text. */
struct Label {
    s32 id;
    void *text() { return func_003704E8(id); }
    bool alive() { return (u8)func_0037052C(id); }
    void release()
    {
        if (alive())
            func_001F0268(func_003704E8(id));
    }
};

struct Pair {
    s32 a, b;
};

struct Pad {
    u8 pad[0x10];
};

struct Item {
    u8 pad[0x10];
    f32 x;
    f32 y;
};

/* Menu, cursor and sound layouts are inferred from the calls and field accesses. */
struct Slots {
    s32 group[32];
    s32 state[32];
    s32 flags[32];
    s32 index[32];
    f32 scale[32];
    f32 time[32];
    f32 loop[32];
    f32 end[32];
    s32 a[32];
    s32 b[32];
};

struct Menu {
    s32 f0;
    Slots slots;
    s32 f504;
};

struct List {
    u8 pad[0x20];
    s128 origin;
    u8 pad30[0x90 - 0x30];
};

struct Choice {
    u8 pad[0x1C];
};

struct Snd {
    u8 pad0[0x10];
    Name name;
    s32 handle;
    bool playing;
    f32 volume;
    u8 pad3C[0x44 - 0x3C];
    bool f44;
};

struct Obj {
    u8 pad0[0x238];
    Menu ui;
    s128 f740;
    s128 f750;
    Label monitor;
    u8 pad764[0x770 - 0x764];
    List list;
    u8 pad800[0x830 - 0x770 - sizeof(List)];
    Choice choices[3];
    Label items[3][3];
    Snd *bgm;
    s32 cancelled;
    /* matching device: bind the camera member to its split function name. */
    void Camera(Step *) __asm__("func_002FB9A8");
};
typedef void (Obj::*Handler)(Step *);

extern "C" {
extern Pad D_00699D38[];
u32 func_0025B1E0(Step *);
void func_0025B208(Step *, s32, s32);
void func_0025B284(Step *, s32);
void func_0025B2AC(Step *);
void func_0025B2E0(Step *);
void func_0025B844(Obj *);
void func_0025AB24(void *, f32, f32);
void func_00256DA4(Choice *, s32, s32, s32, s32);
void func_00256EE0(Choice *, s32, s32);
/* matching device: the matched definition types the menu as an integer. */
void *func_00256F00(void *);
s32 func_002570A0(Choice *, s32, s32, u8);
/* matching device: the matched definition names only its first argument; the callers pass a column and a row. */
void func_002574D0(List *, s32, s32);
s32 func_00257614(List *, s32, s32, u8);
void func_00257800(List *, s32, s32, s32, s32);
void func_002578F0(List *);
/* matching device: the matched definition types the two vectors as u128. */
void func_002579F8(List *, s32, s32, s128, s128, const char *, const char *, const Name &);
void func_00257B88(List *, s32, s128, f32);
void func_0026CD6C(f32);
void func_0026CCF0(f32);
s32 func_0026CC60(void);
void *func_002716BC(void);
bool func_00288498(s32, s32, s32);
/* matching device: the matched definition names only its first argument; the callers pass the group name too. */
s32 func_002885D8(s32, const char *);
void func_00288530(s32);
void func_0028E758(Menu *, s32, s32, const char *, const char *, const char *);
/* matching device: the matched definition types the menu as an integer. */
void func_0028EA44(Menu *);
/* matching device: the matched definition types the key as an integer. */
Item *func_0028EB48(Menu *, s32, const char *);
void func_0028ED00(Menu *);
void func_001E4BC4(void *, u32, f32, f32, f32, f32, f32);
void func_001E744C(void *, s32);
void func_001E7464(void *, s32);
u8 func_001E7470(void *);
void func_001E7484(void *, s32);
void func_001E7490(void *, s32);
/* matching device: the matched definition types the vector as v4si. */
void func_001E7510(void *, s128);
/* matching device: the matched definition types the vector as v4si. */
void func_001E7708(void *, s128);
/* matching device: the matched definition takes the name by value; it is passed by address either way. */
s32 func_001E8BE8(const char *, const char *, const Name &);
/* matching device: the matched definition returns the name by value; here the caller names its storage. */
void func_0035AB88(Name *, const char *) throw();
s32 func_00362178(const Name &);
s32 func_00362A4C(const char *, bool);
void func_00362C1C(s32);
s32 func_00362C94(s32);
s32 func_00362D14(s32, u8);
/* matching device: the matched definition types the handle as a pointer. */
void func_00362DA4(s32, f32);
/* matching device: the matched definition takes the key by pointer; it is passed by address either way. */
s32 func_003713F8(void *, const Name &);
/* matching device: the matched definition types the table and the key as integers. */
void func_00371424(void *, const Name &, s32);
void *func_0038AA78(Pad *, s32);
/* matching device: the matched definition types the name as an integer and the member pointer as a pair. */
void *func_0055520C(Obj *, const char *, Handler, s32);
}

/* Places on a screen of 512 x 448. The Japanese version places a text by pixels, the later versions by parts of the
   screen. The lines of the list go by parts of the screen in all versions, but only the Japanese one asks for its
   height. */
#ifdef VERSION_SCPS_15096
extern "C" {
extern s32 D_00649DC4; /* screen height */
void func_001E7614(void *, s128);
}
#define PLACE_TEXT(text, x, y) func_001E7614(text, Vec4(x, y, 1.0f, 1.0f))
#define LINE_PLACE(y) ((y) / D_00649DC4)
#else
extern "C" s32 D_006354CC; /* language */
#define PLACE_TEXT(text, x, y) func_001E7510(text, Vec4((x) * (1.0f / 512.0f), (y) * (1.0f / 448.0f), 1.0f, 1.0f))
#define LINE_PLACE(y) ((y) * (1.0f / 448.0f))
#endif

extern "C" void func_002FA5E0(Obj *self, Step *step)
{
    const char *values[3][3] = {
        { "apefist_round1", "apefist_round2", 0 },
        { "apefist_time1", "apefist_time2", "apefist_time3" },
        { "apefist_life1", "apefist_life2", "apefist_life3" },
    };
    /* The places of the values: one table in pixels in the Japanese version. The later versions have one for each of 15
       languages, in parts of the screen, and another for the size of the letters. */
#ifdef VERSION_SCPS_15096
    Vector positions[3][3] = {
        { Vector(208.0f, 220.0f, 0.0f, 0.0f), Vector(344.0f, 220.0f, 0.0f, 0.0f), Vector(0.0f, 0.0f, 0.0f, 0.0f) },
        { Vector(224.0f, 268.0f, 0.0f, 0.0f), Vector(296.0f, 268.0f, 0.0f, 0.0f), Vector(376.0f, 268.0f, 0.0f, 0.0f) },
        { Vector(224.0f, 316.0f, 0.0f, 0.0f), Vector(296.0f, 316.0f, 0.0f, 0.0f), Vector(368.0f, 316.0f, 0.0f, 0.0f) },
    };
#else
    Vector positions[15][3][3] = {
        { { Vector(0.40625f, 220.0f * (1.0f / 448.0f), 0.0f, 0.0f),
            Vector(0.671875f, 220.0f * (1.0f / 448.0f), 0.0f, 0.0f),
            Vector(0.0f, 0.0f, 0.0f, 0.0f) },
          { Vector(0.4375f, 268.0f * (1.0f / 448.0f), 0.0f, 0.0f),
            Vector(0.578125f, 268.0f * (1.0f / 448.0f), 0.0f, 0.0f),
            Vector(0.703125f, 268.0f * (1.0f / 448.0f), 0.0f, 0.0f) },
          { Vector(0.4375f, 316.0f * (1.0f / 448.0f), 0.0f, 0.0f),
            Vector(0.578125f, 316.0f * (1.0f / 448.0f), 0.0f, 0.0f),
            Vector(0.71875f, 316.0f * (1.0f / 448.0f), 0.0f, 0.0f) } },
        { { Vector(0.40625f, 220.0f * (1.0f / 448.0f), 0.0f, 0.0f),
            Vector(0.671875f, 220.0f * (1.0f / 448.0f), 0.0f, 0.0f),
            Vector(0.0f, 0.0f, 0.0f, 0.0f) },
          { Vector(0.4375f, 268.0f * (1.0f / 448.0f), 0.0f, 0.0f),
            Vector(0.578125f, 268.0f * (1.0f / 448.0f), 0.0f, 0.0f),
            Vector(0.703125f, 268.0f * (1.0f / 448.0f), 0.0f, 0.0f) },
          { Vector(0.4375f, 316.0f * (1.0f / 448.0f), 0.0f, 0.0f),
            Vector(0.578125f, 316.0f * (1.0f / 448.0f), 0.0f, 0.0f),
            Vector(0.71875f, 316.0f * (1.0f / 448.0f), 0.0f, 0.0f) } },
        { { Vector(0.40625f, 220.0f * (1.0f / 448.0f), 0.0f, 0.0f),
            Vector(0.671875f, 220.0f * (1.0f / 448.0f), 0.0f, 0.0f),
            Vector(0.0f, 0.0f, 0.0f, 0.0f) },
          { Vector(0.4375f, 268.0f * (1.0f / 448.0f), 0.0f, 0.0f),
            Vector(0.578125f, 268.0f * (1.0f / 448.0f), 0.0f, 0.0f),
            Vector(0.703125f, 268.0f * (1.0f / 448.0f), 0.0f, 0.0f) },
          { Vector(0.4375f, 316.0f * (1.0f / 448.0f), 0.0f, 0.0f),
            Vector(0.578125f, 316.0f * (1.0f / 448.0f), 0.0f, 0.0f),
            Vector(0.71875f, 316.0f * (1.0f / 448.0f), 0.0f, 0.0f) } },
        { { Vector(0.40625f, 220.0f * (1.0f / 448.0f), 0.0f, 0.0f),
            Vector(0.671875f, 220.0f * (1.0f / 448.0f), 0.0f, 0.0f),
            Vector(0.0f, 0.0f, 0.0f, 0.0f) },
          { Vector(0.4375f, 268.0f * (1.0f / 448.0f), 0.0f, 0.0f),
            Vector(0.578125f, 268.0f * (1.0f / 448.0f), 0.0f, 0.0f),
            Vector(0.703125f, 268.0f * (1.0f / 448.0f), 0.0f, 0.0f) },
          { Vector(0.4375f, 316.0f * (1.0f / 448.0f), 0.0f, 0.0f),
            Vector(0.578125f, 316.0f * (1.0f / 448.0f), 0.0f, 0.0f),
            Vector(0.71875f, 316.0f * (1.0f / 448.0f), 0.0f, 0.0f) } },
        { { Vector(0.40625f, 220.0f * (1.0f / 448.0f), 0.0f, 0.0f),
            Vector(0.671875f, 220.0f * (1.0f / 448.0f), 0.0f, 0.0f),
            Vector(0.0f, 0.0f, 0.0f, 0.0f) },
          { Vector(0.4375f, 268.0f * (1.0f / 448.0f), 0.0f, 0.0f),
            Vector(0.578125f, 268.0f * (1.0f / 448.0f), 0.0f, 0.0f),
            Vector(0.703125f, 268.0f * (1.0f / 448.0f), 0.0f, 0.0f) },
          { Vector(0.4375f, 316.0f * (1.0f / 448.0f), 0.0f, 0.0f),
            Vector(0.578125f, 316.0f * (1.0f / 448.0f), 0.0f, 0.0f),
            Vector(0.71875f, 316.0f * (1.0f / 448.0f), 0.0f, 0.0f) } },
        { { Vector(0.40625f, 220.0f * (1.0f / 448.0f), 0.0f, 0.0f),
            Vector(0.671875f, 220.0f * (1.0f / 448.0f), 0.0f, 0.0f),
            Vector(0.0f, 0.0f, 0.0f, 0.0f) },
          { Vector(0.4375f, 268.0f * (1.0f / 448.0f), 0.0f, 0.0f),
            Vector(0.578125f, 268.0f * (1.0f / 448.0f), 0.0f, 0.0f),
            Vector(0.6875f, 268.0f * (1.0f / 448.0f), 0.0f, 0.0f) },
          { Vector(0.4375f, 316.0f * (1.0f / 448.0f), 0.0f, 0.0f),
            Vector(0.578125f, 316.0f * (1.0f / 448.0f), 0.0f, 0.0f),
            Vector(0.71875f, 316.0f * (1.0f / 448.0f), 0.0f, 0.0f) } },
        { { Vector(0.390625f, 220.0f * (1.0f / 448.0f), 0.0f, 0.0f),
            Vector(0.65625f, 220.0f * (1.0f / 448.0f), 0.0f, 0.0f),
            Vector(0.0f, 0.0f, 0.0f, 0.0f) },
          { Vector(0.484375f, 268.0f * (1.0f / 448.0f), 0.0f, 0.0f),
            Vector(0.625f, 268.0f * (1.0f / 448.0f), 0.0f, 0.0f),
            Vector(0.734375f, 268.0f * (1.0f / 448.0f), 0.0f, 0.0f) },
          { Vector(0.484375f, 316.0f * (1.0f / 448.0f), 0.0f, 0.0f),
            Vector(0.625f, 316.0f * (1.0f / 448.0f), 0.0f, 0.0f),
            Vector(0.765625f, 316.0f * (1.0f / 448.0f), 0.0f, 0.0f) } },
        { { Vector(0.40625f, 220.0f * (1.0f / 448.0f), 0.0f, 0.0f),
            Vector(0.671875f, 220.0f * (1.0f / 448.0f), 0.0f, 0.0f),
            Vector(0.0f, 0.0f, 0.0f, 0.0f) },
          { Vector(0.46875f, 268.0f * (1.0f / 448.0f), 0.0f, 0.0f),
            Vector(0.609375f, 268.0f * (1.0f / 448.0f), 0.0f, 0.0f),
            Vector(0.734375f, 268.0f * (1.0f / 448.0f), 0.0f, 0.0f) },
          { Vector(0.46875f, 316.0f * (1.0f / 448.0f), 0.0f, 0.0f),
            Vector(0.609375f, 316.0f * (1.0f / 448.0f), 0.0f, 0.0f),
            Vector(0.75f, 316.0f * (1.0f / 448.0f), 0.0f, 0.0f) } },
        { { Vector(0.3515625f, 220.0f * (1.0f / 448.0f), 0.0f, 0.0f),
            Vector(0.671875f, 220.0f * (1.0f / 448.0f), 0.0f, 0.0f),
            Vector(0.0f, 0.0f, 0.0f, 0.0f) },
          { Vector(0.46875f, 268.0f * (1.0f / 448.0f), 0.0f, 0.0f),
            Vector(0.609375f, 268.0f * (1.0f / 448.0f), 0.0f, 0.0f),
            Vector(0.71875f, 268.0f * (1.0f / 448.0f), 0.0f, 0.0f) },
          { Vector(0.46875f, 316.0f * (1.0f / 448.0f), 0.0f, 0.0f),
            Vector(0.609375f, 316.0f * (1.0f / 448.0f), 0.0f, 0.0f),
            Vector(0.75f, 316.0f * (1.0f / 448.0f), 0.0f, 0.0f) } },
        { { Vector(0.40625f, 220.0f * (1.0f / 448.0f), 0.0f, 0.0f),
            Vector(0.671875f, 220.0f * (1.0f / 448.0f), 0.0f, 0.0f),
            Vector(0.0f, 0.0f, 0.0f, 0.0f) },
          { Vector(0.4375f, 268.0f * (1.0f / 448.0f), 0.0f, 0.0f),
            Vector(0.578125f, 268.0f * (1.0f / 448.0f), 0.0f, 0.0f),
            Vector(0.703125f, 268.0f * (1.0f / 448.0f), 0.0f, 0.0f) },
          { Vector(0.4375f, 316.0f * (1.0f / 448.0f), 0.0f, 0.0f),
            Vector(0.578125f, 316.0f * (1.0f / 448.0f), 0.0f, 0.0f),
            Vector(0.71875f, 316.0f * (1.0f / 448.0f), 0.0f, 0.0f) } },
        { { Vector(0.40625f, 220.0f * (1.0f / 448.0f), 0.0f, 0.0f),
            Vector(0.671875f, 220.0f * (1.0f / 448.0f), 0.0f, 0.0f),
            Vector(0.0f, 0.0f, 0.0f, 0.0f) },
          { Vector(0.4375f, 268.0f * (1.0f / 448.0f), 0.0f, 0.0f),
            Vector(0.578125f, 268.0f * (1.0f / 448.0f), 0.0f, 0.0f),
            Vector(0.703125f, 268.0f * (1.0f / 448.0f), 0.0f, 0.0f) },
          { Vector(0.4375f, 316.0f * (1.0f / 448.0f), 0.0f, 0.0f),
            Vector(0.578125f, 316.0f * (1.0f / 448.0f), 0.0f, 0.0f),
            Vector(0.71875f, 316.0f * (1.0f / 448.0f), 0.0f, 0.0f) } },
        { { Vector(0.40625f, 220.0f * (1.0f / 448.0f), 0.0f, 0.0f),
            Vector(0.671875f, 220.0f * (1.0f / 448.0f), 0.0f, 0.0f),
            Vector(0.0f, 0.0f, 0.0f, 0.0f) },
          { Vector(0.4375f, 268.0f * (1.0f / 448.0f), 0.0f, 0.0f),
            Vector(0.578125f, 268.0f * (1.0f / 448.0f), 0.0f, 0.0f),
            Vector(0.703125f, 268.0f * (1.0f / 448.0f), 0.0f, 0.0f) },
          { Vector(0.4375f, 316.0f * (1.0f / 448.0f), 0.0f, 0.0f),
            Vector(0.578125f, 316.0f * (1.0f / 448.0f), 0.0f, 0.0f),
            Vector(0.71875f, 316.0f * (1.0f / 448.0f), 0.0f, 0.0f) } },
        { { Vector(0.40625f, 220.0f * (1.0f / 448.0f), 0.0f, 0.0f),
            Vector(0.671875f, 220.0f * (1.0f / 448.0f), 0.0f, 0.0f),
            Vector(0.0f, 0.0f, 0.0f, 0.0f) },
          { Vector(0.4375f, 268.0f * (1.0f / 448.0f), 0.0f, 0.0f),
            Vector(0.578125f, 268.0f * (1.0f / 448.0f), 0.0f, 0.0f),
            Vector(0.703125f, 268.0f * (1.0f / 448.0f), 0.0f, 0.0f) },
          { Vector(0.4375f, 316.0f * (1.0f / 448.0f), 0.0f, 0.0f),
            Vector(0.578125f, 316.0f * (1.0f / 448.0f), 0.0f, 0.0f),
            Vector(0.71875f, 316.0f * (1.0f / 448.0f), 0.0f, 0.0f) } },
        { { Vector(0.40625f, 220.0f * (1.0f / 448.0f), 0.0f, 0.0f),
            Vector(0.671875f, 220.0f * (1.0f / 448.0f), 0.0f, 0.0f),
            Vector(0.0f, 0.0f, 0.0f, 0.0f) },
          { Vector(0.4375f, 268.0f * (1.0f / 448.0f), 0.0f, 0.0f),
            Vector(0.578125f, 268.0f * (1.0f / 448.0f), 0.0f, 0.0f),
            Vector(0.703125f, 268.0f * (1.0f / 448.0f), 0.0f, 0.0f) },
          { Vector(0.4375f, 316.0f * (1.0f / 448.0f), 0.0f, 0.0f),
            Vector(0.578125f, 316.0f * (1.0f / 448.0f), 0.0f, 0.0f),
            Vector(0.71875f, 316.0f * (1.0f / 448.0f), 0.0f, 0.0f) } },
        { { Vector(0.40625f, 220.0f * (1.0f / 448.0f), 0.0f, 0.0f),
            Vector(0.671875f, 220.0f * (1.0f / 448.0f), 0.0f, 0.0f),
            Vector(0.0f, 0.0f, 0.0f, 0.0f) },
          { Vector(0.4375f, 268.0f * (1.0f / 448.0f), 0.0f, 0.0f),
            Vector(0.578125f, 268.0f * (1.0f / 448.0f), 0.0f, 0.0f),
            Vector(0.703125f, 268.0f * (1.0f / 448.0f), 0.0f, 0.0f) },
          { Vector(0.4375f, 316.0f * (1.0f / 448.0f), 0.0f, 0.0f),
            Vector(0.578125f, 316.0f * (1.0f / 448.0f), 0.0f, 0.0f),
            Vector(0.71875f, 316.0f * (1.0f / 448.0f), 0.0f, 0.0f) } },
    };
    Vector scales[15][3][3] = {
        { { Vector(0.45f, 0.82f, 1.0f, 0.0f),
            Vector(0.45f, 0.82f, 1.0f, 0.0f),
            Vector(1.0f, 1.0f, 1.0f, 0.0f) },
          { Vector(0.73f, 0.82f, 1.0f, 0.0f),
            Vector(0.73f, 0.82f, 1.0f, 0.0f),
            Vector(0.45f, 0.82f, 1.0f, 0.0f) },
          { Vector(0.73f, 0.82f, 1.0f, 0.0f),
            Vector(0.73f, 0.82f, 1.0f, 0.0f),
            Vector(0.73f, 0.82f, 1.0f, 0.0f) } },
        { { Vector(0.45f, 0.82f, 1.0f, 0.0f),
            Vector(0.45f, 0.82f, 1.0f, 0.0f),
            Vector(1.0f, 1.0f, 1.0f, 0.0f) },
          { Vector(0.73f, 0.82f, 1.0f, 0.0f),
            Vector(0.73f, 0.82f, 1.0f, 0.0f),
            Vector(0.45f, 0.82f, 1.0f, 0.0f) },
          { Vector(0.73f, 0.82f, 1.0f, 0.0f),
            Vector(0.73f, 0.82f, 1.0f, 0.0f),
            Vector(0.73f, 0.82f, 1.0f, 0.0f) } },
        { { Vector(0.45f, 0.82f, 1.0f, 0.0f),
            Vector(0.45f, 0.82f, 1.0f, 0.0f),
            Vector(1.0f, 1.0f, 1.0f, 0.0f) },
          { Vector(0.73f, 0.82f, 1.0f, 0.0f),
            Vector(0.73f, 0.82f, 1.0f, 0.0f),
            Vector(0.45f, 0.82f, 1.0f, 0.0f) },
          { Vector(0.73f, 0.82f, 1.0f, 0.0f),
            Vector(0.73f, 0.82f, 1.0f, 0.0f),
            Vector(0.73f, 0.82f, 1.0f, 0.0f) } },
        { { Vector(0.45f, 0.82f, 1.0f, 0.0f),
            Vector(0.45f, 0.82f, 1.0f, 0.0f),
            Vector(1.0f, 1.0f, 1.0f, 0.0f) },
          { Vector(0.73f, 0.82f, 1.0f, 0.0f),
            Vector(0.73f, 0.82f, 1.0f, 0.0f),
            Vector(0.45f, 0.82f, 1.0f, 0.0f) },
          { Vector(0.73f, 0.82f, 1.0f, 0.0f),
            Vector(0.73f, 0.82f, 1.0f, 0.0f),
            Vector(0.73f, 0.82f, 1.0f, 0.0f) } },
        { { Vector(0.45f, 0.82f, 1.0f, 0.0f),
            Vector(0.45f, 0.82f, 1.0f, 0.0f),
            Vector(1.0f, 1.0f, 1.0f, 0.0f) },
          { Vector(0.73f, 0.82f, 1.0f, 0.0f),
            Vector(0.73f, 0.82f, 1.0f, 0.0f),
            Vector(0.45f, 0.82f, 1.0f, 0.0f) },
          { Vector(0.73f, 0.82f, 1.0f, 0.0f),
            Vector(0.73f, 0.82f, 1.0f, 0.0f),
            Vector(0.73f, 0.82f, 1.0f, 0.0f) } },
        { { Vector(0.35f, 0.82f, 1.0f, 0.0f),
            Vector(0.35f, 0.82f, 1.0f, 0.0f),
            Vector(1.0f, 1.0f, 1.0f, 0.0f) },
          { Vector(0.73f, 0.82f, 1.0f, 0.0f),
            Vector(0.73f, 0.82f, 1.0f, 0.0f),
            Vector(0.4f, 0.82f, 1.0f, 0.0f) },
          { Vector(0.73f, 0.82f, 1.0f, 0.0f),
            Vector(0.73f, 0.82f, 1.0f, 0.0f),
            Vector(0.73f, 0.82f, 1.0f, 0.0f) } },
        { { Vector(0.45f, 0.82f, 1.0f, 0.0f),
            Vector(0.4f, 0.82f, 1.0f, 0.0f),
            Vector(1.0f, 1.0f, 1.0f, 0.0f) },
          { Vector(0.73f, 0.82f, 1.0f, 0.0f),
            Vector(0.73f, 0.82f, 1.0f, 0.0f),
            Vector(0.45f, 0.82f, 1.0f, 0.0f) },
          { Vector(0.73f, 0.82f, 1.0f, 0.0f),
            Vector(0.73f, 0.82f, 1.0f, 0.0f),
            Vector(0.73f, 0.82f, 1.0f, 0.0f) } },
        { { Vector(0.3f, 0.82f, 1.0f, 0.0f),
            Vector(0.45f, 0.82f, 1.0f, 0.0f),
            Vector(1.0f, 1.0f, 1.0f, 0.0f) },
          { Vector(0.73f, 0.82f, 1.0f, 0.0f),
            Vector(0.73f, 0.82f, 1.0f, 0.0f),
            Vector(0.45f, 0.82f, 1.0f, 0.0f) },
          { Vector(0.73f, 0.82f, 1.0f, 0.0f),
            Vector(0.73f, 0.82f, 1.0f, 0.0f),
            Vector(0.73f, 0.82f, 1.0f, 0.0f) } },
        { { Vector(0.3f, 0.82f, 1.0f, 0.0f),
            Vector(0.4f, 0.82f, 1.0f, 0.0f),
            Vector(1.0f, 1.0f, 1.0f, 0.0f) },
          { Vector(0.73f, 0.82f, 1.0f, 0.0f),
            Vector(0.73f, 0.82f, 1.0f, 0.0f),
            Vector(0.45f, 0.82f, 1.0f, 0.0f) },
          { Vector(0.73f, 0.82f, 1.0f, 0.0f),
            Vector(0.73f, 0.82f, 1.0f, 0.0f),
            Vector(0.73f, 0.82f, 1.0f, 0.0f) } },
        { { Vector(0.45f, 0.82f, 1.0f, 0.0f),
            Vector(0.45f, 0.82f, 1.0f, 0.0f),
            Vector(1.0f, 1.0f, 1.0f, 0.0f) },
          { Vector(0.73f, 0.82f, 1.0f, 0.0f),
            Vector(0.73f, 0.82f, 1.0f, 0.0f),
            Vector(0.45f, 0.82f, 1.0f, 0.0f) },
          { Vector(0.73f, 0.82f, 1.0f, 0.0f),
            Vector(0.73f, 0.82f, 1.0f, 0.0f),
            Vector(0.73f, 0.82f, 1.0f, 0.0f) } },
        { { Vector(0.45f, 0.82f, 1.0f, 0.0f),
            Vector(0.45f, 0.82f, 1.0f, 0.0f),
            Vector(1.0f, 1.0f, 1.0f, 0.0f) },
          { Vector(0.73f, 0.82f, 1.0f, 0.0f),
            Vector(0.73f, 0.82f, 1.0f, 0.0f),
            Vector(0.45f, 0.82f, 1.0f, 0.0f) },
          { Vector(0.73f, 0.82f, 1.0f, 0.0f),
            Vector(0.73f, 0.82f, 1.0f, 0.0f),
            Vector(0.73f, 0.82f, 1.0f, 0.0f) } },
        { { Vector(0.45f, 0.82f, 1.0f, 0.0f),
            Vector(0.45f, 0.82f, 1.0f, 0.0f),
            Vector(1.0f, 1.0f, 1.0f, 0.0f) },
          { Vector(0.73f, 0.82f, 1.0f, 0.0f),
            Vector(0.73f, 0.82f, 1.0f, 0.0f),
            Vector(0.45f, 0.82f, 1.0f, 0.0f) },
          { Vector(0.73f, 0.82f, 1.0f, 0.0f),
            Vector(0.73f, 0.82f, 1.0f, 0.0f),
            Vector(0.73f, 0.82f, 1.0f, 0.0f) } },
        { { Vector(0.45f, 0.82f, 1.0f, 0.0f),
            Vector(0.45f, 0.82f, 1.0f, 0.0f),
            Vector(1.0f, 1.0f, 1.0f, 0.0f) },
          { Vector(0.73f, 0.82f, 1.0f, 0.0f),
            Vector(0.73f, 0.82f, 1.0f, 0.0f),
            Vector(0.45f, 0.82f, 1.0f, 0.0f) },
          { Vector(0.73f, 0.82f, 1.0f, 0.0f),
            Vector(0.73f, 0.82f, 1.0f, 0.0f),
            Vector(0.73f, 0.82f, 1.0f, 0.0f) } },
        { { Vector(0.45f, 0.82f, 1.0f, 0.0f),
            Vector(0.45f, 0.82f, 1.0f, 0.0f),
            Vector(1.0f, 1.0f, 1.0f, 0.0f) },
          { Vector(0.73f, 0.82f, 1.0f, 0.0f),
            Vector(0.73f, 0.82f, 1.0f, 0.0f),
            Vector(0.45f, 0.82f, 1.0f, 0.0f) },
          { Vector(0.73f, 0.82f, 1.0f, 0.0f),
            Vector(0.73f, 0.82f, 1.0f, 0.0f),
            Vector(0.73f, 0.82f, 1.0f, 0.0f) } },
        { { Vector(0.45f, 0.82f, 1.0f, 0.0f),
            Vector(0.45f, 0.82f, 1.0f, 0.0f),
            Vector(1.0f, 1.0f, 1.0f, 0.0f) },
          { Vector(0.73f, 0.82f, 1.0f, 0.0f),
            Vector(0.73f, 0.82f, 1.0f, 0.0f),
            Vector(0.45f, 0.82f, 1.0f, 0.0f) },
          { Vector(0.73f, 0.82f, 1.0f, 0.0f),
            Vector(0.73f, 0.82f, 1.0f, 0.0f),
            Vector(0.73f, 0.82f, 1.0f, 0.0f) } },
    };
#endif
    const char *headings[3] = { "apefist_round", "apefist_time", "apefist_life" };

    Name aux;
    Name temp;

    switch (func_0025B1E0(step)) {
    case 0: {
        Snd *s = self->bgm;
        const char *bgm = "s_0";
        bool on = true;
        if ((u8)func_0037052C(s->handle)) {
            func_00362D14(s->handle, 0);
            func_00362C1C(s->handle);
            func_0035AB88(&aux, "");
            s->name = aux;
        }
        s->playing = false;
        s->f44 = false;
        func_0035AB88(&aux, bgm);
        s->name = aux;
        s->handle = func_00362A4C(bgm, true);
        s->volume = 1.0f;
        Snd *t = self->bgm;
        func_00362C94(t->handle);
        func_00362DA4(t->handle, t->volume);
        t->playing = on;
        self->f740 = Vec4(-99.48198f, 14.0f, -20.150753f, 0.0f);
        self->f750 = Vec4(-22.846893f, 38.850964f, -20.57368f, 0.0f);
        func_0055520C(self, "Camera", &Obj::Camera, 0x10);
        func_00288498(3, 8, 8);
        func_00288498(4, 0x40, 8);
        func_002885D8(4, "text_base");
        func_0028E758(&self->ui, 0, 4, "/minigame/apefist/static", "ui", "ui_botan01");
        func_0028E758(&self->ui, 1, 4, "/minigame/apefist/static", "ui", "ui_botan02");
        self->ui.slots.time[1] = self->ui.slots.end[1];
        func_0028E758(&self->ui, 2, 4, "/minigame/apefist/static", "ui", "textbox_l");
        self->monitor.release();
        func_0035AB88(&temp, "minigame_manual");
        self->monitor.id = func_001E8BE8("monitor", "apefist_opt", temp);
        PLACE_TEXT(self->monitor.text(), 49.0f, 88.0f);
        func_001E7708(self->monitor.text(), Vec4(0.73f, 0.82f, 1.0f, 1.0f));
        func_001E7470(self->monitor.text());
        func_001E744C(self->monitor.text(), 1);
        func_001E7484(self->monitor.text(), 1);
        func_001E7490(self->monitor.text(), 0);
        func_00257800(&self->list, 1, 3, 0, 0);
        func_002574D0(&self->list, 0, 0);
        {
            Item *e = func_0028EB48(&self->ui, 2, "textbox_l");

            self->list.origin = Vec4(e->x, e->y, 0.0f, 0.0f);
        }
        func_00256DA4(&self->choices[0], 2, 1, 0, 0);
        func_00256DA4(&self->choices[1], 3, 1, 0, 0);
        func_00256DA4(&self->choices[2], 3, 1, 0, 0);
        s128 zero;
        for (s32 i = 0; i < 3; i++) {
            void *save = func_002716BC();

            func_0035AB88(&temp, headings[i]);
            func_00256EE0(&self->choices[i], func_003713F8(save, temp), 0);
            s128 position = Vec4(0.0625f, LINE_PLACE(i * 48.0f + 144.0f), 0.0f, 0.0f);
            zero = Vec4(0.0f, 0.0f, 0.0f, 0.0f);
            func_0035AB88(&temp, "default");
            func_002579F8(&self->list, 0, i, position, zero, "monitor", headings[i], temp);
        }
#ifndef VERSION_SCPS_15096
        s32 language = D_006354CC;
#endif
        func_00257B88(&self->list, 3, zero, 0.5f);
        for (s32 i = 0; i < 3; i++) {
            Pair sel = *(Pair *)func_00256F00(&self->choices[i]);

            for (s32 j = 0; j < 3; j++) {
                Label &item = self->items[i][j];
                item.release();
                if (values[i][j]) {
                    func_0035AB88(&aux, "default");
                    item.id = func_001E8BE8("monitor", values[i][j], aux);
                    func_001E744C(item.text(), 1);
                    func_001E7484(item.text(), 1);
                    func_001E7490(item.text(), 0);
#ifdef VERSION_SCPS_15096
                    func_001E7614(item.text(), positions[i][j].v);
#else
                    func_001E7510(item.text(), (positions[language][i] + j)->v);
                    func_001E7708(item.text(), (scales[language][i] + j)->v);
#endif
                    if (j == sel.a) {
                        func_001E4BC4(item.text(), 0, 1.0f, 1.0f, 0.0f, 1.0f, 0.0f);
                    } else {
                        func_001E4BC4(item.text(), 0, 1.0f, 1.0f, 1.0f, 1.0f, 0.0f);
                    }
                }
            }
        }
        self->cancelled = 0;
        func_0025B284(step, 1);
        func_0025B208(step, 4, 0);
        break;
    }
    case 1:
        for (s32 i = 0; i < 2; i++) {
            if (func_00257614(&self->list, i, 0, 0)) {
                func_0035AB88(&temp, "COM3_NSYS_Cursor");
                func_00362178(temp);
                break;
            }
            Pair sel = *(Pair *)func_00256F00(&self->list);

            if (func_002570A0(&self->choices[sel.b], i, 0, 0)) {
                func_0035AB88(&temp, "COM3_NSYS_Cursor");
                func_00362178(temp);
                s32 row = sel.b;

                sel = *(Pair *)func_00256F00(&self->choices[row]);
                for (s32 j = 0; j < 3; j++) {
                    if (self->items[row][j].alive()) {
                        if (j == sel.a) {
                            func_001E4BC4(self->items[row][j].text(), 0, 1.0f, 1.0f, 0.0f, 1.0f, 0.2f);
                        } else {
                            func_001E4BC4(self->items[row][j].text(), 0, 1.0f, 1.0f, 1.0f, 1.0f, 0.1f);
                        }
                    }
                }
                break;
            }
            Pad *p = &D_00699D38[i];

            if ((s32)func_0038AA78(p, 0) == 5) {
                func_0035AB88(&temp, "COM3_NSYS_OK");
                func_00362178(temp);
                self->ui.slots.state[1] = -1;
                for (s32 j = 0; j < 3; j++) {
                    Pair value = *(Pair *)func_00256F00(&self->choices[j]);

                    void *save = func_002716BC();

                    func_0035AB88(&temp, headings[j]);
                    func_00371424(save, temp, value.a);
                }
                func_0025B284(step, 2);
                break;
            }
            if ((s32)func_0038AA78(p, 0) == 6) {
                func_0035AB88(&temp, "COM3_NSYS_Cansel");
                func_00362178(temp);
                f32 fade = 0.25f;
                func_0025AB24(self->bgm, 0.0f, fade);
                func_0025B284(step, 7);
                func_0025B208(step, 5, 0);
                break;
            }
        }
        break;
    case 2:
        if (self->ui.slots.state[1] == 0) {
            self->monitor.release();
            func_0035AB88(&aux, "default");
            self->monitor.id = func_001E8BE8("monitor", "apefist_setup", aux);
            func_001E7510(self->monitor.text(), Vec4(0.5f, 0.5f, 1.0f, 0.0f));
            func_001E7708(self->monitor.text(), Vec4(0.73f, 0.82f, 1.0f, 1.0f));
            func_001E7464(self->monitor.text(), 1);
            func_001E7470(self->monitor.text());
            func_001E744C(self->monitor.text(), 1);
            func_001E7484(self->monitor.text(), 1);
            func_001E7490(self->monitor.text(), 0);
            func_002578F0(&self->list);
            for (s32 i = 0; i < 3; i++) {
                for (s32 j = 0; j < 3; j++) {
                    self->items[i][j].release();
                }
            }
            self->ui.slots.state[0] = 1;
            func_0025B2AC(step);
        }
        break;
    case 3:
        for (s32 i = 0; i < 2; i++) {
            if ((s32)func_0038AA78(&D_00699D38[i], 0) == 5) {
                func_0035AB88(&temp, "COM3_NSYS_OK");
                func_00362178(temp);
                self->ui.slots.state[0] = -1;
                f32 fade = 0.25f;
                func_0025AB24(self->bgm, 0.0f, fade);
                self->cancelled = 1;
                func_0025B284(step, 7);
                func_0025B208(step, 5, 0);
                break;
            }
        }
        break;
    case 4:
        func_0026CD6C(0.25f);
        func_0025B284(step, 6);
        break;
    case 5:
        func_0026CCF0(0.25f);
        func_0025B284(step, 6);
        break;
    case 6:
        if (!func_0026CC60()) {
            func_0025B2E0(step);
        }
        break;
    case 7:
        self->monitor.release();
        for (s32 i = 0; i < 3; i++) {
            for (s32 j = 0; j < 3; j++) {
                self->items[i][j].release();
            }
        }
        func_002578F0(&self->list);
        func_0028EA44(&self->ui);
        func_00288530(3);
        func_00288530(4);
        func_0025B844(self);
        break;
    }
    func_0028ED00(&self->ui);
}
