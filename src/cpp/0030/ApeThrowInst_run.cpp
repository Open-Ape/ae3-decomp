#include "common.h"
#include "screen_layout.h"

typedef int v4si __attribute__((vector_size(16)));

static inline v4si Vec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return __builtin_mips5900_ppacw(zw, xy);
}
// (x, y, 1, 1). The parameters are const, so the compiler uses the literal arguments where the body uses them: the
// (1, 1) half is built first, as in retail.
static inline s128 Vec2(const f32 x, const f32 y)
{
    v4si xy, zw;
    __asm__("ppacw %0,%2,%1" : "=r"(zw) : "r"(1.0f), "r"(1.0f));
    __asm__("ppacw %0,%2,%1" : "=r"(xy) : "r"(x), "r"(y));
    v4si packed = __builtin_mips5900_ppacw(zw, xy);
    return (s128)packed;
}
struct Step;
struct Name {
    s128 a, b;
};
struct Pad {
    u8 pad[0x10];
};
struct Menu {
    u8 pad[0x8C];
    s32 f2C4;
    s32 f2C8;
    s32 f2CC;
    s32 f2D0;
    s32 f2D4;
};
struct Obj {
    u8 pad0[0x238];
    Menu f238;
    u8 pad2D8[0x4BC - 0x2D8];
    f32 f4BC;
    u8 pad4C0[0x5BC - 0x4C0];
    f32 f5BC;
    u8 pad5C0[0x740 - 0x5C0];
    v4si f740;
    v4si f750;
    u32 pad760;
    s32 f764;
    s32 f768;
    void Camera(Step *) __asm__("ApeThrowInst_runCamera");
};
typedef void (Obj::*Handler)(Step *);
extern "C" {
extern Pad menuKeys[];
u32 Task_getStep(Step *);
void Task_popStep(Step *);
void TaskList_deleteAll(Obj *);
void *ApeThrowInst_addTask(void *, const char *, Handler, s32);
bool spriteLayers_create(s32, s32, s32);
s32 spriteLayers_addTexture(s32, const char *);
void spriteLayers_delete(s32);
void GameLayoutSet_load(Menu *, s32, s32, const char *, const char *, const char *);
void GameLayoutSet_takePicture(Menu *, s32, s32, const char *);
void GameLayoutSet_clear(Menu *);
void GameLayoutSet_update(Menu *);
s32 SHandle_isAlive(s32);
void *SHandle_h2p(s32);
void CTask_kill(void *);
Name Octaword_fromText(const char *) throw();
s32 sound_play(const Name &);
s32 text_create(const char *, const char *, const Name &);
void TextLabel_setScale(void *, s128);
u8 TextLabel_mute(void *);
void TextLabel_setStays(void *, s32);
void TextLabel_setInstant(void *, s32);
void TextLabel_setFadesIn(void *, s32);
void Task_setStep(Step *, s32);
void Task_pushStep(Step *, s32, s32);
void Task_nextStep(Step *);
void *MenuKeys_get(Pad *, s32);
void screenFade_fromBlack(f32);
void screenFade_toBlack(f32);
s32 screenFade_isBusy(void);
void ApeThrowInst_run(Obj *self, Step *step);
}

// One page of the manual: drop the old monitor, create the one for page f768 and place it.
static inline void Show(Obj *self, const char **inst)
{
    if ((u8)SHandle_isAlive(self->f764)) {
        CTask_kill(SHandle_h2p(self->f764));
    }
    self->f764 = text_create("monitor", inst[self->f768], Octaword_fromText("minigame_manual"));
    PLACE_TEXT_WITH(Vec2, SHandle_h2p(self->f764), 49.0f, 88.0f);
    TextLabel_setScale(SHandle_h2p(self->f764), Vec2(0.73f, 0.82f));
    TextLabel_mute(SHandle_h2p(self->f764));
    TextLabel_setStays(SHandle_h2p(self->f764), 1);
    TextLabel_setInstant(SHandle_h2p(self->f764), 1);
    TextLabel_setFadesIn(SHandle_h2p(self->f764), 0);
}

/* Main sequence of the instructions: shows three pages of text that the players turn forwards and backwards, until
 * somebody cancels. */
