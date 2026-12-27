/* The option screen of the two-player ape fist game: rounds, time and life, with a camera and a menu cursor. */
#include "common.h"
#include "screen_layout.h"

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
s32 SHandle_isAlive(s32);
/* matching device: the matched definition returns the object address as an integer. */
void *SHandle_h2p(s32);
void CTask_kill(void *);
}
/* A handle to one line of on-screen text. */
struct Label {
    s32 id;
    void *text() { return SHandle_h2p(id); }
    bool alive() { return (u8)SHandle_isAlive(id); }
    void release()
    {
        if (alive())
            CTask_kill(SHandle_h2p(id));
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
    void Camera(Step *) __asm__("ApeFistOption_runCamera");
};
typedef void (Obj::*Handler)(Step *);

extern "C" {
extern Pad menuKeys[];
u32 Task_getStep(Step *);
void Task_pushStep(Step *, s32, s32);
void Task_setStep(Step *, s32);
void Task_nextStep(Step *);
void Task_popStep(Step *);
void TaskList_deleteAll(Obj *);
void MenuMusic_fadeTo(void *, f32, f32);
void CursorGrid_setSize(Choice *, s32, s32, s32, s32);
void CursorGrid_setPlace(Choice *, s32, s32);
/* matching device: the matched definition types the menu as an integer. */
void *CursorGrid_getPlace(void *);
s32 CursorGrid_update(Choice *, s32, s32, u8);
/* matching device: the matched definition names only its first argument; the callers pass a column and a row. */
void TextMenu_setPlace(List *, s32, s32);
s32 TextMenu_update(List *, s32, s32, u8);
void TextMenu_setSize(List *, s32, s32, s32, s32);
void TextMenu_clear(List *);
/* matching device: the matched definition types the two vectors as u128. */
void TextMenu_setText(List *, s32, s32, s128, s128, const char *, const char *, const Name &);
void TextMenu_createPointer(List *, s32, s128, f32);
void screenFade_fromBlack(f32);
void screenFade_toBlack(f32);
s32 screenFade_isBusy(void);
void *getGameValues(void);
bool spriteLayers_create(s32, s32, s32);
/* matching device: the matched definition names only its first argument; the callers pass the group name too. */
s32 spriteLayers_addTexture(s32, const char *);
void spriteLayers_delete(s32);
void GameLayoutSet_load(Menu *, s32, s32, const char *, const char *, const char *);
/* matching device: the matched definition types the menu as an integer. */
void GameLayoutSet_clear(Menu *);
/* matching device: the matched definition types the key as an integer. */
Item *GameLayoutSet_getSprite(Menu *, s32, const char *);
void GameLayoutSet_update(Menu *);
void TextLabel_fadeTint(void *, f32, f32, f32, f32, f32, u32);
void TextLabel_setStays(void *, s32);
void TextLabel_setCentred(void *, s32);
u8 TextLabel_mute(void *);
void TextLabel_setInstant(void *, s32);
void TextLabel_setFadesIn(void *, s32);
/* matching device: the matched definition types the vector as v4si. */
/* matching device: the matched definition types the vector as v4si. */
void TextLabel_setScale(void *, s128);
/* matching device: the matched definition takes the name by value; it is passed by address either way. */
s32 text_create(const char *, const char *, const Name &);
/* matching device: the matched definition returns the name by value; here the caller names its storage. */
void Octaword_fromText(Name *, const char *) throw();
s32 sound_play(const Name &);
s32 bgm_load(const char *, bool);
void bgm_unload(s32);
void bgm_play(s32);
void bgm_stop(s32, u8);
/* matching device: the matched definition types the handle as a pointer. */
void bgm_setVolume(s32, f32);
/* matching device: the matched definition takes the key by pointer; it is passed by address either way. */
s32 Variables_getNumber(void *, const Name &);
/* matching device: the matched definition types the table and the key as integers. */
void Variables_setNumber(void *, const Name &, s32);
void *MenuKeys_get(Pad *, s32);
/* matching device: the matched definition types the name as an integer and the member pointer as a pair. */
void *ApeFistOption_addTask(Obj *, const char *, Handler, s32);
}

/* The lines of the list go by parts of the screen in all versions, but only the Japanese one asks for its height. */
#ifdef VERSION_SCPS_15096
#define LINE_PLACE(y) ((y) / pictureHeight)
#else
extern "C" s32 language_current; /* language */
#define LINE_PLACE(y) ((y) * (1.0f / 448.0f))
#endif

extern "C" void ApeFistOption_run(Obj *self, Step *step)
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

