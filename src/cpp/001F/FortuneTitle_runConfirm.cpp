#include "common.h"
#ifdef U8
#define FLAG u8
#else
#define FLAG bool
#endif
#ifndef S
#define S 7
#endif
#ifndef M
#define M 0
#endif
#ifndef F
#define F 0
#endif
#ifndef R
#define R 3
#endif
#ifndef T1
#define T1 void
#endif
#ifndef T2
#define T2 void
#endif
#ifndef T3
#define T3 s32
#endif
#ifndef T4
#define T4 void
#endif
#ifndef T5
#define T5 void
#endif
#ifndef W
#define W 1
#endif
#ifndef V
#define V 0
#endif
#ifndef G
#define G 17
#endif
#ifndef JC
#define JC step
#endif

typedef int v4si __attribute__((vector_size(16)));

struct Vec {
    v4si v;
    Vec(f32 x, f32 y, f32 z = 0.0f, f32 w = 0.0f)
    {
        v4si xy, zw;
#if R == 1
        __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
        __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
#elif R == 2
        __asm__("ppacw %0,%2,%1" : "=r"(zw) : "r"(z), "r"(w));
        __asm__("ppacw %0,%2,%1" : "=r"(xy) : "r"(x), "r"(y));
#elif R == 3
        __asm__("ppacw %0,%2,%1" : "=r"(xy) : "r"(x), "r"(y));
        __asm__("ppacw %0,%2,%1" : "=r"(zw) : "r"(z), "r"(w));
#else
        __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
        __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
#endif
        v = __builtin_mips5900_ppacw(zw, xy);
    }
    ~Vec() {}
    operator v4si() const { return v; }
};
struct Name {
    char s[32];
} __attribute__((aligned(16)));
static const Name kFortune = { "fortune" };
struct Pair {
    s32 a, b;
};
struct Step {
    virtual void v0();
    virtual void v1();
};
struct Sub {
    s32 f4;
    s32 f8;
    s32 fC;
    f32 f10;
    f32 f14;
    s32 pad18[3];
    f32 f24;
    s32 f28;
    f32 f2C;
    s32 pad30[(0x74 - 0x30) / 4];
    s32 col[4];
    u8 f84;
    u8 f85;
};
struct Sprite {
    s32 f0;
    Sub sub;
};
struct Menu {
    u8 pad[0x90];
};
struct Pad {
    u8 pad[0x10];
};
struct Obj {
    u8 pad0[0x2D4];
    s32 f2D4;
    u8 pad2D8[0x4E4 - 0x2D8];
    f32 f4E4;
    u8 pad4E8[0x740 - 0x4E8];
    s32 f740;
    u8 pad744[0x760 - 0x744];
    Sprite *f760;
    Sprite *f764;
#ifdef BF
    u32 f768 : 8;
    u32 pad769 : 24;
    u32 pad76C;
#else
    FLAG f768;
    u8 pad769[0x770 - 0x769];
#endif
    Menu f770;
    f32 f800;
    f32 f804;
    f32 f808;
    u8 pad80C[0x830 - 0x80C];
    void *f830;
    FLAG f834;
    u8 pad835[0x858 - 0x835];
    s32 f858;
};
extern "C" {
extern f32 game_pictureRate;
extern s32 pictureHeight;
extern Pad menuKeys[];
u32 Task_getStep(Step *);
void Task_pushStep(Step *, s32, s32);
void Task_setStep(Step *, s32);
void Task_nextStep(Step *);
void Task_popStep(Step *);
Sprite *spriteLayers_newSprite(s32);
T3 spriteLayers_addTexture(s32, const char *);
s32 spriteLayers_findTexture(s32, const char *);
T4 Sprite_setTexture(Sprite *, s32, s32, s32);
void Sprite_setRect(Sprite *, f32, f32, f32, f32);
T5 Sprite_setPriority(Sprite *, s32, u8);
T1 YesNoMenu_open(Menu *, s32, s32, v4si) throw();
T2 YesNoMenu_setQuestion(Menu *, v4si, v4si, const char *, const char *, const Name &) throw();
s32 YesNoMenu_update(Menu *, s32, s32, s32, s32);
Name Octaword_fromText(const char *) throw();
void sound_play(const Name &);
void *CursorGrid_getPlace(Menu *);
void *MenuKeys_get(Pad *, s32);
void YesNoMenu_close(Menu *);
void MenuMusic_fadeTo(void *, f32, f32);
void CursorGrid_setPlace(Menu *, s32, s32);
void *SHandle_h2p(s32);
#ifndef RT
#define RT 0
#endif
#if RT & 1
s32 TextLabel_fadeTint(void *, f32, f32, f32, f32, f32, s32);
#else
void TextLabel_fadeTint(void *, f32, f32, f32, f32, f32, s32);
#endif
#if RT & 2
s32 TextLabel_fadeShade(void *, f32, f32, f32, f32, f32, s32);
#else
void TextLabel_fadeShade(void *, f32, f32, f32, f32, f32, s32);
#endif
void screenFade_fromBlack(f32);
void screenFade_toBlack(f32);
s32 screenFade_isBusy(void);
void FortuneTitle_runConfirm(Obj *self, Step *step);
}

