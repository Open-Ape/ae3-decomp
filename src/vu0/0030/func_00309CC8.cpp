/* The versus screen of the two-player ape throw: both pairs with their names, meters and actors. */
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

struct Vec {
    s128 q;
    Vec(f32 x, f32 y, f32 z, f32 w) : q(Vec4(x, y, z, w)) {}
};

/* Layout inferred from the step switch, the menu slots and the actor calls. */
struct Step;
/* A constant name without constructors, so that it is read as read-only data. */
struct Key { s128 a, b; };
struct Name {
    /* matching device: the characters share storage with two quadwords, so a name copy may alias any other object. */
    union {
        char text[32];
        struct { s128 a, b; };
        Key key;
    };
    Name() {}
    Name(const Name &o) : a(o.a), b(o.b) {}
};
struct Pad { u8 data[16]; };
struct Item { u8 pad[16]; f32 x, y; };
struct Sound {
    u8 pad[16];
    Name name;
    s32 handle;
    bool playing;
    f32 volume;
    u8 pad3C[8];
    bool flag;
};
struct Slots {
    u8 pad[0x80];
    s32 state[32];
    u8 pad100[0x180];
    f32 frame[32];
    u8 pad300[0x80];
    f32 end[32];
    void set(s32 slot, f32 value)
    {
        state[slot] = 0;
        frame[slot] = value;
    }
    void play(s32 slot, f32 last)
    {
        state[slot] = 2;
        end[slot] = last;
    }
};
struct Menu {
    s32 head;
    Slots slots;
};
extern "C" {
s32 func_0037052C(s32);
void *func_003704E8(s32);
void func_001F0268(void *);
}
/* A handle to one line of on-screen text. */
struct Label {
    s32 id;
    void set(s32 value) { id = value; }
    void *text() { return func_003704E8(id); }
    void release()
    {
        if ((u8)func_0037052C(id))
            func_001F0268(func_003704E8(id));
    }
};
struct Entry { s32 id; u8 pad[24]; };
struct Team { s32 count; u16 id[2][2]; };
struct Actor {
    u8 pad[0x80];
    s128 scale;
    u8 pad90[0x38];
    f32 height;
};
struct Obj {
    u8 pad[0x238];
    Menu menu;
    u8 pad1[0x740 - 0x238 - sizeof(Menu)];
    Actor *actor[2][2];
    s32 slot[2][2];
    u8 pad760[32];
    s128 eye, target;
    s32 pad7A0;
    Label names[2][2];
    void *models;
    Team *team;
    Sound *sound;
    /* matching device: bind the camera member to its split function name. */
    void Camera(Step *) asm("func_0030A598");
};
typedef void (Obj::*Handler)(Step *);
extern "C" {
extern Pad D_00699D38[];
extern Entry D_00696690[][8];
#ifdef VERSION_SCPS_15096
extern s32 D_00649DC4;
#endif
s32 func_0025B1E0(Step *);
void func_0025B208(Step *, s32, s32);
void func_0025B284(Step *, s32);
void func_0025B2AC(Step *);
void func_0025B2E0(Step *);
void func_0025B844(Obj *);
void func_0026CCF0(f32);
void func_0026CD6C(f32);
s32 func_0026CC60();
bool func_00288498(s32, s32, s32);
void func_00288530(s32);
void func_0028E758(Menu *, s32, s32, const char *, const char *, const char *);
void func_0028E96C(Menu *, s32, s32, const char *);
void func_0028EA44(Menu *);
void func_0028ED00(Menu *);
Item *func_0028EB48(Menu *, s32, s32);
/* matching device: the matched definition returns the name by value; here the caller names its storage. */
void Octaword_fromText(Name *, const char *) throw();
/* matching device: the same function by value, for names that are built in place. */
Name MakeName(const char *) throw() asm("Octaword_fromText");
s32 func_00362178(const Name &);
s32 func_00362A4C(const char *, bool);
void func_00362C94(s32);
/* matching device: the matched definition types the handle as a pointer. */
void func_00362DA4(s32, f32);
void func_00362D14(s32, u8);
void func_00362C1C(s32);
s32 func_0037052C(s32);
void *func_003704E8(s32);
void func_001F0268(void *);
s32 func_0038AA78(Pad *, s32);
/* matching device: the matched definition takes the name by value; it is passed by address either way. */
s32 func_001E8BE8(const char *, const char *, const Name &);
void func_001E7510(void *, s128);
void func_001E7708(void *, s128);
void func_001E744C(void *, s32);
void func_001E7484(void *, s32);
void func_001E7490(void *, s32);
int sprintf(char *, const char *, ...);
extern f32 D_00696C60[];
void func_0025D55C(void *, s32, s32);
s32 func_0025D6A4(void *, s32);
s32 func_0025D878(void *, s32, u8);
Actor *func_0025DEA4(void *, s32, const Name &);
void func_00275DD8(Actor *, const Name &);
void func_00276234(Actor *, const Vec &);
void func_00276598(Actor *, f32);
s32 func_00276B68(Actor *, const Name &, u8, u32, f32);
void func_002767F4(Actor *);
f32 func_002773D4(Actor *, s32, s32);
void func_002773BC(Actor *);
/* matching device: the matched definition names only its first argument; the callers pass two names. */
s32 func_00277138(Actor *, const Name &, const Name &);
void func_00278014(Actor *);
void func_002782D0(Actor *);
void func_002782E0(Actor *);
void func_00278550(Actor *);
s32 func_00364818(const Name &);
void *func_00556638(Obj *, const char *, Handler, s32);
}

