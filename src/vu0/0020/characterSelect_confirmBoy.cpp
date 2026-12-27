#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));

struct Component {
    u128 *value;
    s32 axis;
};

struct Camera {
    u128 pos;
    u128 target;
    f32 angle;
    f32 height;
};

struct Counter {
    s32 group;
    s32 slot;
    s32 slot2;
    s32 value;
    bool hidden;
};

struct State {
    s32 unk0;
    bool active;
};

struct Name {
    u128 a;
    u128 b;
};

struct Flagged {
    s32 unk0;
    bool flag;
};

struct Fader {
    u8 pad[0x18];
    bool flag;
};

struct Model {
    u8 pad[0x100];
    f32 time;
};

struct Rig {
    u128 v[4];
    Model *model;
    Model *model2;
};

extern "C" {
void SceneCamera_setAngle(s32, f32);
void SceneCamera_lookAt(s32, u128, u128, u128, f32);
void sound_play(Name *);
f32 fastSin(f32);
f32 fastCos(f32);
void *MenuKeys_get(void *, s32);
void WindowManager_construct(void *);
void WindowManager_close(void *, s32);
void StepRunner_change(void *, void (*)(void));
void YesNoAnswers_destruct(void *);
void YesNoAnswers_choose(void *, s32, f32);
s32 YesNoAnswers_isYes(void *);
void YesNoAnswers_update(void *);
void YesNoAnswers_draw(void *);
void Layout_setFlags(s32, s32);
void Layout_clearPictureFlags(s32, s32, u32);
void Layout_setPictureTextureFrame(s32, s32, f32);
f32 simd_Vector_get(u128, s32);
u128 simd_Vector_with(u128, s32, f32);
void simd_VectorElement_construct(Component *, u128 *, s32);
void SelectHelpPanel_draw(Fader *);
void BoySpecPanel_draw(void *);
void GirlSpecPanel_draw(void *);
void CharacterSelectModels_setBoyMotion(Rig *, s32);
void CharacterSelectModels_draw(Rig *);
void characterSelect_fadeOut(void);
void characterSelect_lookAtBoy(void);
void characterSelect_confirmBoy(void);

extern State D_006477F0;
extern Camera *D_006477F8;
extern Rig *D_006477FC;
extern Counter *D_00647800;
extern Flagged *D_00647804;
extern Flagged *D_00647808;
extern Fader *D_0064780C;
extern s32 D_0064943C;
extern s32 playerStatus;
extern s32 menuKeys;
extern void *windowManager;
extern Name D_006DE1B0;
extern Name D_006DE1D0;
extern Name D_006DE1F0;
extern bool D_0073B245;
extern bool D_0073B250;
extern s32 D_0073B254;
extern void *D_0073B258;
extern s32 D_0073B25C;
}

#define GET(c) simd_Vector_get(*(c).value, (c).axis)
#define SET(c, f) do { f32 f_ = (f); u128 *p_ = (c).value; *p_ = simd_Vector_with(*p_, (c).axis, f_); } while (0)

static inline void SetActive(State *state, s32 on) {
    state->active = on;
}

static inline void At(Component *c, u128 *v, s32 i) {
    simd_VectorElement_construct(c, v, i);
}

/* The boy was chosen: makes him the player's character, plays his cheer with voice and sound, then goes on to the
 * fade. The yes/no question in the code is never opened. */