static inline void SetOpen(Obj *self, s32 on)
{
    self->f768 = on;
}
static inline void SetOpenL(Obj *self, s64 on)
{
    self->f768 = on;
}
static inline void Scale(Sprite *s)
{
    s->sub.f24 = s->sub.f24 * (f32)pictureHeight * 0.0022321427f;
    s->sub.f2C = s->sub.f2C * (f32)pictureHeight * 0.0022321427f;
}
static inline void Colour(void *mon, f32 r, f32 g, f32 b, f32 a, f32 t)
{
    TextLabel_fadeTint(mon, r, g, b, a, t, 2);
    TextLabel_fadeShade(mon, r, g, b, a, t, 2);
}
static inline void ColourR(void *mon, const f32 &r, const f32 &g, const f32 &b, const f32 &a, const f32 &t)
{
    TextLabel_fadeTint(mon, r, g, b, a, t, 2);
    TextLabel_fadeShade(mon, r, g, b, a, t, 2);
}
static inline void ColourV(void *mon, f32 r, f32 g, f32 b, f32 a, f32 t)
{
    f32 c[5];
    c[0] = r; c[1] = g; c[2] = b; c[3] = a; c[4] = t;
    TextLabel_fadeTint(mon, c[0], c[1], c[2], c[3], c[4], 2);
    TextLabel_fadeShade(mon, c[0], c[1], c[2], c[3], c[4], 2);
}
static inline void Fade(Obj *self, f32 from, f32 to, f32 time)
{
    self->f800 = from;
    self->f804 = time;
    self->f808 = (to - from) / (game_pictureRate * time);
}
static inline void Fade4(Obj *self, f32 from, f32 to, f32 time)
{
    f32 step = (to - from) / (game_pictureRate * time);
    self->f804 = time;
    self->f800 = from;
    self->f808 = step;
}
static inline void Open(Menu *m, const v4si &a, const v4si &b, const char *s1, const char *s2, const Name &name)
{
    YesNoMenu_setQuestion(m, a, b, s1, s2, Name(name));
}
static inline void Open2(Menu *m, const v4si &a, const v4si &b, const char *s1, const char *s2, Name name)
{
    YesNoMenu_setQuestion(m, a, b, s1, s2, name);
}
static inline void Open3(Menu *m, v4si a, v4si b, const char *s1, const char *s2, const Name &name)
{
    YesNoMenu_setQuestion(m, a, b, s1, s2, Name(name));
}
static inline void Start13(Obj *self, const v4si &v)
{
    self->f768 = 1;
    self->f740 = 1;
    YesNoMenu_open(&self->f770, 3, 1, v);
}
static inline void Start14(Obj *self, const v4si &v)
{
    self->f740 = 1;
    self->f768 = 1;
    YesNoMenu_open(&self->f770, 3, 1, v);
}
static inline void Start15(Obj *self, const v4si &v)
{
    SetOpen(self, 1);
    self->f740 = 1;
    YesNoMenu_open(&self->f770, 3, 1, v);
}
static inline void Start(Obj *self, const Vec &v)
{
    self->f740 = 1;
    self->f768 = 1;
    YesNoMenu_open(&self->f770, 3, 1, v);
}
static inline void Start4(Obj *self, const v4si &v)
{
    self->f740 = 1;
    self->f768 = 1;
    YesNoMenu_open(&self->f770, 3, 1, v);
}