/* The names of the mark and the two motions, as 32-byte constants. */
extern "C" {
extern const Key D_00704650, D_00704670, D_00704690;
}

/* The lanes of two vectors added in the vector unit. */
typedef float v4sf __attribute__((vector_size(16)));
static inline s128 Add(s128 a, s128 b)
{
    v4sf va = (v4sf)a;
    return (s128)__builtin_mips5900_vadd(15, va, (v4sf)b, va);
}

extern "C" void func_00309CC8(Obj *self, Step *step)
{
    Name aux;
    switch (func_0025B1E0(step)) {
    case 0: {
        Sound *s = self->sound;
        const char *bgm = "m_3";
        bool on = true;
        if ((u8)func_0037052C(s->handle)) {
            func_00362D14(s->handle, 0);
            func_00362C1C(s->handle);
            Octaword_fromText(&aux, "");
            s->name = aux;
        }
        s->playing = false;
        s->flag = false;
        Octaword_fromText(&aux, bgm);
        s->name = aux;
        s->handle = func_00362A4C(bgm, true);
        s->volume = 1.0f;
        Sound *t = self->sound;
        func_00362C94(t->handle);
        func_00362DA4(t->handle, t->volume);
        t->playing = on;
        self->eye = Vec4(-600.0f, 30.0f, 0.0f, 0.0f);
        self->target = Vec4(-520.0f, 20.0f, 0.0f, 0.0f);
        func_00556638(self, "Camera", &Obj::Camera, 16);
        func_00288498(3, 64, 0);
        Menu *menu = &self->menu;
        func_0028E758(menu, 0, 3, "/minigame/apethrow/static", "ui", "ui_botan01");
        self->menu.slots.state[0] = on;
        func_0028E758(menu, 1, 3, "/minigame/apethrow/static", "ui", "vs");
        self->menu.slots.state[1] = 2;
        const char *labels[2][2] = { { "p1_s", "p1_h" }, { "p2_s", "p2_h" } };
        char text[16];
        Vec offsets[2] = {
#ifdef VERSION_SCPS_15096
            Vec(0.0625f, 25.0f / D_00649DC4, 0.0f, 0.0f),
            Vec(0.0625f, 54.0f / D_00649DC4, 0.0f, 0.0f),
#else
            Vec(0.0625f, 0.055803567f, 0.0f, 0.0f),
            Vec(0.0625f, 0.1205357f, 0.0f, 0.0f),
#endif
        };
        Name temp;
        for (s32 i = 0; i < 2; ++i) {
            for (s32 j = 0; j < 2; ++j) {
                s32 slot = i * 2 + j + 2;
                func_0028E96C(menu, slot, 1, labels[i][j]);
                self->menu.slots.set(slot, D_00696C60[self->team->id[i][j]]);
                self->names[i][j].release();
                sprintf(text, "ape_name%d", D_00696690[j][self->team->id[i][j]].id);
                Octaword_fromText(&temp, "default");
                self->names[i][j].set(func_001E8BE8("monkeytext", text, temp));
                func_001E7708(self->names[i][j].text(), Vec4(0.6f, 0.6f, 1.0f, 1.0f));
                func_001E744C(self->names[i][j].text(), 1);
                func_001E7484(self->names[i][j].text(), 1);
                func_001E7490(self->names[i][j].text(), 0);
                Item *item = func_0028EB48(menu, slot, 0);
                func_001E7510(self->names[i][j].text(), Add(Vec4(item->x, item->y, 0.0f, 0.0f), offsets[j].q));
            }
        }
        func_0025D55C(self->models, 0, 4);
        Vec positions[2][2] = {
            Vec(-515.0f, 0.0f, -15.0f, 1.0f), Vec(-520.0f, 0.0f, -35.0f, 1.0f),
            Vec(-515.0f, 0.0f, 15.0f, 1.0f), Vec(-520.0f, 0.0f, 35.0f, 1.0f),
        };
        f32 angles[2][2] = { { -0.62831855f, -0.62831855f }, { -2.5132742f, -2.5132742f } };
        Name motions[2][2] = {
            MakeName("ape_mng_tyo1_n"), MakeName("ape_mng_kushin1_n"),
            MakeName("ape_bka_rot_c"), MakeName("ape_mng_kiai1_n"),
        };
        for (s32 i = 0; i < self->team->count; ++i) {
            for (s32 j = 0; j < 2; ++j) {
                self->slot[i][j] = func_0025D6A4(self->models, D_00696690[j][self->team->id[i][j]].id);
                func_0025D878(self->models, self->slot[i][j], 1);
                Octaword_fromText(&temp, "default");
                self->actor[i][j] = func_0025DEA4(self->models, self->slot[i][j], temp);
                temp.a = D_00704650.a;
                temp.b = D_00704650.b;
                func_00275DD8(self->actor[i][j], temp);
                func_00276234(self->actor[i][j], positions[i][j]);
                func_00276598(self->actor[i][j], angles[i][j]);
                Actor *actor = self->actor[i][j];
                if (func_00276B68(actor, motions[i][j], 0, 0, 0.0f))
                    func_002767F4(actor);
                func_002773D4(actor, 0, 0);
                Actor *shown = self->actor[i][j];
                shown->scale = Vec4(2.0f, 2.0f, 2.0f, 1.0f);
                shown->height = 20.0f;
                func_002773BC(shown);
                /* matching device: copy both names whole; the two forms keep retail's order of the constant's address and its loads. */
                temp.key = D_00704670;
                __builtin_memcpy(&aux, &D_00704690, sizeof(aux));
                func_00277138(self->actor[i][j], aux, temp);
            }
        }
        func_0025B2AC(step);
        func_0025B208(step, 2, 0);
        break;
    }
    case 1:
        for (s32 i = 0; i < 2; ++i) {
            if (func_0038AA78(&D_00699D38[i], 0) == 5) {
                Name temp;
                Octaword_fromText(&temp, "COM3_NSYS_OK");
                func_00362178(temp);
                self->menu.slots.state[0] = -1;
                func_0025B284(step, 5);
                func_0025B208(step, 3, 0);
                break;
            }
        }
        break;
    case 2:
        func_0026CD6C(0.25f);
        func_0025B284(step, 4);
        break;
    case 3:
        func_0026CCF0(0.25f);
        func_0025B284(step, 4);
        break;
    case 4:
        if (!func_0026CC60())
            func_0025B2E0(step);
        break;
    case 5:
        for (s32 i = 0; i < 2; ++i) {
            for (s32 j = 0; j < 2; ++j) {
                self->names[i][j].release();
            }
        }
        func_0028EA44(&self->menu);
        func_00288530(3);
        func_0025B844(self);
        break;
    }
    for (s32 i = 0; i < self->team->count; ++i) {
        for (s32 j = 0; j < 2; ++j) {
            if (self->actor[i][j]) {
                func_00278014(self->actor[i][j]);
                func_002782D0(self->actor[i][j]);
                func_002782E0(self->actor[i][j]);
                func_00278550(self->actor[i][j]);
            }
        }
    }
    func_0028ED00(&self->menu);
}
