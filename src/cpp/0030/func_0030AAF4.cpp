/* The result screen of the two-player ape throw: the winning pair, its stars and its two actors. */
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
    u8 pad760[16];
    s128 eye, target;
    s32 pad790;
    Label names[2];
    void *models;
    s32 winner;
    Team *team;
    Sound *sound;
    /* matching device: bind the camera member to its split function name. */
    void Camera(Step *) asm("func_0030B410");
};
typedef void (Obj::*Handler)(Step *);
extern "C" {
extern Pad D_00699D38[];
extern Entry D_00696690[][8];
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
s32 func_00556710(Obj *, const char *, Handler, s32);
}

/* The names of the mark and the two motions: "ape_mark_default", "ape_nrm01_blue_b" and "ape_nrm01_b". */
extern "C" {
extern const Key D_00704780, D_007047A0, D_007047C0;
}

extern "C" void func_0030AAF4(Obj *self, Step *step)
{
    Name aux;
    char text[16];
    Name temp;
    s128 offsets[2];
    switch (func_0025B1E0(step)) {
    case 0: {
        Sound *s = self->sound;
        const char *bgm = "s_0";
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
        func_00556710(self, "Camera", &Obj::Camera, 16);
        func_00288498(3, 64, 0);
        Menu *menu = &self->menu;
        func_0028E758(menu, 0, 3, "/minigame/apethrow/static", "ui", "ui_botan01");
        self->menu.slots.state[0] = on;
        func_0028E758(menu, 1, 3, "/minigame/apethrow/static", "ui", "winner");
        self->menu.slots.state[1] = 2;
        func_0028E96C(menu, 2, 1, "win_sensyu");
        func_0028E96C(menu, 3, 1, "hanma");
        func_0028E96C(menu, 8, 1, "star1");
        self->menu.slots.play(8, 57.0f);
        func_0028E96C(menu, 9, 1, "star2");
        self->menu.slots.play(9, 57.0f);
        func_0028E96C(menu, 10, 1, "star3");
        self->menu.slots.play(10, 57.0f);
        func_0028E96C(menu, 11, 1, "star5");
        self->menu.slots.play(11, 57.0f);
        func_0028E96C(menu, 12, 1, "star6");
        self->menu.slots.play(12, 57.0f);
        func_0028E96C(menu, 13, 1, "star7");
        self->menu.slots.play(13, 57.0f);
        func_0028E96C(menu, 14, 1, "star8");
        self->menu.slots.play(14, 57.0f);
        for (s32 j = 0; j < 2; ++j) {
            self->names[j].release();
            sprintf(text, "ape_name%d", D_00696690[j][self->team->id[self->winner][j]].id);
            Octaword_fromText(&temp, "default");
            self->names[j].id = func_001E8BE8("monkeytext", text, temp);
            func_001E7708(self->names[j].text(), Vec4(0.6f, 0.6f, 1.0f, 1.0f));
            func_001E744C(self->names[j].text(), 1);
            func_001E7484(self->names[j].text(), 1);
            func_001E7490(self->names[j].text(), 0);
            offsets[0] = Vec4(0.125f, 0.78f, 0.0f, 0.0f);
            offsets[1] = Vec4(0.61f, 0.78f, 0.0f, 0.0f);
            func_001E7510(self->names[j].text(), offsets[j]);
        }
        if (!self->winner)
            func_0028E96C(menu, 4, 1, "play2");
        else
            func_0028E96C(menu, 4, 1, "play1");
        self->menu.slots.state[4] = 4;
        func_0025D55C(self->models, 0, 4);
        Vec positions[2][2] = {
            Vec(-520.0f, 0.0f, -30.0f, 1.0f), Vec(-520.0f, 0.0f, 30.0f, 1.0f),
            Vec(-520.0f, 0.0f, -30.0f, 1.0f), Vec(-520.0f, 0.0f, 30.0f, 1.0f),
        };
        f32 angles[2][2] = { { -0.62831855f, -2.1991148f }, { -0.62831855f, -2.1991148f } };
        Name motions[2][2] = {
            MakeName("ape_nrm_gmfnd_b"), MakeName("ape_nrm_gmfnd_b"),
            MakeName("ape_nrm_gmfnd_b"), MakeName("ape_nrm_gmfnd_b"),
        };
        s32 i = self->winner;
        for (s32 j = 0; j < 2; ++j) {
            self->slot[i][j] = func_0025D6A4(self->models, D_00696690[j][self->team->id[i][j]].id);
            func_0025D878(self->models, self->slot[i][j], 1);
            Octaword_fromText(&temp, "default");
            self->actor[i][j] = func_0025DEA4(self->models, self->slot[i][j], temp);
            temp.a = D_00704780.a;
            temp.b = D_00704780.b;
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
            temp.a = D_007047A0.a;
            temp.b = D_007047A0.b;
            aux.a = D_007047C0.a;
            aux.b = D_007047C0.b;
            func_00277138(self->actor[i][j], aux, temp);
        }
        func_0025B2AC(step);
        func_0025B208(step, 3, 0);
        break;
    }
    case 1:
        Octaword_fromText(&temp, "mini01_2player_result");
        func_00364818(temp);
        func_0025B2AC(step);
        break;
    case 2:
        for (s32 i = 0; i < 2; ++i) {
            if (func_0038AA78(&D_00699D38[i], 0) == 5) {
                Octaword_fromText(&temp, "COM3_NSYS_OK");
                func_00362178(temp);
                self->menu.slots.state[0] = -1;
                func_0025B284(step, 6);
                func_0025B208(step, 4, 0);
                break;
            }
        }
        break;
    case 3:
        func_0026CD6C(0.25f);
        func_0025B284(step, 5);
        break;
    case 4:
        func_0026CCF0(0.25f);
        func_0025B284(step, 5);
        break;
    case 5:
        if (!func_0026CC60())
            func_0025B2E0(step);
        break;
    case 6:
        for (s32 i = 0; i < 2; ++i) {
            self->names[i].release();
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