void ApeThrowInst_run(Obj *self, Step *step)
{
    const char *inst[3] = { "apethrow_inst1", "apethrow_inst2", "apethrow_inst3" };

    switch (Task_getStep(step)) {
    case 0:
        self->f740 = Vec4(-639.9236f, 6.0f, 292.30127f, 0.0f);
        self->f750 = Vec4(-573.6074f, 31.621994f, 254.29938f, 0.0f);
        ApeThrowInst_addTask(self, "Camera", &Obj::Camera, 0x10);
        spriteLayers_create(3, 0x40, 8);
        spriteLayers_addTexture(3, "text_base");
        GameLayoutSet_load(&self->f238, 0, 3, "/minigame/apethrow/static", "ui", "ui_botan02");
        self->f4BC = self->f5BC;
        GameLayoutSet_load(&self->f238, 1, 3, "/minigame/apethrow/static", "ui", "textbox_l");
        GameLayoutSet_load(&self->f238, 2, 3, "/minigame/apethrow/static", "ui", "ath_arrow");
        self->f238.f2C4 = 2;
        GameLayoutSet_takePicture(&self->f238, 3, 2, "arrowLeft2");
        self->f238.f2C8 = 4;
        GameLayoutSet_takePicture(&self->f238, 4, 2, "arrowLeft3");
        self->f238.f2CC = 4;
        GameLayoutSet_takePicture(&self->f238, 5, 2, "arrowRight2");
        self->f238.f2D0 = 3;
        GameLayoutSet_takePicture(&self->f238, 6, 2, "arrowRight3");
        self->f238.f2D4 = 3;
        self->f768 = 0;
        Show(self, inst);
        Task_setStep(step, 2);
        Task_pushStep(step, 3, 0);
        break;
    case 1:
        Show(self, inst);
        Task_nextStep(step);
#ifdef VERSION_SCPS_15096
        /* matching device: with something after the last call, the compiler loads the 1.0 of the position before it
           stores the new monitor. */
        __asm__("" : : "r"(self));
#endif
        break;
    case 2: {
        s32 i;

        for (i = 0; i < 2; i++) {
            Pad *p = &menuKeys[i];

            if ((s32)MenuKeys_get(p, 1) == 3 || (s32)MenuKeys_get(p, 1) == 7) {
                if (self->f768 > 0) {
                    sound_play(Octaword_fromText("COM3_NSYS_OK"));
                    self->f768--;
                    if (self->f768 == 0) {
                        self->f238.f2C8 = 4;
                        self->f238.f2CC = 4;
                    } else {
                        self->f238.f2C8 = 3;
                        self->f238.f2CC = 3;
                        self->f238.f2D0 = 3;
                        self->f238.f2D4 = 3;
                    }
                    Task_setStep(step, 1);
                }
                break;
            } else if ((s32)MenuKeys_get(p, 1) == 4 || (s32)MenuKeys_get(p, 1) == 8 ||
                       (s32)MenuKeys_get(p, 0) == 5) {
                if (self->f768 < 2) {
                    sound_play(Octaword_fromText("COM3_NSYS_OK"));
                    self->f768++;
                    Task_setStep(step, 1);
                    if (self->f768 == 2) {
                        self->f238.f2D0 = 4;
                        self->f238.f2D4 = 4;
                    } else {
                        self->f238.f2C8 = 3;
                        self->f238.f2CC = 3;
                        self->f238.f2D0 = 3;
                        self->f238.f2D4 = 3;
                    }
                }
                break;
            } else if ((s32)MenuKeys_get(p, 0) == 6) {
                sound_play(Octaword_fromText("COM3_NSYS_Cansel"));
                Task_setStep(step, 6);
                Task_pushStep(step, 4, 0);
                break;
            }
        }
        break;
    }
    case 3:
        screenFade_fromBlack(0.25f);
        Task_setStep(step, 5);
        break;
    case 4:
        screenFade_toBlack(0.25f);
        Task_setStep(step, 5);
        break;
    case 5:
        if (!screenFade_isBusy()) {
            Task_popStep(step);
        }
        break;
    case 6:
        if ((u8)SHandle_isAlive(self->f764)) {
            CTask_kill(SHandle_h2p(self->f764));
        }
        GameLayoutSet_clear(&self->f238);
        spriteLayers_delete(3);
        TaskList_deleteAll(self);
        break;
    }
    GameLayoutSet_update(&self->f238);
}
