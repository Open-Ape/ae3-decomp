/* matching device: omit the divisor guard for the fixed decimal divisors. */
/* The record table of the ape throw. */
#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

/* Pack four lanes. The zw pair stays a quadword until the final pack. */
static inline u128 Vec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy;
    u128 zw;
    /* matching device: pack the two low words of the coordinate pair. */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    /* matching device: pack the last two scalar lanes before interleaving. */
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (u128)__builtin_mips5900_ppacw((v4si)zw, xy);
}

/* Layout inferred from the step switch, menu slots and two-player score rows. */
struct Step;
struct Name { s128 a, b; };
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
    void stop(s32 slot) { state[slot] = 4; }
    void set(s32 slot, f32 value)
    {
        state[slot] = 0;
        frame[slot] = value;
    }
};
struct Menu {
    s32 head;
    Slots slots;
};
struct Entry { s32 id; u8 pad[24]; };
struct Record { f32 value; u16 pair[2]; };
struct Table { s32 count; u8 lit[5]; u8 pad[3]; Record rows[5]; };
struct Obj {
    u8 pad[0x238];
    Menu menu;
    u8 pad1[0x740 - 0x238 - sizeof(Menu)];
    u128 eye, target;
    s32 names[5][2];
    Obj *ColOf(s32 j) { return (Obj *)((char *)this + j * 4); }
    Obj *RowOf(s32 i) { return (Obj *)((char *)this + i * 8); }
    Table *table;
    Sound *sound;
    s32 timer;
    /* matching device: bind the camera member to its split function name. */
    void Camera(Step *) asm("func_003062C4");
};
typedef void (Obj::*Handler)(Step *);
extern "C" {
#ifdef VERSION_SCPS_15096
extern s32 D_00649DC4;
#endif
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
Name Octaword_fromText(const char *) throw();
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
void func_001E7510(void *, u128);
void func_001E7708(void *, u128);
void func_001E744C(void *, s32);
void func_001E7484(void *, s32);
void func_001E7490(void *, s32);
int sprintf(char *, const char *, ...);
void *func_005563B0(Obj *, const char *, Handler, s32);
s32 func_00370660(f32);
void func_001E4BC4(void *, f32, f32, f32, f32, f32, s32);
void func_0025AB24(Sound *, f32, f32);
u128 func_0044BD80(u128, s32, f32);
}

typedef long long v2di __attribute__((vector_size(16)));

/* The game's lane store, expanded in place. */
static inline u128 SetLane(u128 v, s32 index, f32 value)
{
    /* matching device: hold the lane mask in t7. */
    register v2di mask asm("$15") = (v2di)(u128)0xFFFFFFFF;
    v2di bits;
    /* matching device: only the low 32 bits of the transferred scalar are defined. */
    asm("pand %0,%1,%2" : "=r"(bits) : "r"(value), "r"(mask));
    /* matching device: rotate the value and the mask into the lane. */
    asm("nop\n\tnop\n\tnop\n\tmtsab %2,0\n\tqfsrv %0,%0,%0\n\tqfsrv %1,%1,%1"
        : "+r"(bits), "+r"(mask) : "r"(16 - index * 4));
    mask = __builtin_mips5900_pnor(mask, (v2di)(u128)0);
    return (u128)__builtin_mips5900_por(__builtin_mips5900_pand((v2di)v, mask), bits);
}

/* A reference to one lane of a vector. */
struct Lane {
    u128 *const vector;
#ifdef VERSION_SCPS_15096
    /* matching device: let the lane index stores move past the height load. */
    s32 index;
#else
    const s32 index;
#endif
    Lane(u128 *v, s32 i) : vector(v), index(i) {}
    operator f32() const
    {
        u128 word;
        /* matching device: the three nops before the shift amount belong to the game's lane helper. */
        asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(word) : "r"(index * 4), "r"(*vector));
        f32 value;
        /* matching device: read the low word as a scalar. */
        asm("sll %0,%1,0" : "=r"(value) : "r"(word));
        return value;
    }
    void operator=(f32 value) { u128 &q = *vector; q = func_0044BD80(q, index, value); }
    void replace(f32 value) { *vector = SetLane(*vector, index, value); }
};

struct Point {
    u128 q;
    Point(f32 x, f32 y) : q(Vec4(x, y, 0.0f, 0.0f)) {}
    Lane operator[](s32 i) { return Lane(&q, i); }
};