/* Asks whether the player wants to leave the fortune telling, with a window that fades in and out. */
void FortuneTitle_runConfirm(Obj *self, Step *step)
{
#if G
#if G & 1
    s32 on = 1;
#elif G & 2
    bool on = true;
#elif G & 4
    u8 on = 1;
#endif
#endif
#if defined(H)
#if H & 1
    f32 one, zero;
#endif
#if H & 2
    f32 one = 1.0f, zero = 0.0f;
#endif
#if H & 8
    f32 one = 1.0f;
#endif
#endif
    switch (Task_getStep(step)) {
    case 0: {
        void *mon;

#if G & 16
        self->f768 = on;
        self->f740 = on;
        YesNoMenu_open(&self->f770, 3, 1, Vec(0.0f, -8.0f / (f32)pictureHeight));
#elif G
        self->f740 = on;
        self->f768 = on;
        YesNoMenu_open(&self->f770, 3, 1, Vec(0.0f, -8.0f / (f32)pictureHeight));
#elif V == 1
        Vec a(0.0f, -8.0f / (f32)pictureHeight);
        self->f740 = 1;
        self->f768 = 1;
        YesNoMenu_open(&self->f770, 3, 1, a);
#elif V == 3
        Start(self, Vec(0.0f, -8.0f / (f32)pictureHeight));
#elif V == 4
        Start4(self, Vec(0.0f, -8.0f / (f32)pictureHeight));
#elif V == 5
        v4si a = Vec(0.0f, -8.0f / (f32)pictureHeight);
        self->f740 = 1;
        self->f768 = 1;
        YesNoMenu_open(&self->f770, 3, 1, a);
#elif V == 2
        f32 y = -8.0f / (f32)pictureHeight;
        self->f740 = 1;
        self->f768 = 1;
        YesNoMenu_open(&self->f770, 3, 1, Vec(0.0f, y));
#elif V == 6
        self->f768 = 1;
        self->f740 = 1;
        YesNoMenu_open(&self->f770, 3, 1, Vec(0.0f, -8.0f / (f32)pictureHeight));
#elif V == 8
        SetOpen(self, 1);
        self->f740 = 1;
        YesNoMenu_open(&self->f770, 3, 1, Vec(0.0f, -8.0f / (f32)pictureHeight));
#elif V == 9
        self->f740 = 1;
        SetOpen(self, 1);
        YesNoMenu_open(&self->f770, 3, 1, Vec(0.0f, -8.0f / (f32)pictureHeight));
#elif V == 11
        SetOpenL(self, 1);
        self->f740 = 1;
        YesNoMenu_open(&self->f770, 3, 1, Vec(0.0f, -8.0f / (f32)pictureHeight));
#elif V == 12
        self->f740 = 1;
        SetOpenL(self, 1);
        YesNoMenu_open(&self->f770, 3, 1, Vec(0.0f, -8.0f / (f32)pictureHeight));
#elif V == 13
        Start13(self, Vec(0.0f, -8.0f / (f32)pictureHeight));
#elif V == 14
        Start14(self, Vec(0.0f, -8.0f / (f32)pictureHeight));
#elif V == 15
        Start15(self, Vec(0.0f, -8.0f / (f32)pictureHeight));
#elif V == 7
        self->f768 = true;
        self->f740 = self->f768;
        YesNoMenu_open(&self->f770, 3, 1, Vec(0.0f, -8.0f / (f32)pictureHeight));
#else
        self->f740 = 1;
        self->f768 = 1;
        YesNoMenu_open(&self->f770, 3, 1, Vec(0.0f, -8.0f / (f32)pictureHeight));
#endif
#if W == 1
#ifdef VERSION_SCPS_15096
        Open(&self->f770, Vec(0.095703125f, 304.0f / (f32)pictureHeight), Vec(0.0f, 0.0f), "fortune_text", "fortune_exit",
             kFortune);
#else
        Open(&self->f770, Vec(0.095703125f, 0.67857134f), Vec(0.0f, 0.0f), "fortune_text", "fortune_exit", kFortune);
#endif
#elif W == 2
        Open2(&self->f770, Vec(0.095703125f, 0.67857134f), Vec(0.0f, 0.0f), "fortune_text", "fortune_exit", kFortune);
#elif W == 3
        Open3(&self->f770, Vec(0.095703125f, 0.67857134f), Vec(0.0f, 0.0f), "fortune_text", "fortune_exit", kFortune);
#else
        YesNoMenu_setQuestion(&self->f770, Vec(0.095703125f, 0.67857134f), Vec(0.0f, 0.0f), "fortune_text", "fortune_exit",
                      Name(kFortune));
#endif
        self->f764 = spriteLayers_newSprite(3);
        spriteLayers_addTexture(3, "window");
        Sprite_setTexture(self->f764, spriteLayers_findTexture(3, "window"), -1, -1);
#if S == 1
        Scale(self->f764);
        self->f764->sub.f4 &= ~2;
        self->f764->sub.f10 = 0.0703125f;
        self->f764->sub.f14 = 0.6428571f;
        Sprite_setPriority(self->f764, 6, 1);
#elif S == 2
        {
            Sprite *s = self->f764;
            Scale(s);
            s->sub.f4 &= ~2;
            s->sub.f10 = 0.0703125f;
            s->sub.f14 = 0.6428571f;
            Sprite_setPriority(s, 6, 1);
        }
#elif S == 7 || S == 8 || S == 9
        {
            Sprite *s = self->f764;
#if S == 7
#ifndef VERSION_SCPS_15096
            s->sub.f24 = s->sub.f24 * (f32)pictureHeight * 0.0022321427f;
            s->sub.f2C = s->sub.f2C * (f32)pictureHeight * 0.0022321427f;
#endif
            s->sub.f10 = 0.0703125f;
            s->sub.f14 = 0.6428571f;
            s->sub.f4 &= ~2;
#elif S == 8
            s->sub.f10 = 0.0703125f;
            s->sub.f14 = 0.6428571f;
            s->sub.f24 = s->sub.f24 * (f32)pictureHeight * 0.0022321427f;
            s->sub.f2C = s->sub.f2C * (f32)pictureHeight * 0.0022321427f;
            s->sub.f4 &= ~2;
#else
            s->sub.f10 = 0.0703125f;
            s->sub.f14 = 0.6428571f;
            s->sub.f4 &= ~2;
            s->sub.f24 = s->sub.f24 * (f32)pictureHeight * 0.0022321427f;
            s->sub.f2C = s->sub.f2C * (f32)pictureHeight * 0.0022321427f;
#endif
            Sprite_setPriority(s, 6, 1);
        }
#elif S == 3
        {
            Sprite *s = self->f764;
            s->sub.f4 &= ~2;
            s->sub.f24 = s->sub.f24 * (f32)pictureHeight * 0.0022321427f;
            s->sub.f2C = s->sub.f2C * (f32)pictureHeight * 0.0022321427f;
            s->sub.f10 = 0.0703125f;
            s->sub.f14 = 0.6428571f;
            Sprite_setPriority(s, 6, 1);
        }
#else
        {
            Sprite *s = self->f764;
            s->sub.f24 = s->sub.f24 * (f32)pictureHeight * 0.0022321427f;
            s->sub.f2C = s->sub.f2C * (f32)pictureHeight * 0.0022321427f;
            s->sub.f4 &= ~2;
            s->sub.f10 = 0.0703125f;
            s->sub.f14 = 0.6428571f;
            Sprite_setPriority(s, 6, 1);
        }
#endif
        self->f760 = spriteLayers_newSprite(3);
        spriteLayers_addTexture(3, "menu_back");
        Sprite_setTexture(self->f760, spriteLayers_findTexture(3, "menu_back"), -1, -1);
#if S == 1 || S == 2
        Scale(self->f760);
        self->f760->sub.f85 = 4;
#elif S == 4
        self->f760->sub.f85 = 4;
        Scale(self->f760);
#elif S == 5
        {
            Sprite *s = self->f760;
            s->sub.f85 = 4;
            Scale(s);
        }
#elif S == 6
        {
            Sprite *s = self->f760;
            f32 w = s->sub.f24 * (f32)pictureHeight * 0.0022321427f;
            f32 h = s->sub.f2C * (f32)pictureHeight * 0.0022321427f;
            s->sub.f85 = 4;
            s->sub.f24 = w;
            s->sub.f2C = h;
        }
#else
        {
            Sprite *s = self->f760;
#ifndef VERSION_SCPS_15096
            s->sub.f24 = s->sub.f24 * (f32)pictureHeight * 0.0022321427f;
            s->sub.f2C = s->sub.f2C * (f32)pictureHeight * 0.0022321427f;
#endif
            s->sub.f85 = 4;
        }
#endif
        Sprite_setRect(self->f760, 0.0f, 0.0f, 1.0f, 1.0f);
        {
            Sprite *s = self->f760;
            s->sub.col[0] = 0;
            s->sub.col[1] = 0;
            s->sub.f4 &= ~2;
            s->sub.col[2] = 0;
            s->sub.col[3] = 0;
            Sprite_setPriority(s, 7, 1);
        }
        self->f834 = 0;
#if M == 2
        ColourR(SHandle_h2p(self->f858), 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
#elif M == 3
        ColourV(SHandle_h2p(self->f858), 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
#elif M == 1
        Colour(SHandle_h2p(self->f858), 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
#else
        mon = SHandle_h2p(self->f858);
        TextLabel_fadeTint(mon, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 2);
        TextLabel_fadeShade(mon, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 2);
#endif
        Task_nextStep(step);
        Task_pushStep(step, 3, 0);
        break;
    }
    case 1:
        if (self->f2D4 == 0) {
            self->f2D4 = 1;
            self->f4E4 = 0.0f;
            Task_nextStep(step);
        }
        break;
    case 2: {
        s32 i;
        Pair sel = *(Pair *)CursorGrid_getPlace(&self->f770);

        for (i = 0; i < 2; i++) {
            Pad *p = &menuKeys[i];

            if ((s32)MenuKeys_get(p, 0) == 6 || ((s32)MenuKeys_get(p, 0) == 5 && sel.a == 1)) {
                void *mon;

                if ((s32)MenuKeys_get(p, 0) == 6) {
                    sound_play(Octaword_fromText("COM3_NSYS_Cansel"));
                } else {
                    sound_play(Octaword_fromText("COM3_NSYS_OK"));
                }
                self->f2D4 = -1;
                self->f740 = 0;
                self->f834 = 1;
                Sprite_setPriority(self->f764, 9, 1);
#if M == 2
        ColourR(SHandle_h2p(self->f858), 1.0f, 1.0f, 1.0f, 1.0f, 0.0f);
#elif M == 3
        ColourV(SHandle_h2p(self->f858), 1.0f, 1.0f, 1.0f, 1.0f, 0.0f);
#elif M == 1
        Colour(SHandle_h2p(self->f858), 1.0f, 1.0f, 1.0f, 1.0f, 0.0f);
#else
#if defined(H) && (H & 1)
                one = 1.0f;
                zero = 0.0f;
#endif
                mon = SHandle_h2p(self->f858);
#if defined(H) && (H & 8)
                TextLabel_fadeTint(mon, one, one, one, one, 0.0f, 2);
                TextLabel_fadeShade(mon, one, one, one, one, 0.0f, 2);
#elif defined(H)
                TextLabel_fadeTint(mon, one, one, one, one, zero, 2);
                TextLabel_fadeShade(mon, one, one, one, one, zero, 2);
#elif defined(J) && J == 1
                TextLabel_fadeTint(mon, 1.0f, 1.0f, 1.0f, 1.0f, 0.0f, 2);
                if (JC) {
                    TextLabel_fadeShade(mon, 1.0f, 1.0f, 1.0f, 1.0f, 0.0f, 2);
                } else {
                    TextLabel_fadeShade(mon, 1.0f, 1.0f, 1.0f, 1.0f, 0.0f, 2);
                }
#elif defined(J) && J == 2
                if (JC) {
                    TextLabel_fadeTint(mon, 1.0f, 1.0f, 1.0f, 1.0f, 0.0f, 2);
                    TextLabel_fadeShade(mon, 1.0f, 1.0f, 1.0f, 1.0f, 0.0f, 2);
                } else {
                    TextLabel_fadeTint(mon, 1.0f, 1.0f, 1.0f, 1.0f, 0.0f, 2);
                    TextLabel_fadeShade(mon, 1.0f, 1.0f, 1.0f, 1.0f, 0.0f, 2);
                }
#elif defined(J) && J == 3
                if (JC) {
                    TextLabel_fadeTint(mon, 1.0f, 1.0f, 1.0f, 1.0f, 0.0f, 2);
                } else {
                    TextLabel_fadeTint(mon, 1.0f, 1.0f, 1.0f, 1.0f, 0.0f, 2);
                }
                TextLabel_fadeShade(mon, 1.0f, 1.0f, 1.0f, 1.0f, 0.0f, 2);
#else
                TextLabel_fadeTint(mon, 1.0f, 1.0f, 1.0f, 1.0f, 0.0f, 2);
                TextLabel_fadeShade(mon, 1.0f, 1.0f, 1.0f, 1.0f, 0.0f, 2);
#endif
#endif
                self->f768 = 0;
                YesNoMenu_close(&self->f770);
                {
                    s32 one = 1;

                    /* matching device: an asm that reads 1.0f and 0.0f keeps both live past TextLabel_fadeShade (retail's
                       order of its float argument moves); the &self->f770 operand keeps that address in s3 */
                    __asm__ ("" : "+r"(one) : "f"(1.0f), "f"(0.0f), "r"(&self->f770));
                    CursorGrid_setPlace(&self->f770, one, 0);
                }
                Task_setStep(step, 9);
                Task_pushStep(step, 4, 0);
                break;
            }
            if ((s32)MenuKeys_get(&menuKeys[i], 0) == 5) {
                void *mon;

                sound_play(Octaword_fromText("COM3_NSYS_OK"));
                Sprite_setPriority(self->f764, 9, 1);
#if M == 2
        ColourR(SHandle_h2p(self->f858), 1.0f, 1.0f, 1.0f, 1.0f, 0.0f);
#elif M == 3
        ColourV(SHandle_h2p(self->f858), 1.0f, 1.0f, 1.0f, 1.0f, 0.0f);
#elif M == 1
        Colour(SHandle_h2p(self->f858), 1.0f, 1.0f, 1.0f, 1.0f, 0.0f);
#else
#if defined(H) && (H & 1)
                one = 1.0f;
                zero = 0.0f;
#endif
                mon = SHandle_h2p(self->f858);
#if defined(H) && (H & 8)
                TextLabel_fadeTint(mon, one, one, one, one, 0.0f, 2);
                TextLabel_fadeShade(mon, one, one, one, one, 0.0f, 2);
#elif defined(H)
                TextLabel_fadeTint(mon, one, one, one, one, zero, 2);
                TextLabel_fadeShade(mon, one, one, one, one, zero, 2);
#elif defined(J) && J == 1
                TextLabel_fadeTint(mon, 1.0f, 1.0f, 1.0f, 1.0f, 0.0f, 2);
                if (JC) {
                    TextLabel_fadeShade(mon, 1.0f, 1.0f, 1.0f, 1.0f, 0.0f, 2);
                } else {
                    TextLabel_fadeShade(mon, 1.0f, 1.0f, 1.0f, 1.0f, 0.0f, 2);
                }
#elif defined(J) && J == 2
                if (JC) {
                    TextLabel_fadeTint(mon, 1.0f, 1.0f, 1.0f, 1.0f, 0.0f, 2);
                    TextLabel_fadeShade(mon, 1.0f, 1.0f, 1.0f, 1.0f, 0.0f, 2);
                } else {
                    TextLabel_fadeTint(mon, 1.0f, 1.0f, 1.0f, 1.0f, 0.0f, 2);
                    TextLabel_fadeShade(mon, 1.0f, 1.0f, 1.0f, 1.0f, 0.0f, 2);
                }
#elif defined(J) && J == 3
                if (JC) {
                    TextLabel_fadeTint(mon, 1.0f, 1.0f, 1.0f, 1.0f, 0.0f, 2);
                } else {
                    TextLabel_fadeTint(mon, 1.0f, 1.0f, 1.0f, 1.0f, 0.0f, 2);
                }
                TextLabel_fadeShade(mon, 1.0f, 1.0f, 1.0f, 1.0f, 0.0f, 2);
#else
                TextLabel_fadeTint(mon, 1.0f, 1.0f, 1.0f, 1.0f, 0.0f, 2);
                TextLabel_fadeShade(mon, 1.0f, 1.0f, 1.0f, 1.0f, 0.0f, 2);
#endif
#endif
                self->f768 = 0;
                YesNoMenu_close(&self->f770);
                self->f2D4 = -1;
                {
                    f32 fade = 0.25f;

                    /* matching device: an asm that reads 1.0f keeps it live past TextLabel_fadeShade */
                    __asm__ ("" : "+f"(fade) : "f"(1.0f));
                    MenuMusic_fadeTo(self->f830, 0.0f, fade);
                }
                Task_setStep(step, 0xA);
                Task_pushStep(step, 7, 0);
                break;
            }
        }
        break;
    }
    case 3:
#if F == 1
        Fade(self, 0.0f, 128.0f, 0.15f);
#elif F == 3
        self->f800 = 0.0f;
        self->f808 = 128.0f / (game_pictureRate * 0.15f);
        self->f804 = 0.15f;
#elif F == 4
        Fade4(self, 0.0f, 128.0f, 0.15f);
#elif F == 5
        self->f804 = 0.15f;
        self->f800 = 0.0f;
        self->f808 = 128.0f / (game_pictureRate * 0.15f);
#elif F == 6
        {
            f32 d = game_pictureRate;
            self->f804 = 0.15f;
            self->f800 = 0.0f;
            self->f808 = 128.0f / (d * self->f804);
        }
#elif F == 2
        self->f800 = 0.0f;
        self->f804 = 0.15f;
        self->f808 = 128.0f / (game_pictureRate * self->f804);
#else
        self->f804 = 0.15f;
        self->f800 = 0.0f;
        self->f808 = 128.0f / (game_pictureRate * self->f804);
#endif
        Task_setStep(step, 5);
        break;
    case 4:
#if F == 1
        Fade(self, 128.0f, 0.0f, 0.15f);
#elif F == 3
        self->f800 = 128.0f;
        self->f808 = -128.0f / (game_pictureRate * 0.15f);
        self->f804 = 0.15f;
#elif F == 4
        Fade4(self, 128.0f, 0.0f, 0.15f);
#elif F == 5
        self->f804 = 0.15f;
        self->f800 = 128.0f;
        self->f808 = -128.0f / (game_pictureRate * 0.15f);
#elif F == 6
        {
            f32 d = game_pictureRate;
            self->f804 = 0.15f;
            self->f800 = 128.0f;
            self->f808 = -128.0f / (d * self->f804);
        }
#elif F == 2
        self->f800 = 128.0f;
        self->f804 = 0.15f;
        self->f808 = -128.0f / (game_pictureRate * self->f804);
#else
        self->f804 = 0.15f;
        self->f800 = 128.0f;
        self->f808 = -128.0f / (game_pictureRate * self->f804);
#endif
        Task_setStep(step, 5);
        break;
    case 5: {
        s32 i;

        self->f800 += self->f808;
        if (self->f800 > 128.0f) {
            self->f800 = 128.0f;
            Task_popStep(step);
        } else if (self->f800 < 0.0f) {
            self->f800 = 0.0f;
            Task_popStep(step);
        }
        for (i = 0; i < 4; i++) {
            Sub *sub = &self->f760->sub;
            sub->col[i] = (sub->col[i] & 0xFFFFFF) | ((u32)(self->f800 * 0.7f) << 24);
        }
        break;
    }
    case 6:
        screenFade_fromBlack(0.25f);
        Task_setStep(step, 8);
        break;
    case 7:
        screenFade_toBlack(0.25f);
        Task_setStep(step, 8);
        break;
    case 8:
        if (!screenFade_isBusy()) {
            Task_popStep(step);
        }
        break;
    case 9:
        if (self->f2D4 == 0) {
            Task_nextStep(step);
        }
        break;
    case 10:
        self->f2D4 = 1;
        self->f4E4 = 1.0f;
        YesNoMenu_close(&self->f770);
        Sprite_setPriority(self->f760, 9, 1);
        if (step) {
            step->v1();
        }
        return;
    }
    if (self->f768 && (YesNoMenu_update(&self->f770, 0, 0, 1, 0) || YesNoMenu_update(&self->f770, 1, 0, 0, 0))) {
        sound_play(Octaword_fromText("COM3_NSYS_Cursor"));
    }
}
