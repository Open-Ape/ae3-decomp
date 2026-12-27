#include "common.h"
#include "name_compare.h"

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
struct Name {
    v4si a, b;
    bool operator==(const Name &o) const { return sameName((u128)a, (u128)o.a) && sameName((u128)b, (u128)o.b); }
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
    void Camera(Step *) __asm__("ApeFistTitle_runCamera");
    void Confirm(Step *) __asm__("ApeFistTitle_runConfirm");
};
typedef void (Obj::*Handler)(Step *);
extern "C" {
extern s32 language_current;
extern s32 pictureHeight;
extern v4sf D_006961E0[];
extern Pad menuKeys[];
s32 Task_getStep(Step *);
void Task_pushStep(Step *, s32, s32);
void Task_setStep(Step *, s32);
void Task_nextStep(Step *);
void Task_popStep(Step *);
void TaskList_deleteAll(Obj *);
void **TaskList_find(Obj *, const char *);
Obj *ApeFistTitle_addTask(Obj *, const char *, Handler, s32);
bool spriteLayers_create(s32, s32, s32);
s32 spriteLayers_addTexture(s32, const char *);
void spriteLayers_delete(s32);
void GameLayoutSet_load(Menu *, s32, s32, const char *, const char *, const char *);
void GameLayoutSet_takePicture(Menu *, s32, s32, const char *);
Item *GameLayoutSet_getSprite(Menu *, s32, s32);
void GameLayoutSet_clear(Menu *);
void GameLayoutSet_update(Menu *);
s32 SHandle_isAlive(s32);
void bgm_stop(s32, u8);
void bgm_unload(s32);
s32 bgm_load(const char *, bool);
void bgm_play(s32);
void bgm_setVolume(s32, f32);
Name Octaword_fromText(const char *) throw();
s32 sound_play(const Name &);
void TextMenu_setSize(List *, s32, s32, s32, s32);
void TextMenu_setText(List *, s32, s32, s128, v4si, s32, s32, const Name &);
void TextMenu_createPointer(List *, s32, v4si, f32);
s32 TextMenu_update(List *, s32, s32, s32);
void TextMenu_clear(List *);
void *CursorGrid_getPlace(List *);
void ApeFistTitle_highlightLine(Obj *, bool);
void YesNoMenu_close(List *);
void *MenuKeys_get(Pad *, s32);
void MenuMusic_fadeTo(void *, f32, f32);
void screenFade_fromBlack(f32);
void screenFade_toBlack(f32);
s32 screenFade_isBusy(void);
void ApeFistTitle_run(Obj *self, Step *step);
}
static inline void Se(const char *n)
{
    sound_play(Octaword_fromText(n));
}
static inline void Stop(Snd *s)
{
    if ((u8)SHandle_isAlive(s->handle)) {
        bgm_stop(s->handle, 0);
        bgm_unload(s->handle);
        s->name = Octaword_fromText("");
    }
    s->playing = 0;
}
static inline void Start(Snd *t)
{
    bgm_play(t->handle);
    bgm_setVolume(t->handle, t->volume);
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
        u->handle = bgm_load(bgm, 1);
        u->volume = 1.0f;
    }
    /* matching device: reserve the temporary name slot for this inline call. */
    Name hold;
    Start(self->f9A0);
}
/* Main task of the Ape Fist title screen: music, pictures and the menu with one player, two players, instructions,
 * options and leaving; ends once something is chosen. */
