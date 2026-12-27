#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

// (x, y, 0, 0)
static inline v4si Vec2(f32 x, f32 y)
{
    v4si xy, zw;
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(0.0f), "r"(0.0f));
    return __builtin_mips5900_ppacw(zw, xy);
}
// (0, 0, 0, 0). The "memory" clobber keeps this pack after the preceding call, where retail has it. Without it
// the compiler builds the zero vector three calls earlier and needs one more saved register.
static inline v4si Zero()
{
    v4si h, r;
    __asm__("ppacw %0,%1,%2" : "=r"(h) : "r"(0.0f), "r"(0.0f));
    __asm__("ppacw %0,%1,%2" : "=r"(r) : "r"(h), "r"(h) : "memory"); /* matching device: barrier */
    return r;
}
struct Name {
    s128 a, b;
};
struct Pair {
    s32 a, b;
};
struct Step {
    virtual void v0();
    virtual void v1();
};
struct Sub {
    s32 f4[0x1C];
    s32 col[4];
    u8 f84;
    u8 f85;
};
struct Sprite {
    s32 f0;
    Sub sub;
};
struct Menu {
    u8 pad[0x160];
};
struct Pad {
    u8 pad[0x10];
};
struct Obj {
    u8 pad0[0x2D8];
    s32 f2D8;
    s32 f2DC;
    s32 f2E0;
    u8 pad2E4[0x73C - 0x2E4];
    s32 f73C;
    u8 pad740[0x760 - 0x740];
    Sprite *f760;
    f32 f764;
    f32 f768;
    f32 f76C;
    u8 pad770[0x830 - 0x770];
    u8 f830;
    u8 pad831[0x840 - 0x831];
    Menu f840;
    void *f9A0;
};
extern "C" {
#ifdef VERSION_SCPS_15096
extern s32 pictureHeight;
#endif
extern f32 game_pictureRate;
extern Pad menuKeys[];
u32 Task_getStep(Step *);
void Task_pushStep(Step *, s32, s32);
void Task_setStep(Step *, s32);
void Task_nextStep(Step *);
void Task_popStep(Step *);
Sprite *spriteLayers_newSprite(s32);
s32 spriteLayers_findTexture(s32, const char *);
void Sprite_setTexture(Sprite *, s32, s32, s32);
void Sprite_setRect(Sprite *, f32, f32, f32, f32);
void Sprite_setPriority(Sprite *, s32, u8);
void YesNoMenu_open(Menu *, s32, s32, v4si) throw();
void YesNoMenu_setQuestion(Menu *, v4si, v4si, const char *, const char *, const Name &) throw();
s32 YesNoMenu_update(Menu *, s32, s32, s32, s32);
Name Octaword_fromText(const char *) throw();
s32 sound_play(const Name &);
void *CursorGrid_getPlace(Menu *);
void *MenuKeys_get(Pad *, s32);
void YesNoMenu_close(Menu *);
void MenuMusic_fadeTo(void *, f32, f32);
void CursorGrid_setPlace(Menu *, s32, s32);
void screenFade_fromBlack(f32);
void screenFade_toBlack(f32);
s32 screenFade_isBusy(void);
void ApeFistTitle_runConfirm(Obj *self, Step *step);
}

/* Task that darkens the title screen and asks whether Ape Fist shall really be left; yes fades out picture and music,
 * no goes back to the menu. */