void characterSelect_confirmBoy(void) {
    void *mgr;
    Counter *counter;
    Camera *cam;
    u128 *target;
    f32 s;
    f32 c;
    s32 obj;
    register v4sf up asm("vf1");
    v4sf down;
    register v4sf zero asm("vf0");
    Component d1, a1, d2, a2, d3, a3, d4, a4;
    void *dlg;
    void *pad;

    if (windowManager == 0) {
        void *p = operator new(0x1000);
        WindowManager_construct(p);
        windowManager = p;
    }
    mgr = windowManager;
    if (D_006477F0.active == 0) {
        D_0073B250 = 0;
        D_00647800->hidden = 1;
        D_00647804->flag = 0;
        D_0073B254 = -1;
        D_00647808->flag = 0;
        D_00647800->value = 1;
        SetActive(&D_006477F0, 1);
        playerStatus = 0;
        D_0073B25C = 0;
    }
    SelectHelpPanel_draw(D_0064780C);
    counter = D_00647800;
    Layout_setFlags(counter->group, 8);
    Layout_setPictureTextureFrame(counter->group, counter->slot, (f32) counter->value);
    if (counter->hidden != 0) {
        Layout_clearPictureFlags(counter->group, counter->slot2, 8);
    }
    BoySpecPanel_draw(D_00647804);
    GirlSpecPanel_draw(D_00647808);
    cam = D_006477F8;
    target = &cam->target;
    s = -fastSin(cam->angle);
    c = -fastCos(cam->angle);
    d1.value = target;
    d1.axis = 0;
    At(&a1, &cam->pos, 0);
    SET(d1, GET(a1) - s);
    At(&d2, target, 1);
    At(&a2, &cam->pos, 1);
    SET(d2, GET(a2));
    At(&d3, target, 2);
    At(&a3, &cam->pos, 2);
    SET(d3, GET(a3) - c);
    At(&d4, target, 1);
    At(&a4, target, 1);
    SET(d4, GET(a4) + cam->height);
    up = __builtin_mips5900_vsub(13, zero, zero, up);
    down = __builtin_mips5900_vsub(15, zero, zero, down);
    obj = D_0064943C;
    up = __builtin_mips5900_vaddbc(2, zero, zero, 8, up);
    down = __builtin_mips5900_vsub(15, down, up, down);
    { u128 t = cam->target; u128 p = cam->pos; SceneCamera_lookAt(obj, p, t, (u128) down, 0.0f); }
    SceneCamera_setAngle(obj, 60.0f);
    CharacterSelectModels_draw(D_006477FC);
    pad = &menuKeys;
    if (D_0073B250 != 0) {
        YesNoAnswers_draw(D_0073B258);
        YesNoAnswers_update(D_0073B258);
        if ((s32) MenuKeys_get(pad, 0) == 5) {
            if (D_0073B254 != -1) {
                WindowManager_close(mgr, D_0073B254);
            }
            dlg = D_0073B258;
            if (dlg != 0) {
                YesNoAnswers_destruct(dlg);
                operator delete(dlg);
            }
            D_0073B250 = 0;
            if (YesNoAnswers_isYes(D_0073B258) != 0) {
                D_00647800->hidden = 1;
                D_00647804->flag = 0;
                D_00647808->flag = 0;
                D_00647800->value = 1;
                D_0073B25C = 0;
                playerStatus = 0;
            } else {
                D_0064780C->flag = 0;
                StepRunner_change(&D_006477F0, characterSelect_lookAtBoy);
            }
        } else if ((s32) MenuKeys_get(pad, 0) == 6) {
            WindowManager_close(mgr, D_0073B254);
            dlg = D_0073B258;
            if (dlg != 0) {
                YesNoAnswers_destruct(dlg);
                operator delete(dlg);
            }
            D_0073B250 = 0;
            D_0064780C->flag = 0;
            StepRunner_change(&D_006477F0, characterSelect_lookAtBoy);
        } else if ((s32) MenuKeys_get(pad, 0) == 3) {
            YesNoAnswers_choose(D_0073B258, 0, 0.2f);
        } else if ((s32) MenuKeys_get(pad, 0) == 4) {
            YesNoAnswers_choose(D_0073B258, 1, 0.2f);
        }
    } else {
        if (D_0073B25C == 0x10) {
            CharacterSelectModels_setBoyMotion(D_006477FC, 2);
        }
        if (D_0073B25C == 0x14) {
            Name name = D_006DE1B0;
            sound_play(&name);
        }
        if (D_0073B25C == 0x60) {
            Name name = D_006DE1D0;
            sound_play(&name);
        }
        if (D_0073B25C == 0xAA) {
            Name name = D_006DE1F0;
            sound_play(&name);
        }
        D_0073B25C++;
        if (3.0f <= D_006477FC->model->time) {
            if (D_0073B254 != -1) {
                WindowManager_close(mgr, D_0073B254);
            }
            D_0073B245 = 1;
            StepRunner_change(&D_006477F0, characterSelect_fadeOut);
        }
    }
}