void ApeFistTitle_run(Obj *self, Step *step)
{
    switch (Task_getStep(step)) {
    case 0:
        ApeFistTitle_addTask(self, "Camera", &Obj::Camera, 0x10);
        if (!self->f9A0->playing || !(self->f9A0->GetName() == Octaword_fromText("m_4"))) {
            Play(self, "m_4");
        }
        {
            Snd *s = self->f9A0;
            if (s->volume < 1.0f) {
                MenuMusic_fadeTo(s, 1.0f, 0.25f);
            }
        }
        TextMenu_setSize(&self->f8E0, 1, 5, 0, 0);
        Task_nextStep(step);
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
        spriteLayers_create(1, 0x40, 0);
        spriteLayers_create(3, 0x40, 8);
        spriteLayers_addTexture(3, "menu_back");
        GameLayoutSet_load(m, 0, 3, "/minigame/apefist/static", "ui", "af_title");
        self->f238.f2BC = 2;
        self->f53C = 90.0f;
        GameLayoutSet_load(m, 1, 3, "/minigame/apefist/static", "ui", "af_title_botan");
        GameLayoutSet_takePicture(m, 2, 1, "play1");
        GameLayoutSet_takePicture(m, 3, 1, "play2");
        GameLayoutSet_takePicture(m, 4, 1, "sousa");
        GameLayoutSet_takePicture(m, 5, 1, "option");
        GameLayoutSet_takePicture(m, 6, 1, "play_stop");
#ifndef VERSION_SCPS_15096
        n = language_current;
#endif
        for (i = 0; i < 5; i++) {
            Item *e = GameLayoutSet_getSprite(m, i + 2, 0);
#ifndef VERSION_SCPS_15096
            v4sf *row = &D_006961E0[n * 5 + i];
#endif
            {
                register v4si h asm("$15"); /* matching device: retain the zero pair in t7. */
                __asm__("ppacw %0,%1,%2" : "=r"(h) : "r"(0.0f), "r"(0.0f));
                zero = h;
            }
#ifdef VERSION_SCPS_15096
            s128 pos = Add((v4sf)Pack(zero, e->x, e->y), (v4sf)Pack(zero, 1.0f / 128.0f, 12.0f / (f32)pictureHeight));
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
            TextMenu_setText(&self->f8E0, 0, i, pos, scale, 0, 0, Octaword_fromText("default"));
        }
        TextMenu_createPointer(&self->f8E0, 1, __builtin_mips5900_ppacw(zero, zero), 0.5f);
        ApeFistTitle_highlightLine(self, 0);
        GameLayoutSet_load(m, 7, 1, "/minigame/apefist/static", "ui", "textbox_l");
        self->f238.f2D8 = 4;
        GameLayoutSet_load(m, 8, 1, "/minigame/apefist/static", "ui", "ui_botan01");
        GameLayoutSet_load(m, 9, 1, "/minigame/apefist/static", "ui", "ui_botan02");
        self->f35C |= 0x10;
        self->f360 |= 0x10;
        if (self->f9A4 == 0) {
            self->f238.f2E0 = 1;
        } else {
            self->f4E0 = self->f5E0;
        }
        self->f740 = Vec4(-99.48198f, 14.0f, -20.150753f, 0.0f);
        self->f750 = Vec4(-22.846893f, 38.850964f, -20.57368f, 0.0f);
        Task_nextStep(step);
        Task_pushStep(step, 5, 0);
        break;
    }
    case 2: {
        s32 i;
        for (i = 0; i < 2; i++) {
            if (TextMenu_update(&self->f8E0, i, 1, 0)) {
                Se("COM3_NSYS_Cursor");
                ApeFistTitle_highlightLine(self, 0);
                break;
            }
            Pair sel = *(Pair *)CursorGrid_getPlace(&self->f8E0);
            Pad *p = &menuKeys[i];
            if ((s32)MenuKeys_get(p, 0) == 6 || ((s32)MenuKeys_get(p, 0) == 5 && sel.b == 4)) {
                if ((s32)MenuKeys_get(p, 0) == 6) {
                    sound_play(Octaword_fromText("COM3_NSYS_Cansel"));
                } else {
                    sound_play(Octaword_fromText("COM3_NSYS_OK"));
                }
                Task_setStep(step, 3);
                break;
            }
            if ((s32)MenuKeys_get(&menuKeys[i], 0) == 5) {
                sound_play(Octaword_fromText("COM3_NSYS_OK"));
                self->f8D0 = 1;
                ApeFistTitle_highlightLine(self, 1);
                Pair cur = *(Pair *)CursorGrid_getPlace(&self->f8E0);
                if (cur.b == 0 || cur.b == 3) {
                    MenuMusic_fadeTo(self->f9A0, 0.0f, 0.25f);
                } else if (cur.b != 2) {
                    self->f238.f2E0 = -1;
                }
                Task_setStep(step, 8);
                Task_pushStep(step, 6, 0);
                break;
            }
        }
        break;
    }
    case 3:
        ApeFistTitle_addTask(self, "Confirm", &Obj::Confirm, 0x10);
        Task_nextStep(step);
        break;
    case 4:
        if (!TaskList_find(self, "Confirm")) {
            Pair sel = *(Pair *)CursorGrid_getPlace(&self->f840);
            if (sel.a == 0) {
                self->f8D0 = 0;
                Task_setStep(step, 8);
            } else {
                Task_setStep(step, 2);
            }
        }
        break;
    case 5:
        screenFade_fromBlack(0.25f);
        Task_setStep(step, 7);
        break;
    case 6:
        screenFade_toBlack(0.25f);
        Task_setStep(step, 7);
        break;
    case 7:
        if (!screenFade_isBusy()) {
            Task_popStep(step);
        }
        break;
    case 8:
        TextMenu_clear(&self->f8E0);
        YesNoMenu_close(&self->f840);
        GameLayoutSet_clear(&self->f238);
        spriteLayers_delete(3);
        spriteLayers_delete(1);
        TaskList_deleteAll(self);
        break;
    }
    GameLayoutSet_update(&self->f238);
}