void ApeFistTitle_runConfirm(Obj *self, Step *step)
{
    f32 fade = 0.25f;

    switch (Task_getStep(step)) {
    case 0: {
        self->f760 = spriteLayers_newSprite(3);
        Sprite_setTexture(self->f760, spriteLayers_findTexture(3, "menu_back"), -1, -1);
        self->f760->sub.f85 = 4;
        Sprite_setRect(self->f760, 0.0f, 0.0f, 1.0f, 1.0f);
        {
            Sprite *s = self->f760;
            s->sub.col[0] = 0;
            s->sub.col[1] = 0;
            s->sub.f4[0] &= ~2;
            s->sub.col[2] = 0;
            s->sub.col[3] = 0;
            Sprite_setPriority(s, 0, 1);
        }
#ifdef VERSION_SCPS_15096
        f32 height = pictureHeight;
#endif
        self->f73C = 1;
        self->f2D8 = 1;
        self->f830 = 1;
#ifdef VERSION_SCPS_15096
        YesNoMenu_open(&self->f840, 1, 1, Vec2(0.0f, -24.0f / height));
        /* matching device: pack the zero pair in s0 and its four-lane copy in s1. */
        register v4si pair asm("s0");
        __asm__("ppacw %0,%1,%2" : "=r"(pair) : "r"(0.0f), "r"(0.0f));
        v4si pos = Vec2(49.0f / 512.0f, 92.0f / pictureHeight);
        register v4si origin asm("s1") = __builtin_mips5900_ppacw(pair, pair);
        /* matching device: finish the pack after reading the display height. */
        __asm__("" : "+r"(origin) : : "memory");
        YesNoMenu_setQuestion(&self->f840, pos, origin, "monitor", "apefist_exit",
                      Octaword_fromText("minigame_manual"));
#else
        YesNoMenu_open(&self->f840, 1, 1, Vec2(0.0f, -24.0f / 448.0f));
        YesNoMenu_setQuestion(&self->f840, Vec2(49.0f / 512.0f, 0.20535712f), Zero(), "monitor", "apefist_exit",
                      Octaword_fromText("minigame_manual"));
#endif
        Task_nextStep(step);
        Task_pushStep(step, 3, 0);
        break;
    }
    case 1:
        Task_nextStep(step);
        break;
    case 2: {
        s32 i;
        Pair sel = *(Pair *)CursorGrid_getPlace(&self->f840);

        for (i = 0; i < 2; i++) {
            Pad *p = &menuKeys[i];

            if ((s32)MenuKeys_get(p, 0) == 6 || ((s32)MenuKeys_get(p, 0) == 5 && sel.a == 1)) {
                if ((s32)MenuKeys_get(p, 0) == 6) {
                    sound_play(Octaword_fromText("COM3_NSYS_Cansel"));
                } else {
                    sound_play(Octaword_fromText("COM3_NSYS_OK"));
                }
                self->f73C = 0;
                self->f2D8 = 4;
                self->f830 = 0;
                self->f2DC = -1;
                YesNoMenu_close(&self->f840);
                CursorGrid_setPlace(&self->f840, 1, 0);
                Task_setStep(step, 9);
                Task_pushStep(step, 4, 0);
                break;
            }
            if ((s32)MenuKeys_get(&menuKeys[i], 0) == 5) {
                sound_play(Octaword_fromText("COM3_NSYS_OK"));
                self->f830 = 0;
                self->f2D8 = 4;
                self->f2DC = -1;
                YesNoMenu_close(&self->f840);
                MenuMusic_fadeTo(self->f9A0, 0.0f, fade);
                Task_setStep(step, 9);
                Task_pushStep(step, 7, 0);
                break;
            }
        }
        break;
    }
    case 3:
        self->f768 = 0.15f;
        self->f764 = 0.0f;
        self->f76C = 128.0f / (game_pictureRate * self->f768);
        Task_setStep(step, 5);
        break;
    case 4:
        self->f768 = 0.15f;
        self->f764 = 128.0f;
        self->f76C = -128.0f / (game_pictureRate * self->f768);
        Task_setStep(step, 5);
        break;
    case 5: {
        s32 i;

        self->f764 += self->f76C;
        if (self->f764 > 128.0f) {
            self->f764 = 128.0f;
            Task_popStep(step);
        } else if (self->f764 < 0.0f) {
            self->f764 = 0.0f;
            Task_popStep(step);
        }
        for (i = 0; i < 4; i++) {
            Sub *sub = &self->f760->sub;
            sub->col[i] = (sub->col[i] & 0xFFFFFF) | ((u32)(self->f764 * 0.7f) << 24);
        }
        break;
    }
    case 6:
        screenFade_fromBlack(fade);
        Task_setStep(step, 8);
        break;
    case 7:
        screenFade_toBlack(fade);
        Task_setStep(step, 8);
        break;
    case 8:
        if (!screenFade_isBusy()) {
            Task_popStep(step);
        }
        break;
    case 9:
        self->f2E0 = 1;
        YesNoMenu_close(&self->f840);
        Sprite_setPriority(self->f760, 9, 1);
        if (step) {
            step->v1();
        }
        return;
    }
    if (self->f830 && (YesNoMenu_update(&self->f840, 0, 0, 1, 0) || YesNoMenu_update(&self->f840, 1, 0, 0, 0))) {
        sound_play(Octaword_fromText("COM3_NSYS_Cursor"));
    }
}
