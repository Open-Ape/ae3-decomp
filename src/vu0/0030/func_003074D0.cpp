#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef float v4sf __attribute__((vector_size(16)));

static inline v4si Vec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    /* matching device: pack the scalar lanes without a memory round trip. */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return __builtin_mips5900_ppacw(zw, xy);
}
// (x, y, 0, 0). The zero half is built first, as in retail.
static inline s128 Vec2(const f32 x, const f32 y)
{
    v4si xy, zw;
    /* matching device: as above, with the operands in the other order. */
    __asm__("ppacw %0,%2,%1" : "=r"(zw) : "r"(0.0f), "r"(0.0f));
    __asm__("ppacw %0,%2,%1" : "=r"(xy) : "r"(x), "r"(y));
    return (s128)__builtin_mips5900_ppacw(zw, xy);
}
static inline s128 Add(v4sf a, v4sf b)
{
    v4sf r;
    r = __builtin_mips5900_vadd(15, a, b, r);
    return (s128)r;
}

struct Step;
struct Name {
    s128 a, b;
};
struct Pair {
    s32 x, y;
};
struct Pad {
    u8 pad[0x10];
};
struct Item {
    u8 pad[0x10];
    f32 x;
    f32 y;
};
/* A menu: up to 32 animated layers. */
struct Layers {
    s32 group[32];
    s32 state[32];
    s32 flags[32];
    s32 index[32];
    f32 scale[32];
    f32 time[32];
    f32 next[32];
    f32 end[32];
    s32 a[32];
    s32 b[32];
    s32 getState(s32 i) { return state[i]; }
    void setState(s32 i, s32 v) { state[i] = v; }
    void setFlags(s32 i, s32 v) { flags[i] = v; }
    void addFlags(s32 i, s32 v) { flags[i] |= v; }
    void setTime(s32 i, f32 v) { time[i] = v; }
};
struct Menu {
    s32 key;
    Layers layers;
    s32 pad504;
};
struct Cursor {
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
/* The number of players and, for each of them, the chosen entry of both pages. */
struct Choice {
    s32 players;
    u16 entry[2][2];
};
/* One entry of a page: the number of the unlock flag and six ratings. */
struct Rating {
    s32 flag;
    f32 value[6];
};
struct Progress {
    u8 pad[0xCC];
    u8 unlocked[1];
};
struct Obj {
    u8 pad0[0x23C];
    Menu menu;
    Menu gauges[2];
    Menu others[2];
    u8 pad1B64[0x1B70 - 0x1B64];
    s128 eye;
    s128 target;
    Cursor cursors[2];
    s32 owned[2][4][2];
    s32 monitors[2][2];
    s32 page;
    s32 ready[2][2];
    f32 phase;
    Choice *choice;
    s32 accepted;
    Snd *snd;
    s32 opened;
    void Camera(Step *) __asm__("func_003084C0");
};
typedef void (Obj::*Handler)(Step *);

extern "C" {
#ifdef VERSION_SCPS_15096
extern s32 D_00649DC4;
#endif
extern Rating D_00696690[2][8];
extern Progress D_00649910;
extern Pad D_00699D38[];
/* matching device: several prototypes below differ from the definitions elsewhere. func_00556488 takes the name and
   the handler as they are passed here, vectors are s128, flags are s32 or bool, and func_00256F00, func_0028EB48 and
   func_003704E8 return typed pointers. Octaword_fromText has throw() so that no exception table is made. */
u32 func_0025B1E0(Step *);
void func_0025B208(Step *, s32, s32);
void func_0025B284(Step *, s32);
void func_0025B2AC(Step *);
void func_0025B2E0(Step *);
void func_0025B844(Obj *);
void *func_00556488(Obj *, const char *, Handler, s32);
void func_00256DA4(Cursor *, s32, s32, s32, s32);
void func_00256EE0(Cursor *, s32, s32);
Pair *func_00256F00(Cursor *);
void func_00256F90(Cursor *, s32, s32, s32);
void func_00256FB0(Cursor *, s32);
s32 func_002570A0(Cursor *, s32, s32, s32);
bool func_00288498(s32, s32, s32);
void func_00288530(s32);
void func_0028E758(Menu *, s32, s32, const char *, const char *, const char *);
void func_0028E96C(Menu *, s32, s32, const char *);
Item *func_0028EB48(Menu *, s32, s32);
void func_0028EA44(Menu *);
void func_0028ED00(Menu *);
s32 func_0037052C(s32);
void *func_003704E8(s32);
void func_001F0268(void *);
void func_001E7510(void *, s128);
void func_00362D14(s32, s32);
void func_00362C1C(s32);
s32 func_00362A4C(const char *, s32);
void func_00362C94(s32);
void func_00362DA4(s32, f32);
Name Octaword_fromText(const char *) throw();
s32 func_00362178(const Name &);
void func_00306AB0(Obj *, s32);
void func_00306F2C(Obj *, s32, bool);
void func_0030740C(Obj *, s32, s32);
void *func_0038AA78(Pad *, s32);
void func_0025AB24(void *, f32, f32);
void func_0026CD6C(f32);
void func_0026CCF0(f32);
s32 func_0026CC60(void);
void func_003074D0(Obj *self, Step *step);
}

// Entries are numbered from left to right, two per row.
static inline bool IsOdd(u16 entry)
{
    return entry & 1;
}
static inline bool Same(u16 a, u16 b)
{
    return a == b;
}

// Destroys a monitor. (Taking a pointer keeps the address computation in the loop, as in retail.)
static inline void Drop(s32 *monitor)
{
    if ((u8)func_0037052C(*monitor)) {
        func_001F0268(func_003704E8(*monitor));
    }
}

// Fades the music and leaves the menu.
static inline void Leave(Obj *self, Step *step, s32 accepted, f32 time)
{
    Snd *s = self->snd;
    self->accepted = accepted;
    func_0025AB24(s, 0.0f, time);
    func_0025B284(step, 8);
    func_0025B208(step, 6, 0);
}

void func_003074D0(Obj *self, Step *step)
{
    u16 column, row;

    switch (func_0025B1E0(step)) {
    case 0: {
        func_00556488(self, "Camera", &Obj::Camera, 0x10);
        for (s32 i = 0; i < 8; i++) {
            if (D_00649910.unlocked[D_00696690[0][i].flag] || i < 2) {
                self->owned[0][0][i] = 1;
            } else {
                self->owned[0][0][i] = 0;
            }
            if (D_00649910.unlocked[D_00696690[1][i].flag] || i < 2) {
                self->owned[1][0][i] = 1;
            } else {
                self->owned[1][0][i] = 0;
            }
        }
        func_00256DA4(&self->cursors[0], 2, 4, 0, 0);
        func_00256DA4(&self->cursors[1], 2, 4, 0, 0);
        self->phase = 0.0f;
        func_00288498(3, 0x40, 0);
        func_00288498(5, 0x40, 0);
        func_00288498(4, 0x40, 0);
        func_0028E758(&self->menu, 0, 3, "/minigame/apethrow/static", "ui", "ui_botan02");
        self->menu.layers.time[0] = self->menu.layers.end[0];
        func_0028E758(&self->menu, 3, 3, "/minigame/apethrow/static", "ui", "cursor");
        self->menu.layers.state[3] = 4;
        func_0028E96C(&self->menu, 4, 3, "cur_1");
        self->menu.layers.state[4] = 4;
        func_0028E96C(&self->menu, 5, 3, "cur_2");
        self->menu.layers.state[5] = 4;
        func_0028E758(&self->menu, 6, 3, "/minigame/apethrow/static", "ui", "play_hukidashi");
        self->menu.layers.state[6] = 2;
        self->menu.layers.time[6] = 0.0f;
        self->menu.layers.next[6] = 30.0f;
        func_0028E96C(&self->menu, 7, 6, "play_1");
        self->menu.layers.state[7] = 4;
        func_0028E96C(&self->menu, 8, 6, "play1_base");
        self->menu.layers.state[8] = 4;
        func_0028E96C(&self->menu, 9, 6, "play_2");
        self->menu.layers.state[9] = 4;
        func_0028E96C(&self->menu, 10, 6, "play2_base");
        self->menu.layers.state[10] = 4;
        func_0028E758(&self->menu, 1, 5, "/minigame/apethrow/static", "ui", "sensyu_title");
        self->menu.layers.state[1] = 4;
        self->menu.layers.end[1] = 30.0f;
        func_0028E758(&self->menu, 2, 4, "/minigame/apethrow/static", "ui", "title_hanma");
        self->menu.layers.state[2] = 4;
        self->menu.layers.end[2] = 30.0f;
        func_0028E758(&self->gauges[0], 0, 5, "/minigame/apethrow/static", "ui", "pram");
        self->gauges[0].layers.state[0] = 4;
        func_0028E758(&self->gauges[1], 0, 4, "/minigame/apethrow/static", "ui", "pram_hanma");
        self->gauges[1].layers.state[0] = 4;

        const char *athlete[10] = {
            "sensyu_l1", "|play_1|play_1", "power_1", "balance_1", "stamina_1",
            "sensyu_l2", "|play_2|play_2", "power_2", "balance_2", "stamina_2",
        };
        const char *hammer[10] = {
            "hanma_l1", "|play_1|play_1", "omosa_1", "stamina_1", "konjyou_1",
            "hanma_l2", "|play_2|play_2", "omosa_2", "stamina_2", "konjyou_2",
        };
        for (s32 i = 0; i < 10; i++) {
            func_0028E96C(&self->gauges[0], i + 1, 0, athlete[i]);
            self->gauges[0].layers.setState(i + 1, 4);
            self->gauges[0].layers.setFlags(i + 1, 0);
            func_0028E96C(&self->gauges[1], i + 1, 0, hammer[i]);
            self->gauges[1].layers.setState(i + 1, 4);
            self->gauges[1].layers.setFlags(i + 1, 0);
            if (i == 0 || i == 5) {
                self->gauges[0].layers.setState(i + 1, 4);
                self->gauges[0].layers.addFlags(i + 1, 2);
                self->gauges[0].layers.setTime(i + 1, 30.0f);
                self->gauges[1].layers.setState(i + 1, 4);
                self->gauges[1].layers.addFlags(i + 1, 2);
                self->gauges[1].layers.setTime(i + 1, 30.0f);
            } else if (i == 1 || i == 6) {
                self->gauges[0].layers.setState(i + 1, 4);
                self->gauges[1].layers.setState(i + 1, 4);
            } else {
                self->gauges[0].layers.setState(i + 1, 4);
                self->gauges[0].layers.addFlags(i + 1, 4);
                self->gauges[0].layers.setTime(i + 1, 100.0f);
                self->gauges[1].layers.setState(i + 1, 4);
                self->gauges[1].layers.addFlags(i + 1, 4);
                self->gauges[1].layers.setTime(i + 1, 100.0f);
            }
        }
        func_0028E758(&self->others[0], 0, 5, "/minigame/apethrow/static", "ui", "sensyu_small");
        self->others[0].layers.state[0] = 4;
        self->others[0].layers.time[0] = 30.0f;
        func_0028E758(&self->others[1], 0, 4, "/minigame/apethrow/static", "ui", "hanma_small");
        self->others[1].layers.state[0] = 4;

        const char *athletes[8] = {
            "sensyu_1", "sensyu_5", "sensyu_2", "sensyu_6", "sensyu_3", "sensyu_7", "sensyu_4", "sensyu_8",
        };
        const char *hammers[8] = {
            "hanma_1", "hanma_5", "hanma_2", "hanma_6", "hanma_3", "hanma_7", "hanma_4", "hanma_8",
        };
        for (s32 i = 0; i < 8; i++) {
            func_0028E96C(&self->others[0], i + 1, 0, athletes[i]);
            self->others[0].layers.setState(i + 1, 0);
            self->others[0].layers.setFlags(i + 1, 2);
            func_0028E96C(&self->others[1], i + 1, 0, hammers[i]);
            self->others[1].layers.setState(i + 1, 0);
            self->others[1].layers.setFlags(i + 1, 2);
        }
        self->opened = 0;
        self->ready[0][0] = 0;
        self->ready[1][0] = 0;
        if (self->choice->players == 2) {
            self->ready[0][1] = 0;
            self->ready[1][1] = 0;
        } else {
            self->ready[0][1] = 1;
            self->ready[1][1] = 1;
        }
        {
            Snd *s = self->snd;
            const char *bgm = "j_9";

            if ((u8)func_0037052C(s->handle)) {
                func_00362D14(s->handle, 0);
                func_00362C1C(s->handle);
                s->name = Octaword_fromText("");
            }
            s->playing = 0;
            s->f44 = 0;
            s->name = Octaword_fromText(bgm);
            s->handle = func_00362A4C(bgm, 1);
            s->volume = 1.0f;
            {
                Snd *t = self->snd;

                func_00362C94(t->handle);
                func_00362DA4(t->handle, t->volume);
                t->playing = 1;
            }
        }
        while (0) { /* matching device: block boundary before the call */
        }
        func_0025B2AC(step);
        break;
    }
    case 1:
        self->eye = Vec2(-600.0f, 30.0f);
        self->target = Vec2(-520.0f, 20.0f);
        // When both players hold the same entry, the second one moves to the other column.
        if (Same(self->choice->entry[1][0], self->choice->entry[0][0]) && self->choice->players == 2) {
            s32 entry = self->choice->entry[1][0];

            self->choice->entry[1][0] = IsOdd(self->choice->entry[0][0]) ? entry & ~1 : entry | 1;
        }
        {
            u16 entry = self->choice->entry[0][0];

            column = entry & 1;
            row = entry >> 1;
            func_00256EE0(&self->cursors[0], column, row);
        }
        {
            u16 entry = self->choice->entry[1][0];

            column = entry & 1;
            row = entry >> 1;
            func_00256EE0(&self->cursors[1], column, row);
        }
        self->page = 0;
        func_0030740C(self, 0, 0);
        func_00306AB0(self, self->page);
        func_00306F2C(self, self->page, 1);
        self->menu.layers.setState(7, 3);
        self->menu.layers.setTime(7, 0.0f);
        self->menu.layers.setState(8, 3);
        self->menu.layers.setTime(8, 0.0f);
        if (self->choice->players == 2) {
            self->menu.layers.setState(9, 3);
            self->menu.layers.setTime(9, 0.0f);
            self->menu.layers.setState(10, 3);
            self->menu.layers.setTime(10, 0.0f);
        }
        func_0025B284(step, 3);
        if (self->opened == 0) {
            func_0025B208(step, 5, 0);
            self->opened = 1;
        }
        break;
    case 2:
        self->eye = Vec2(-600.0f, 30.0f);
        self->target = Vec2(-520.0f, 20.0f);
        // When both players hold the same entry, the second one moves to the other column.
        if (Same(self->choice->entry[1][1], self->choice->entry[0][1]) && self->choice->players == 2) {
            s32 entry = self->choice->entry[1][1];

            self->choice->entry[1][1] = IsOdd(self->choice->entry[0][1]) ? entry & ~1 : entry | 1;
        }
        {
            u16 entry = self->choice->entry[0][1];

            column = entry & 1;
            row = entry >> 1;
            func_00256EE0(&self->cursors[0], column, row);
        }
        {
            u16 entry = self->choice->entry[1][1];

            column = entry & 1;
            row = entry >> 1;
            func_00256EE0(&self->cursors[1], column, row);
        }
        self->page = 1;
        func_0030740C(self, 1, 0);
        func_00306AB0(self, self->page);
        func_00306F2C(self, self->page, 1);
        func_0025B284(step, 3);
        break;
    case 3:
        if (self->others[self->page].layers.getState(0) == 0) {
            self->menu.layers.state[4] = 0;
            if (self->choice->players == 2) {
                self->menu.layers.state[5] = 0;
            }
            func_0025B2AC(step);
        }
        break;
    case 4: {
        Pair cell;
        bool changed;

        for (s32 i = 0; i < self->choice->players; i++) {
            if (self->choice->players == 2) {
                cell = *func_00256F00(&self->cursors[1 - i]);
                func_00256FB0(&self->cursors[i], 0);
                func_00256F90(&self->cursors[i], cell.x, cell.y, -3);
            }
            if (self->ready[self->page][i] == 0) {
                if (func_002570A0(&self->cursors[i], i, 2, 0)) {
                    func_00362178(Octaword_fromText("COM3_NSYS_Cursor"));
                    func_00306AB0(self, self->page);
                }
            }
            if ((s32)func_0038AA78(&D_00699D38[i], 0) == 6) {
                func_00362178(Octaword_fromText("COM3_NSYS_Cansel"));
                (&self->ready[0][0])[self->page * 2 + i]--;
            } else if ((s32)func_0038AA78(&D_00699D38[i], 0) == 5 && self->ready[self->page][i] == 0) {
                cell = *func_00256F00(&self->cursors[i]);
                if (self->owned[self->page][cell.y][cell.x]) {
                    func_00362178(Octaword_fromText("COM3_NSYS_OK"));
                    self->choice->entry[i][self->page] = cell.x + cell.y * 2;
                    self->ready[self->page][i] = 1;
                } else {
                    func_00362178(Octaword_fromText("COM3_NSYS_Invalid"));
                }
            }
        }
        changed = false;
        if (self->ready[self->page][0] < 0 || self->ready[self->page][1] < 0) {
            changed = true;
            if (self->page == 0) {
                Leave(self, step, 0, 0.25f);
            } else {
                if (self->ready[self->page][0] < 0) {
                    self->ready[0][0] = 0;
                    self->ready[1][0] = 0;
                } else {
                    self->ready[0][1] = 0;
                    self->ready[1][1] = 0;
                }
                func_0025B284(step, 1);
            }
        } else if (self->ready[self->page][0] == 1 && self->ready[self->page][1] == 1) {
            changed = true;
            if (self->page == 0) {
                func_0025B284(step, 2);
            } else {
                self->menu.layers.state[0] = -1;
                Leave(self, step, 1, 0.25f);
            }
        }
        if (changed) {
            self->gauges[self->page].layers.setTime(0, 30.0f);
            func_0030740C(self, self->page, 1);
            self->menu.layers.state[4] = 4;
            self->menu.layers.state[5] = 4;
        }
        func_00306F2C(self, self->page, 0);
        break;
    }
    case 5:
        func_0026CD6C(0.25f);
        func_0025B284(step, 7);
        break;
    case 6:
        func_0026CCF0(0.25f);
        func_0025B284(step, 7);
        break;
    case 7:
        if (!func_0026CC60()) {
            func_0025B2E0(step);
        }
        break;
    case 8:
        for (s32 i = 0; i < 2; i++) {
            for (s32 j = 0; j < 2; j++) {
                Drop(&self->monitors[j][i]);
            }
        }
        func_0028EA44(&self->menu);
        for (s32 i = 0; i < 2; i++) {
            func_0028EA44(&self->gauges[i]);
            func_0028EA44(&self->others[i]);
        }
        func_00288530(3);
        func_00288530(5);
        func_00288530(4);
        func_0025B844(self);
        return;
    }

    func_0028ED00(&self->menu);
    for (s32 i = 0; i < 2; i++) {
        func_0028ED00(&self->gauges[i]);
        func_0028ED00(&self->others[i]);
    }
#ifdef VERSION_SCPS_15096
    v4si offset = Vec4(16.0f / 512.0f, 156.0f / D_00649DC4, 0.0f, 0.0f);
#else
    v4si offset = Vec4(16.0f / 512.0f, 0.34821424f, 0.0f, 0.0f);
#endif
    for (s32 i = 0; i < 2; i++) {
        if ((u8)func_0037052C(self->monitors[0][i])) {
            Item *e = func_0028EB48(&self->gauges[i], 2, 0);
            s128 pos = Add((v4sf)Vec4(e->x, e->y, 0.0f, 0.0f), (v4sf)offset);

            func_001E7510(func_003704E8(self->monitors[0][i]), pos);
        }
        if ((u8)func_0037052C(self->monitors[1][i])) {
            Item *e = func_0028EB48(&self->gauges[i], 7, 0);
            s128 pos = Add((v4sf)Vec4(e->x, e->y, 0.0f, 0.0f), (v4sf)offset);

            func_001E7510(func_003704E8(self->monitors[1][i]), pos);
        }
    }
}
