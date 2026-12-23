#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef float v4sf __attribute__((vector_size(16)));
/* matching device: pack floating-point lanes in pairs. */
static inline v4si Vec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return __builtin_mips5900_ppacw(zw, xy);
}
/* matching device: keep the final pack ahead of the call. */
static inline v4si Vec4a(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw, r;
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    __asm__("ppacw %0,%1,%2" : "=r"(r) : "r"(zw), "r"(xy));
    return r;
}
/* matching device: pack the low lane pair. */
static inline v4si Half(f32 x, f32 y)
{
    v4si r;
    __asm__("ppacw %0,%1,%2" : "=r"(r) : "r"(y), "r"(x));
    return r;
}
static inline v4si Pack(v4si zw, f32 x, f32 y)
{
    return __builtin_mips5900_ppacw(zw, Half(x, y));
}
static inline s128 Add(v4sf a, v4sf b)
{
    v4sf r;
    r = __builtin_mips5900_vadd(15, a, b, r);
    return (s128)r;
}
struct Step;
/* matching device: reduce the vector comparison to a scalar. */
static inline s32 Eq128(v4si a, v4si b)
{
    v4si t = __builtin_mips5900_pceqw(a, b);
    s32 r;
    __asm__("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(r) : "r"(t));
    return r;
}
struct Name {
    v4si a, b;
    bool operator==(const Name &o) const { return Eq128(a, o.a) && Eq128(b, o.b); }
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
struct Menu {
    u8 pad[0x84];
    s32 f2BC;
    u8 pad88[0xA0 - 0x88];
    s32 f2D8;
    u8 padA4[0xA8 - 0xA4];
    s32 f2E0;
};
struct List {
    u8 pad[0x90];
};
struct Snd {
    u8 pad0[0x10];
    Name name;
    s32 handle;
    bool playing;
    f32 volume;
    u8 pad3C[0x44 - 0x3C];
    bool f44;
    Name GetName() { return name; }
};
struct Obj {
    u8 pad0[0x238];
    Menu f238;
    u8 pad2E4[0x35C - 0x238 - sizeof(Menu)];
    u32 f35C;
    u32 f360;
    u8 pad364[0x4E0 - 0x364];
    f32 f4E0;
    u8 pad4E4[0x53C - 0x4E4];
    f32 f53C;
    u8 pad540[0x5E0 - 0x540];
    f32 f5E0;
    u8 pad5E4[0x740 - 0x5E4];
    v4si f740;
    v4si f750;
    u8 pad760[0x840 - 0x760];
    List f840;
    u8 pad8D0x[0x8D0 - 0x840 - sizeof(List)];
    s32 f8D0;
    u8 pad8D4[0x8E0 - 0x8D4];
    List f8E0;
    u8 pad970[0x9A0 - 0x8E0 - sizeof(List)];
    Snd *f9A0;
    s32 f9A4;
    void Camera(Step *) __asm__("func_002F955C");
    void Confirm(Step *) __asm__("func_002F8F04");
};
typedef void (Obj::*Handler)(Step *);
extern "C" {
extern s32 D_006354CC;
extern s32 D_00649DC4;
extern v4sf D_006961E0[];
extern Pad D_00699D38[];
s32 func_0025B1E0(Step *);
void func_0025B208(Step *, s32, s32);
void func_0025B284(Step *, s32);
void func_0025B2AC(Step *);
void func_0025B2E0(Step *);
void func_0025B844(Obj *);
void **func_0025B758(Obj *, const char *);
Obj *func_0055505C(Obj *, const char *, Handler, s32);
bool func_00288498(s32, s32, s32);
s32 func_002885D8(s32, const char *);
void func_00288530(s32);
void func_0028E758(Menu *, s32, s32, const char *, const char *, const char *);
void func_0028E96C(Menu *, s32, s32, const char *);
Item *func_0028EB48(Menu *, s32, s32);
void func_0028EA44(Menu *);
void func_0028ED00(Menu *);
s32 func_0037052C(s32);
void func_00362D14(s32, u8);
void func_00362C1C(s32);
s32 func_00362A4C(const char *, bool);
void func_00362C94(s32);
void func_00362DA4(s32, f32);
Name Octaword_fromText(const char *) throw();
s32 func_00362178(const Name &);
void func_00257800(List *, s32, s32, s32, s32);
void func_002579F8(List *, s32, s32, s128, v4si, s32, s32, const Name &);
void func_00257B88(List *, s32, v4si, f32);
s32 func_00257614(List *, s32, s32, s32);
void func_002578F0(List *);
void *func_00256F00(List *);
void func_002F9478(Obj *, bool);
void func_002580AC(List *);
void *func_0038AA78(Pad *, s32);
void func_0025AB24(void *, f32, f32);
void func_0026CD6C(f32);
void func_0026CCF0(f32);
s32 func_0026CC60(void);
void func_002F86B0(Obj *self, Step *step);
}
static inline void Se(const char *n)
{
    func_00362178(Octaword_fromText(n));
}
static inline void Stop(Snd *s)
{
    if ((u8)func_0037052C(s->handle)) {
        func_00362D14(s->handle, 0);
        func_00362C1C(s->handle);
        s->name = Octaword_fromText("");
    }
    s->playing = 0;
}
static inline void Start(Snd *t)
{
    func_00362C94(t->handle);
    func_00362DA4(t->handle, t->volume);
    t->playing = 1;
}
static inline void Play(Obj *self, const char *bgm)
{
    Snd *s = self->f9A0;
    Stop(s);
    {
        Snd *u = s;
        u->f44 = 0;
        u->name = Octaword_fromText(bgm);
        u->handle = func_00362A4C(bgm, 1);
        u->volume = 1.0f;
    }
    /* matching device: reserve the temporary name slot for this inline call. */
    Name hold;
    Start(self->f9A0);
}
void func_002F86B0(Obj *self, Step *step)
{
    switch (func_0025B1E0(step)) {
    case 0:
        func_0055505C(self, "Camera", &Obj::Camera, 0x10);
        if (!self->f9A0->playing || !(self->f9A0->GetName() == Octaword_fromText("m_4"))) {
            Play(self, "m_4");
        }
        {
            Snd *s = self->f9A0;
            if (s->volume < 1.0f) {
                func_0025AB24(s, 1.0f, 0.25f);
            }
        }
        func_00257800(&self->f8E0, 1, 5, 0, 0);
        func_0025B2AC(step);
        break;
    case 1: {
        /* matching device: reuse the sp+64 name slot for the default list item. */
        Name temp;

        Menu *m = &self->f238;
        s32 i;
#ifndef VERSION_SCPS_15096
        s32 n;
#endif
        v4si zero;
        func_00288498(1, 0x40, 0);
        func_00288498(3, 0x40, 8);
        func_002885D8(3, "menu_back");
        func_0028E758(m, 0, 3, "/minigame/apefist/static", "ui", "af_title");
        self->f238.f2BC = 2;
        self->f53C = 90.0f;
        func_0028E758(m, 1, 3, "/minigame/apefist/static", "ui", "af_title_botan");
        func_0028E96C(m, 2, 1, "play1");
        func_0028E96C(m, 3, 1, "play2");
        func_0028E96C(m, 4, 1, "sousa");
        func_0028E96C(m, 5, 1, "option");
        func_0028E96C(m, 6, 1, "play_stop");
#ifndef VERSION_SCPS_15096
        n = D_006354CC;
#endif
        for (i = 0; i < 5; i++) {
            Item *e = func_0028EB48(m, i + 2, 0);
#ifndef VERSION_SCPS_15096
            v4sf *row = &D_006961E0[n * 5 + i];
#endif
            {
                register v4si h asm("$15"); /* matching device: retain the zero pair in t7. */
                __asm__("ppacw %0,%1,%2" : "=r"(h) : "r"(0.0f), "r"(0.0f));
                zero = h;
            }
#ifdef VERSION_SCPS_15096
            s128 pos = Add((v4sf)Pack(zero, e->x, e->y), (v4sf)Pack(zero, 1.0f / 128.0f, 12.0f / (f32)D_00649DC4));
            if (i == 3) {
                v4sf offset = (v4sf)Pack(zero, -0.0546875f, 0.0f);
                pos = (s128)__builtin_mips5900_vsub(15, (v4sf)pos, offset, offset);
            }
            /* matching device: finish packing the scale before constructing the item name. */
            register v4si scale asm("s0") = Vec4(0.8f, 0.8f, 1.0f, 1.0f);
#else
            s128 pos = Add((v4sf)Pack(zero, e->x, e->y), (v4sf)Pack(zero, 1.0f / 128.0f, 12.0f / 448.0f));
            pos = Add((v4sf)pos, *row);
            v4si scale = Vec4a(0.8f, 0.8f, 1.0f, 1.0f);
#endif
            func_002579F8(&self->f8E0, 0, i, pos, scale, 0, 0, Octaword_fromText("default"));
        }
        func_00257B88(&self->f8E0, 1, __builtin_mips5900_ppacw(zero, zero), 0.5f);
        func_002F9478(self, 0);
        func_0028E758(m, 7, 1, "/minigame/apefist/static", "ui", "textbox_l");
        self->f238.f2D8 = 4;
        func_0028E758(m, 8, 1, "/minigame/apefist/static", "ui", "ui_botan01");
        func_0028E758(m, 9, 1, "/minigame/apefist/static", "ui", "ui_botan02");
        self->f35C |= 0x10;
        self->f360 |= 0x10;
        if (self->f9A4 == 0) {
            self->f238.f2E0 = 1;
        } else {
            self->f4E0 = self->f5E0;
        }
        self->f740 = Vec4(-99.48198f, 14.0f, -20.150753f, 0.0f);
        self->f750 = Vec4(-22.846893f, 38.850964f, -20.57368f, 0.0f);
        func_0025B2AC(step);
        func_0025B208(step, 5, 0);
        break;
    }
    case 2: {
        s32 i;
        for (i = 0; i < 2; i++) {
            if (func_00257614(&self->f8E0, i, 1, 0)) {
                Se("COM3_NSYS_Cursor");
                func_002F9478(self, 0);
                break;
            }
            Pair sel = *(Pair *)func_00256F00(&self->f8E0);
            Pad *p = &D_00699D38[i];
            if ((s32)func_0038AA78(p, 0) == 6 || ((s32)func_0038AA78(p, 0) == 5 && sel.b == 4)) {
                if ((s32)func_0038AA78(p, 0) == 6) {
                    func_00362178(Octaword_fromText("COM3_NSYS_Cansel"));
                } else {
                    func_00362178(Octaword_fromText("COM3_NSYS_OK"));
                }
                func_0025B284(step, 3);
                break;
            }
            if ((s32)func_0038AA78(&D_00699D38[i], 0) == 5) {
                func_00362178(Octaword_fromText("COM3_NSYS_OK"));
                self->f8D0 = 1;
                func_002F9478(self, 1);
                Pair cur = *(Pair *)func_00256F00(&self->f8E0);
                if (cur.b == 0 || cur.b == 3) {
                    func_0025AB24(self->f9A0, 0.0f, 0.25f);
                } else if (cur.b != 2) {
                    self->f238.f2E0 = -1;
                }
                func_0025B284(step, 8);
                func_0025B208(step, 6, 0);
                break;
            }
        }
        break;
    }
    case 3:
        func_0055505C(self, "Confirm", &Obj::Confirm, 0x10);
        func_0025B2AC(step);
        break;
    case 4:
        if (!func_0025B758(self, "Confirm")) {
            Pair sel = *(Pair *)func_00256F00(&self->f840);
            if (sel.a == 0) {
                self->f8D0 = 0;
                func_0025B284(step, 8);
            } else {
                func_0025B284(step, 2);
            }
        }
        break;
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
        func_002578F0(&self->f8E0);
        func_002580AC(&self->f840);
        func_0028EA44(&self->f238);
        func_00288530(3);
        func_00288530(1);
        func_0025B844(self);
        break;
    }
    func_0028ED00(&self->f238);
}