extern "C" void func_00305A2C(Obj *self, Step *step)
{
    switch (func_0025B1E0(step)) {
    case 0: {
        char text[64];
        func_005563B0(self, "Camera", &Obj::Camera, 16);
        func_00288498(3, 64, 0);
        func_0028E758(&self->menu, 1, 3, "/minigame/apethrow/static", "ui", "record");
        self->menu.slots.state[1] = 1;
        for (s32 i = 0; i < 5; ++i) {
            Record *row = &self->table->rows[i];
            s32 base = i * 6 + 2;
            s32 number = i + 1;
            sprintf(text, "and_%d", number);
            func_0028E96C(&self->menu, base, 1, text);
            for (s32 j = 0; j < 2; ++j) {
                sprintf(text, "ape_name%d", D_00696690[j][row->pair[j]].id);
                self->RowOf(i)->ColOf(j)->names[0][0] = func_001E8BE8("monkeytext", text, Octaword_fromText("default"));
                if (self->table->lit[i])
                    func_001E4BC4(func_003704E8(self->RowOf(i)->ColOf(j)->names[0][0]), 1.0f, 1.0f, 0.0f, 1.0f, 0.0f, 0);
                func_001E7708(func_003704E8(self->RowOf(i)->ColOf(j)->names[0][0]), Vec4(0.6f, 0.6f, 1.0f, 1.0f));
                func_001E744C(func_003704E8(self->RowOf(i)->ColOf(j)->names[0][0]), 1);
                func_001E7484(func_003704E8(self->RowOf(i)->ColOf(j)->names[0][0]), 1);
                func_001E7490(func_003704E8(self->RowOf(i)->ColOf(j)->names[0][0]), 0);
            }
            s32 points = (s32)(row->value * 100.0f);
            f32 digits[5];
            digits[0] = points / 10000;
            points %= 10000;
            digits[1] = points / 1000;
            points %= 1000;
            digits[2] = points / 100;
            points %= 100;
            digits[3] = points / 10;
            digits[4] = points % 10;
            ++base;
            bool visible = false;
            for (s32 j = 0; j < 5; ++j) {
                s32 slot = base + j;
                sprintf(text, "m%d_%d", number, 5 - j);
                func_0028E96C(&self->menu, slot, 1, text);
                if (digits[j] == 0.0f && j < 2 && !visible)
                    self->menu.slots.stop(slot);
                else {
                    self->menu.slots.set(slot, digits[j]);
                    visible = true;
                }
            }
        }
        func_0028E758(&self->menu, 0, 3, "/minigame/apethrow/static", "ui", "ui_botan01");
        self->menu.slots.state[0] = 1;
        self->eye = Vec4(-639.9236f, 6.0f, 292.30127f, 0.0f);
        self->target = Vec4(-573.6074f, 31.621994f, 254.29938f, 0.0f);
        self->timer = func_00370660(5.0f);
        Sound *s = self->sound;
        if (!s->playing) {
            const char *bgm = "s_0";
            if ((u8)func_0037052C(s->handle)) {
                func_00362D14(s->handle, 0);
                func_00362C1C(s->handle);
                s->name = Octaword_fromText("");
            }
            s->playing = false;
            s->flag = false;
            s->name = Octaword_fromText(bgm);
            s->handle = func_00362A4C(bgm, true);
            s->volume = 1.0f;
            Sound *t = self->sound;
            func_00362C94(t->handle);
            func_00362DA4(t->handle, t->volume);
            t->playing = true;
        }
        func_0025B2AC(step);
        func_0025B208(step, 2, 0);
        break;
    }
    case 1:
        if (func_0038AA78(D_00699D38, 0) == 5 || self->timer <= 0) {
            if (self->timer > 0)
                func_00362178(Octaword_fromText("COM3_NSYS_OK"));
            f32 time = 0.25f;
            func_0025AB24(self->sound, 0.0f, time);
            func_0025B284(step, 5);
            self->menu.slots.state[0] = -1;
            func_0025B208(step, 3, 0);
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
        for (s32 i = 0; i < 5; ++i) {
            if ((u8)func_0037052C(self->names[i][0]))
                func_001F0268(func_003704E8(self->names[i][0]));
            if ((u8)func_0037052C(self->names[i][1]))
                func_001F0268(func_003704E8(self->names[i][1]));
        }
        func_0028EA44(&self->menu);
        func_00288530(3);
        func_0025B844(self);
        return;
    }
    Menu *menu = &self->menu;
    func_0028ED00(menu);
    for (s32 i = 0; i < 5; ++i) {
        Item *item = func_0028EB48(menu, i * 6 + 2, 0);
        if (item) {
            Point p(item->x, item->y);
            p[0].replace(p[0] - 0.28125f);
#ifdef VERSION_SCPS_15096
            p[1] = p[1] + 4.0f / D_00649DC4;
#else
            p[1] = p[1] + 0.008928571f;
#endif
            func_001E7510(func_003704E8(self->names[i][0]), p.q);
            p = Point(item->x, item->y);
            p[0] = p[0] + 0.078125f;
#ifdef VERSION_SCPS_15096
            p[1] = p[1] + 4.0f / D_00649DC4;
#else
            p[1] = p[1] + 0.008928571f;
#endif
            func_001E7510(func_003704E8(self->names[i][1]), p.q);
        }
    }
}
