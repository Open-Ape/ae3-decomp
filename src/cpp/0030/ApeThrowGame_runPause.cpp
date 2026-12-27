#include "common.h"
#include "screen_layout.h"

typedef int v4si __attribute__((vector_size(16)));

static inline v4si Half(f32 x, f32 y)
{
    v4si r;
    /* matching device: interleave the low words of the scalar lanes. */
    __asm__("ppacw %0,%1,%2" : "=r"(r) : "r"(y), "r"(x));
    return r;
}

static inline v4si Pack(v4si zw, f32 x, f32 y)
{
    return __builtin_mips5900_ppacw(zw, Half(x, y));
}

static inline v4si Vec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy = Half(x, y);
    v4si zw = Half(z, w);
    return __builtin_mips5900_ppacw(zw, xy);
}

/* matching device: keep the high and low lane pairs separate. */
static inline s128 Vec2(const f32 x, const f32 y)
{
    v4si xy, zw;
    /* matching device: pack the two unit lanes first. */
    __asm__("ppacw %0,%2,%1" : "=r"(zw) : "r"(1.0f), "r"(1.0f));
    /* matching device: retain the operand order for the coordinate pair. */
    __asm__("ppacw %0,%2,%1" : "=r"(xy) : "r"(x), "r"(y));
    v4si packed = __builtin_mips5900_ppacw(zw, xy);
    return (s128)packed;
}

/* Menu and sprite layouts inferred from the indexed loads and stores. */
struct Step {
    virtual void v0();
    virtual void v1();
};

struct Name {
    s128 a, b;
};

struct Pair {
    s32 a, b;
};

struct Pad {
    u8 pad[0x10];
};

struct PadInfo {
    s32 f0;
    u32 f4;
    u8 pad8[0x10];
};

struct Item {
    u8 pad[0x10];
    f32 x;
    f32 y;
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
    u8 pad[0x80];
    s32 state[32];
    u8 pad100[0x180];
    f32 x[32];
    void set(int n, int mode, f32 alpha)
    {
        state[n] = mode;
        x[n] = alpha;
    }
};

struct List {
    u8 pad[0x20];
    v4si f20;
    s32 f30[0x18];
};

struct Obj {
    u8 pad0[0x23C];
    Menu f23C;
    u8 pad[0x740 - 0x23C - sizeof(Menu)];
    s32 f740;
    u8 pad744[0x7C8 - 0x744];
    s32 f7C8;
    s32 f7CC;
    s32 f7D0;
    s32 f7D4;
    s32 f7D8;
    u8 pad7DC[0x165C - 0x7DC];
    s32 *f165C;
    u8 pad1660[0x16F8 - 0x1660];
    void *f16F8;
    u8 pad16FC[0x17E4 - 0x16FC];
    Sprite *f17E4;
    f32 f17E8;
    f32 f17EC;
    f32 f17F0;
    u8 pad17F4[0x1800 - 0x17F4];
    List f1800;
    u8 pad1890[0x18C0 - 0x1800 - sizeof(List)];
    s32 f18C0;
    s32 f18C4;
};

extern "C" {
#ifdef VERSION_SCPS_15096
extern s32 pictureHeight;
#else
extern const s32 language_current;
#endif
extern f32 game_pictureRate;
extern PadInfo pads_states[];
extern Pad menuKeys[];
s32 Task_getStep(Step *);
void Task_pushStep(Step *, s32, s32);
void Task_setStep(Step *, s32);
void Task_nextStep(Step *);
void Task_popStep(Step *);
bool spriteLayers_create(s32, s32, s32);
Sprite *spriteLayers_newSprite(s32);
s32 spriteLayers_findTexture(s32, const char *);
void Sprite_setTexture(Sprite *, s32, s32, s32);
void Sprite_setRect(Sprite *, f32, f32, f32, f32);
void Sprite_setPriority(Sprite *, s32, u8);
void spriteLayers_delete(s32);
void MenuMusic_fadeTo(void *, f32, f32);
void effects_setPaused(s32);
void TextMenu_setPlace(List *, s32, s32);
void TextMenu_setSize(List *, s32, s32, s32, s32);
Item *GameLayoutSet_getSprite(Menu *, s32, s32);
void TextMenu_setText(List *, s32, s32, v4si, v4si, const char *, const char *, const Name &);
void TextMenu_createPointer(List *, s32, v4si, f32);
s32 TextMenu_update(List *, s32, s32, s32);
void TextMenu_clear(List *);
void *CursorGrid_getPlace(List *);
Name Octaword_fromText(const char *) throw();
s32 sound_play(const Name &);
void *MenuKeys_get(Pad *, s32);
s32 SHandle_isAlive(s32);
s32 SHandle_h2p(s32);
void CTask_kill(void *);
s32 text_create(const char *, const char *, const Name &);
void TextLabel_setScale(void *, s128);
u8 TextLabel_mute(void *);
void TextLabel_setStays(void *, s32);
void TextLabel_setInstant(void *, s32);
void TextLabel_setFadesIn(void *, s32);
void ApeThrowGame_runPause(Obj *self, Step *step);
}