    switch (Task_getStep(step)) {
    case 0: {
        Snd *s = self->bgm;
        const char *bgm = "s_0";
        bool on = true;
        if ((u8)SHandle_isAlive(s->handle)) {
            bgm_stop(s->handle, 0);
            bgm_unload(s->handle);
            Octaword_fromText(&aux, "");
            s->name = aux;
        }
        s->playing = false;
        s->f44 = false;
        Octaword_fromText(&aux, bgm);
        s->name = aux;
        s->handle = bgm_load(bgm, true);
        s->volume = 1.0f;
        Snd *t = self->bgm;
        bgm_play(t->handle);
        bgm_setVolume(t->handle, t->volume);
        t->playing = on;
        self->f740 = Vec4(-99.48198f, 14.0f, -20.150753f, 0.0f);
        self->f750 = Vec4(-22.846893f, 38.850964f, -20.57368f, 0.0f);
        ApeFistOption_addTask(self, "Camera", &Obj::Camera, 0x10);
        spriteLayers_create(3, 8, 8);
        spriteLayers_create(4, 0x40, 8);
        spriteLayers_addTexture(4, "text_base");
        GameLayoutSet_load(&self->ui, 0, 4, "/minigame/apefist/static", "ui", "ui_botan01");
        GameLayoutSet_load(&self->ui, 1, 4, "/minigame/apefist/static", "ui", "ui_botan02");
        self->ui.slots.time[1] = self->ui.slots.end[1];
        GameLayoutSet_load(&self->ui, 2, 4, "/minigame/apefist/static", "ui", "textbox_l");
        self->monitor.release();
        Octaword_fromText(&temp, "minigame_manual");
        self->monitor.id = text_create("monitor", "apefist_opt", temp);
        PLACE_TEXT(self->monitor.text(), 49.0f, 88.0f);
        TextLabel_setScale(self->monitor.text(), Vec4(0.73f, 0.82f, 1.0f, 1.0f));
        TextLabel_mute(self->monitor.text());
        TextLabel_setStays(self->monitor.text(), 1);
        TextLabel_setInstant(self->monitor.text(), 1);
        TextLabel_setFadesIn(self->monitor.text(), 0);
        TextMenu_setSize(&self->list, 1, 3, 0, 0);
        TextMenu_setPlace(&self->list, 0, 0);
        {
            Item *e = GameLayoutSet_getSprite(&self->ui, 2, "textbox_l");

            self->list.origin = Vec4(e->x, e->y, 0.0f, 0.0f);
        }
        CursorGrid_setSize(&self->choices[0], 2, 1, 0, 0);
        CursorGrid_setSize(&self->choices[1], 3, 1, 0, 0);
        CursorGrid_setSize(&self->choices[2], 3, 1, 0, 0);
        s128 zero;
        for (s32 i = 0; i < 3; i++) {
            void *save = getGameValues();

            Octaword_fromText(&temp, headings[i]);
            CursorGrid_setPlace(&self->choices[i], Variables_getNumber(save, temp), 0);
            s128 position = Vec4(0.0625f, LINE_PLACE(i * 48.0f + 144.0f), 0.0f, 0.0f);
            zero = Vec4(0.0f, 0.0f, 0.0f, 0.0f);
            Octaword_fromText(&temp, "default");
            TextMenu_setText(&self->list, 0, i, position, zero, "monitor", headings[i], temp);
        }
#ifndef VERSION_SCPS_15096
        s32 language = language_current;
#endif
        TextMenu_createPointer(&self->list, 3, zero, 0.5f);
        for (s32 i = 0; i < 3; i++) {
            Pair sel = *(Pair *)CursorGrid_getPlace(&self->choices[i]);

            for (s32 j = 0; j < 3; j++) {
                Label &item = self->items[i][j];
                item.release();
                if (values[i][j]) {
                    Octaword_fromText(&aux, "default");
                    item.id = text_create("monitor", values[i][j], aux);
                    TextLabel_setStays(item.text(), 1);
                    TextLabel_setInstant(item.text(), 1);
                    TextLabel_setFadesIn(item.text(), 0);
#ifdef VERSION_SCPS_15096
                    PLACE_LABEL(item.text(), positions[i][j].v);
#else
                    TextLabel_setScreenPlace(item.text(), (positions[language][i] + j)->v);
                    TextLabel_setScale(item.text(), (scales[language][i] + j)->v);
#endif
                    if (j == sel.a) {
                        TextLabel_fadeTint(item.text(), 1.0f, 1.0f, 0.0f, 1.0f, 0.0f, 0);
                    } else {
                        TextLabel_fadeTint(item.text(), 1.0f, 1.0f, 1.0f, 1.0f, 0.0f, 0);
                    }
                }
            }
        }
        self->cancelled = 0;
        Task_setStep(step, 1);
        Task_pushStep(step, 4, 0);
        break;
    }
    case 1:
        for (s32 i = 0; i < 2; i++) {
            if (TextMenu_update(&self->list, i, 0, 0)) {
                Octaword_fromText(&temp, "COM3_NSYS_Cursor");
                sound_play(temp);
                break;
            }
            Pair sel = *(Pair *)CursorGrid_getPlace(&self->list);

            if (CursorGrid_update(&self->choices[sel.b], i, 0, 0)) {
                Octaword_fromText(&temp, "COM3_NSYS_Cursor");
                sound_play(temp);
                s32 row = sel.b;

                sel = *(Pair *)CursorGrid_getPlace(&self->choices[row]);
                for (s32 j = 0; j < 3; j++) {
                    if (self->items[row][j].alive()) {
                        if (j == sel.a) {
                            TextLabel_fadeTint(self->items[row][j].text(), 1.0f, 1.0f, 0.0f, 1.0f, 0.2f, 0);
                        } else {
                            TextLabel_fadeTint(self->items[row][j].text(), 1.0f, 1.0f, 1.0f, 1.0f, 0.1f, 0);
                        }
                    }
                }
                break;
            }
            Pad *p = &menuKeys[i];

            if ((s32)MenuKeys_get(p, 0) == 5) {
                Octaword_fromText(&temp, "COM3_NSYS_OK");
                sound_play(temp);
                self->ui.slots.state[1] = -1;
                for (s32 j = 0; j < 3; j++) {
                    Pair value = *(Pair *)CursorGrid_getPlace(&self->choices[j]);

                    void *save = getGameValues();

                    Octaword_fromText(&temp, headings[j]);
                    Variables_setNumber(save, temp, value.a);
                }
                Task_setStep(step, 2);
                break;
            }
            if ((s32)MenuKeys_get(p, 0) == 6) {
                Octaword_fromText(&temp, "COM3_NSYS_Cansel");
                sound_play(temp);
                f32 fade = 0.25f;
                MenuMusic_fadeTo(self->bgm, 0.0f, fade);
                Task_setStep(step, 7);
                Task_pushStep(step, 5, 0);
                break;
            }
        }
        break;
    case 2:
        if (self->ui.slots.state[1] == 0) {
            self->monitor.release();
            Octaword_fromText(&aux, "default");
            self->monitor.id = text_create("monitor", "apefist_setup", aux);
            TextLabel_setScreenPlace(self->monitor.text(), Vec4(0.5f, 0.5f, 1.0f, 0.0f));
            TextLabel_setScale(self->monitor.text(), Vec4(0.73f, 0.82f, 1.0f, 1.0f));
            TextLabel_setCentred(self->monitor.text(), 1);
            TextLabel_mute(self->monitor.text());
            TextLabel_setStays(self->monitor.text(), 1);
            TextLabel_setInstant(self->monitor.text(), 1);
            TextLabel_setFadesIn(self->monitor.text(), 0);
            TextMenu_clear(&self->list);
            for (s32 i = 0; i < 3; i++) {
                for (s32 j = 0; j < 3; j++) {
                    self->items[i][j].release();
                }
            }
            self->ui.slots.state[0] = 1;
            Task_nextStep(step);
        }
        break;
    case 3:
        for (s32 i = 0; i < 2; i++) {
            if ((s32)MenuKeys_get(&menuKeys[i], 0) == 5) {
                Octaword_fromText(&temp, "COM3_NSYS_OK");
                sound_play(temp);
                self->ui.slots.state[0] = -1;
                f32 fade = 0.25f;
                MenuMusic_fadeTo(self->bgm, 0.0f, fade);
                self->cancelled = 1;
                Task_setStep(step, 7);
                Task_pushStep(step, 5, 0);
                break;
            }
        }
        break;
    case 4:
        screenFade_fromBlack(0.25f);
        Task_setStep(step, 6);
        break;
    case 5:
        screenFade_toBlack(0.25f);
        Task_setStep(step, 6);
        break;
    case 6:
        if (!screenFade_isBusy()) {
            Task_popStep(step);
        }
        break;
    case 7:
        self->monitor.release();
        for (s32 i = 0; i < 3; i++) {
            for (s32 j = 0; j < 3; j++) {
                self->items[i][j].release();
            }
        }
        TextMenu_clear(&self->list);
        GameLayoutSet_clear(&self->ui);
        spriteLayers_delete(3);
        spriteLayers_delete(4);
        TaskList_deleteAll(self);
        break;
    }
    GameLayoutSet_update(&self->ui);
}