/* Replace the monitor with the selected instruction page. */
static inline void showPage(Obj *self, const char **inst)
{
    if ((u8)SHandle_isAlive(self->f18C4)) {
        CTask_kill((void *)SHandle_h2p(self->f18C4));
    }
    self->f18C4 = text_create("monitor", inst[self->f18C0], Octaword_fromText("minigame_manual"));
#ifdef VERSION_SCPS_15096
    /* matching device: hold the place in s0 across the lookup, which keeps the store of the handle behind it. */
    register s128 place asm("s0") = Vec2(49.0f, 88.0f);
    asm("" : "+r"(place));
    PLACE_LABEL(SHandle_h2p(self->f18C4), place);
#else
    PLACE_TEXT_WITH(Vec2, SHandle_h2p(self->f18C4), 49.0f, 88.0f);
#endif
    TextLabel_setScale((void *)SHandle_h2p(self->f18C4), Vec2(0.73f, 0.82f));
    TextLabel_mute((void *)SHandle_h2p(self->f18C4));
    TextLabel_setStays((void *)SHandle_h2p(self->f18C4), 1);
    TextLabel_setInstant((void *)SHandle_h2p(self->f18C4), 1);
    TextLabel_setFadesIn((void *)SHandle_h2p(self->f18C4), 0);
}

/* Task for the pause menu of Ape Throw: end the game, read three pages of instructions or go on; it darkens the
 * picture and lowers the music. */
void ApeThrowGame_runPause(Obj *self, Step *step)
{
    const char *inst[3] = { "apethrow_inst1", "apethrow_inst2", "apethrow_inst3" };
    switch (Task_getStep(step)) {
    case 0: {
        s32 id;
        spriteLayers_create(1, 8, 8);
        id = spriteLayers_findTexture(3, "menu_back");
        self->f17E4 = spriteLayers_newSprite(3);
        Sprite_setTexture(self->f17E4, id, -1, -1);
        self->f17E4->sub.f85 = 4;
        Sprite_setRect(self->f17E4, 0.0f, 0.0f, 1.0f, 1.0f);
        {
            Sprite *s = self->f17E4;
            s->sub.col[0] = 0;
            s->sub.col[1] = 0;
            s->sub.f4[0] &= ~2;
            s->sub.col[2] = 0;
            s->sub.col[3] = 0;
            Sprite_setPriority(s, 0, 1);
        }
        MenuMusic_fadeTo(self->f16F8, 0.35f, 0.25f);
        effects_setPaused(1);
        self->f740 = 1;
        TextMenu_setPlace(&self->f1800, 0, 2);
        Task_nextStep(step);
        Task_pushStep(step, 8, 0);
        break;
    }
    case 1: {
        v4si zero;
        Menu *m = &self->f23C;
        self->f23C.state[28] = 2;
        self->f23C.state[30] = 2;
        self->f23C.state[27] = 1;
        TextMenu_setSize(&self->f1800, 1, 3, 0, 0);
        Item *e = GameLayoutSet_getSprite(m, 0x1D, 0);
#ifdef VERSION_SCPS_15096
        /* matching device: hold the zero pair in s1 throughout the three menu entries. */
        register v4si h asm("s1");
        __asm__("ppacw %0,%1,%2" : "=r"(h) : "r"(0.0f), "r"(0.0f));
        zero = h;
        self->f1800.f20 = Pack(zero, e->x, e->y);
        v4si scale = Vec4(0.8f, 0.8f, 1.0f, 1.0f);
        TextMenu_setText(&self->f1800, 0, 0, Pack(zero, 0.125f, 40.0f / pictureHeight), scale, "monitor", "mini_pause_end",
                      Octaword_fromText("default"));
        TextMenu_setText(&self->f1800, 0, 1, Pack(zero, 0.125f, 88.0f / pictureHeight), scale, "monitor", "mini_pause_inst",
                      Octaword_fromText("default"));
        TextMenu_setText(&self->f1800, 0, 2, Pack(zero, 0.125f, 136.0f / pictureHeight), scale, "monitor", "mini_pause_return",
                      Octaword_fromText("default"));
        TextMenu_createPointer(&self->f1800, 1, __builtin_mips5900_ppacw(zero, zero), 0.5f);
#else
        {
            /* matching device: keep the zero pair in t7 during the position load. */
            register v4si h asm("$15");
            /* matching device: pack lane values in the EE register. */
            __asm__("ppacw %0,%1,%2" : "=r"(h) : "r"(0.0f), "r"(0.0f));
            zero = h;
        }
        v4si *pp = &self->f1800.f20;
        v4si panel = Pack(zero, e->x, e->y);
        *pp = panel;
        s32 stage = language_current;
        /* matching device: keep the packed position live across the stage load. */
        __asm__("" : "+r"(stage) : "r"(panel));
        if (stage == 7) {
            TextMenu_setText(&self->f1800, 0, 0, Pack(zero, 0.125f, 0.089285709f), Vec4(0.45f, 0.8f, 1.0f, 1.0f), "monitor",
                          "mini_pause_end", Octaword_fromText("default"));
        } else {
            TextMenu_setText(&self->f1800, 0, 0, Pack(zero, 0.125f, 0.089285709f), Vec4(0.5f, 0.8f, 1.0f, 1.0f), "monitor",
                          "mini_pause_end", Octaword_fromText("default"));
        }
        {
            v4si z;
            /* matching device: reserve the low word of s4 until the zero pair is ready.
             * The unused output keeps the 64-bit save. The width is set before either use. */
            register f32 width asm("s4");
            __asm__("ppacw %0,%2,%3" : "=r"(z), "=r"(width) : "r"(0.0f), "r"(0.0f));
            width = 0.125f;
            f32 half = 0.5f;
            v4si scale = Vec4(half, 0.8f, 1.0f, 1.0f);
            TextMenu_setText(&self->f1800, 0, 1, Pack(z, width, 0.196428552f), scale, "monitor", "mini_pause_inst",
                          Octaword_fromText("default"));
            TextMenu_setText(&self->f1800, 0, 2, Pack(z, width, 0.303571403f), scale, "monitor", "mini_pause_return",
                          Octaword_fromText("default"));
            /* matching device: keep the zero pair live through the menu setup. */
            __asm__("" : "+f"(half) : "r"(z));
            TextMenu_createPointer(&self->f1800, 1, __builtin_mips5900_ppacw(z, z), half);
        }
#endif
        Task_nextStep(step);
    }
    /* fall through */
    case 2: {
        s32 i;
        s32 j;
        for (i = 0; i < *self->f165C; i++) {
            if (TextMenu_update(&self->f1800, i, 2, 0)) {
                sound_play(Octaword_fromText("COM3_NSYS_Cursor"));
                break;
            }
        }
        for (j = 0; j < *self->f165C; j++) {
            Pad *p = &menuKeys[j];
            s32 four = 4;

            if ((s32)MenuKeys_get(p, 0) == 5) {
                sound_play(Octaword_fromText("COM3_NSYS_OK"));
                TextMenu_clear(&self->f1800);
                self->f23C.set(28, four, 0.0f);
                self->f23C.set(30, four, 0.0f);
                Pair sel = *(Pair *)CursorGrid_getPlace(&self->f1800);
                if (sel.b == 1) {
                    Task_nextStep(step);
                    return;
                }
                if (sel.b != 0 || *self->f165C != 2) {
                    self->f23C.state[27] = -1;
                }
                MenuMusic_fadeTo(self->f16F8, 1.0f, 0.25f);
                Task_setStep(step, 0xB);
                Task_pushStep(step, 9, 0);
                break;
            }
            if ((s32)MenuKeys_get(p, 0) == 9 || (s32)MenuKeys_get(p, 0) == 6) {
                sound_play(Octaword_fromText("COM3_NSYS_Cansel"));
                TextMenu_setPlace(&self->f1800, 0, 2);
                TextMenu_clear(&self->f1800);
                self->f23C.state[27] = -1;
                self->f23C.set(28, four, 0.0f);
                self->f23C.set(30, four, 0.0f);
                MenuMusic_fadeTo(self->f16F8, 1.0f, 0.25f);
                Task_setStep(step, 0xB);
                Task_pushStep(step, 9, 0);
                break;
            }
        }
        break;
    }
    case 3:
        Task_setStep(step, 4);
        break;
    case 4:
        self->f18C0 = 0;
        self->f7CC = 4;
        self->f7D0 = 4;
        self->f7D4 = 3;
        self->f7D8 = 3;
        self->f23C.state[29] = 2;
        Task_nextStep(step);
        /* fall through */
    case 5:
        showPage(self, inst);
        Task_nextStep(step);
        break;
    case 6: {
        s32 i;
        for (i = 0; i < *self->f165C; i++) {
            Pad *p = &menuKeys[i];
            s32 k = 3;
            if ((s32)MenuKeys_get(p, 1) == k || (s32)MenuKeys_get(p, 1) == 7) {
                if (self->f18C0 > 0) {
                    sound_play(Octaword_fromText("COM3_NSYS_OK"));
                    self->f18C0--;
                    if (self->f18C0 == 0) {
                        self->f7CC = 4;
                        self->f7D0 = 4;
                    } else {
                        self->f7CC = k;
                        self->f7D0 = k;
                        self->f7D4 = k;
                        self->f7D8 = k;
                    }
                    Task_setStep(step, 5);
                }
                break;
            }
            k = 4;
            if ((s32)MenuKeys_get(p, 1) == k || (s32)MenuKeys_get(p, 1) == 8 || (s32)MenuKeys_get(p, 0) == 5) {
                if (self->f18C0 < 2) {
                    sound_play(Octaword_fromText("COM3_NSYS_OK"));
                    self->f18C0++;
                    if (self->f18C0 == 2) {
                        self->f7D4 = 4;
                        self->f7D8 = 4;
                    } else {
                        self->f7CC = 3;
                        self->f7D0 = 3;
                        self->f7D4 = 3;
                        self->f7D8 = 3;
                    }
                    Task_setStep(step, 5);
                }
                break;
            }
            if ((s32)MenuKeys_get(p, 0) == 6 || (pads_states[i].f4 & 2)) {
                sound_play(Octaword_fromText("COM3_NSYS_Cansel"));
                if ((u8)SHandle_isAlive(self->f18C4)) {
                    CTask_kill((void *)SHandle_h2p(self->f18C4));
                }
                self->f23C.state[29] = k;
                self->f23C.x[29] = 0.0f;
                self->f23C.state[27] = -1;
                self->f7CC = k;
                self->f7D0 = k;
                self->f7D4 = k;
                self->f7D8 = k;
                MenuMusic_fadeTo(self->f16F8, 1.0f, 0.25f);
                Task_setStep(step, 0xB);
                Task_pushStep(step, 9, 0);
                break;
            }
        }
        break;
    }
    case 8:
#ifdef VERSION_SCPS_15096
        self->f17E8 = 0.0f;
        self->f17EC = 0.15f;
#else
        self->f17EC = 0.15f;
        self->f17E8 = 0.0f;
#endif
        self->f17F0 = 128.0f / (game_pictureRate * self->f17EC);
        Task_setStep(step, 10);
        break;
    case 9:
        self->f17EC = 0.15f;
        self->f17E8 = 128.0f;
        self->f17F0 = -128.0f / (game_pictureRate * self->f17EC);
        Task_setStep(step, 10);
        break;
    case 10: {
        s32 i;
        self->f17E8 += self->f17F0;
        if (self->f17E8 > 128.0f) {
            self->f17E8 = 128.0f;
            Task_popStep(step);
        } else if (self->f17E8 < 0.0f) {
            self->f17E8 = 0.0f;
            Task_popStep(step);
        }
        for (i = 0; i < 4; i++) {
            Sub *sub = &self->f17E4->sub;
            sub->col[i] = (sub->col[i] & 0xFFFFFF) | ((u32)(self->f17E8 * 0.7f) << 24);
        }
        break;
    }
    case 11:
        self->f740 = 0;
        Sprite_setPriority(self->f17E4, 9, 1);
        spriteLayers_delete(1);
        if (step) {
            step->v1();
        }
        break;
    }
}
