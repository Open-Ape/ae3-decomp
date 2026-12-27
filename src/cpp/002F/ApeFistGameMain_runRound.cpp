#include "common.h"
#include "name_compare.h"

typedef int v4si __attribute__((vector_size(16)));

static inline s128 Vec4(f32 x, f32 y, f32 z, f32 w)
{
    u128 xy;
    u128 zw;
    /* matching device: pack pairs of floating-point lanes before combining the vector. */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (s128)__builtin_mips5900_ppacw((v4si)zw, (v4si)xy);
}

/* matching device: read one lane of a vector through the EE register file. */
static inline f32 Lane(v4si v, s32 i)
{
    u128 t;
    /* matching device: extract the selected lane with mtsab and qfsrv. */
    __asm__("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(i * 4), "r"(v));
    f32 f;
    /* matching device: read the low word as a float. */
    __asm__("sll %0,%1,0" : "=r"(f) : "0"(t));
    return f;
}

struct LaneRef {
    s128 *p;
    s32 n;
    s32 unused; /* matching device: a third word keeps the reference in memory. */
};

struct Name {
    s128 a, b;
    bool operator==(const Name &o) const { return sameName(a, o.a) && sameName(b, o.b); }
};

struct Pair {
    s32 a, b;
};

struct Pad {
    u8 pad[0x10];
};

struct PadInfo {
    u32 held;
    u32 pressed;
    u8 pad8[0x10];
};

struct Step {
    virtual void v0();
    virtual void v1();
};

/* Fighter, menu and stage layouts are inferred from the calls and field accesses. */
struct Model {
    u8 pad0[0xF0];
    bool visible;
};

struct Fighter {
    u8 pad0[0x240];
    f32 life;
    u8 pad244[0x2B8 - 0x244];
    s32 kind;
    u8 pad2BC[0x2C8 - 0x2BC];
    s32 frames;
    u8 pad2CC[0x2D31 - 0x2CC];
    bool active;
    bool shown;
};

struct Slots {
    s32 group[32];
    s32 state[32];
    s32 flags[32];
    s32 index[32];
    f32 scale[32];
    f32 time[32];

    void setState(s32 i, s32 value) { state[i] = value; }
    void setTime(s32 i, f32 value) { time[i] = value; }
};

struct Menu {
    s32 f0;
    Slots slots;
};

struct Snd {
    u8 pad0[0x10];
    Name name;
    s32 handle;
    bool playing;
    f32 volume;
    Name GetName() { return name; }
};

struct Players {
    s32 count;
    s32 wins[2];
};

struct Pose {
    s128 angle;
    u8 pad10[0x70];
};

struct Arena {
    u8 pad0[8];
    s32 kind;
    u8 padC[0x34];
};

struct Obj {
    u8 pad0[0x23C];
    Menu ui;
    u8 pad53C[0xC70 - 0x23C - sizeof(Menu)];
    s32 winner;
    u8 padC74[0xC80 - 0xC74];
    s128 eye;
    s128 target;
    u8 padCA0[0xCA8 - 0xCA0];
    Model *models[2];
    Fighter *fighters[2];
    u8 padCB8[0xCC4 - 0xCB8];
    Players *players;
    u8 padCC8[0xD10 - 0xCC8];
    s32 phase;
    f32 replay;
    f32 speed;
    bool replaying;
    s32 streak;
    f32 time;
    s32 rounds;
    s32 score[2];
    u8 padD34[0xD3C - 0xD34];
    s32 pose;
    u8 padD40[0xD48 - 0xD40];
    s32 arena;
    u8 padD4C[0xD54 - 0xD4C];
    Snd *bgm;
    u8 padD58[0xD70 - 0xD58];
    s32 choice;
    void Camera(Step *) __asm__("ApeFistGameMain_runCamera");
    void Pause(Step *) __asm__("ApeFistGameMain_runPause");
};
typedef void (Obj::*Handler)(Step *);

extern "C" {
extern s32 game_buildKind;
extern f32 game_pictureRate;
extern f32 game_pictureTime;
extern PadInfo pads_states[];
extern Pose D_006954D0[];
extern f32 D_00695440[];
extern Arena D_00695720[];
extern s128 D_00695E40[][2];
extern s32 D_00695F00[];
extern s32 D_00695F18[][10];
extern u8 gameRandom[];
extern Pad menuKeys[];
void effects_removeAll(void);
s32 Task_getStep(Step *);
void Task_pushStep(Step *, s32, s32);
void Task_setStep(Step *, s32);
void Task_nextStep(Step *);
void Task_popStep(Step *);
Obj *Task_getOwner(Step *);
Step *TaskList_find(Obj *, const char *);
void TaskList_deleteAll(Obj *);
void MenuMusic_fadeTo(void *, f32, f32);
void *CursorGrid_getPlace(void *);
void screenFade_fromBlack(f32);
void screenFade_toBlack(f32);
s32 screenFade_isBusy(void);
void screenFade_toWhite(f32);
void screenFade_fromWhite(f32);
void *getGameValues(void);
void Puppet_setAngle(Model *, f32);
s32 Puppet_setMotion(Model *, const Name &, u8, u32, f32);
void Puppet_applyMotions(Model *);
f32 Puppet_getMotionLength(Model *, s32, s32);
void Puppet_preDraw(Model *);
void Puppet_draw(Model *);
void ApeFistChar_showReplayFrame(Fighter *, f32);
void ApeFistGameMain_showNames(Obj *, u8);
void ApeFistGameMain_showTime(Obj *);
void ApeFistGameMain_updateFighters(Obj *);
void ApeFistGameMain_showScore(Obj *);
Name Octaword_fromText(const char *) throw();
s32 sound_play(const Name &);
void bgm_play(s32);
void bgm_stop(s32, u8);
void bgm_setVolume(s32, f32);
s32 sound_playUnfiltered(const Name &);
s32 Random_int(void *, s32, s32);
s32 secondsToFrames(f32);
s32 Variables_getNumber(void *, const Name &);
void *MenuKeys_get(Pad *, s32);
void *ApeFistGameMain_addTask(Obj *, const char *, Handler, s32);
void ApeFistGameMain_runRound(Obj *self, Step *step);
}

static inline void Start(Snd *s)
{
    bgm_play(s->handle);
    bgm_setVolume(s->handle, s->volume);
    s->playing = 1;
}

static inline void SetMotion(Model *m, const char *name)
{
    Name key = Octaword_fromText(name);

    if (Puppet_setMotion(m, key, 1, 0, 0.0f)) {
        Puppet_applyMotions(m);
    }
    Puppet_getMotionLength(m, 0, 0);
}

/* As SetMotion, for the last motion of a block. */
static inline void SetLastMotion(Model *m, const char *name)
{
    Name key = Octaword_fromText(name);

    /* matching device: separate the argument moves from the call before them, so that they are ordered freely. */
    __asm__("");
    if (Puppet_setMotion(m, key, 1, 0, 0.0f)) {
        Puppet_applyMotions(m);
    }
    Puppet_getMotionLength(m, 0, 0);
}

static inline void FadeOut(Snd *s, f32 seconds)
{
    MenuMusic_fadeTo(s, 0.0f, seconds);
}

static inline void ResetCamera(Obj *self)
{
    self->eye = Vec4(0.0f, 0.0f, 1.0f, 0.0f);
    self->target = Vec4(0.0f, 7.0f, 0.0f, 0.0f);
}

/* Task of one round: start signal, fight with time limit, knock-out or time-up, scores, replay and the picture for
 * victory or game over; also opens the pause menu. */
void ApeFistGameMain_runRound(Obj *self, Step *step)
{
    for (s32 i = 0; i < self->players->count; i++) {
        if (i == 1 && !game_buildKind && !(pads_states[1].held & 0x400)) {
            break;
        }
        if ((pads_states[i].pressed & 2) && Task_getStep(step) > 0 && Task_getStep(step) < 6) {
            sound_play(Octaword_fromText("COM3_NSYS_OK"));
            Task_pushStep(step, 0x13, 0);
            break;
        }
    }

    switch (Task_getStep(step)) {
    case 0: {
        f32 one = 1.0f;

        self->time = D_00695440[Variables_getNumber(getGameValues(), Octaword_fromText("apefist_time"))];
        ApeFistGameMain_showTime(self);
        self->phase = 1;
        self->ui.slots.setTime(20, 0.0f);
        self->ui.slots.setState(20, 1);
        self->ui.slots.setTime(1, one);
        self->ui.slots.setTime(2, one);
        self->ui.slots.setTime(3, one);
        self->ui.slots.setTime(4, one);
        ApeFistGameMain_showScore(self);
        self->eye = Vec4(0.0f, 0.0f, one, 0.0f);
        self->target = Vec4(0.0f, 7.0f, 0.0f, 0.0f);
        ApeFistGameMain_addTask(self, "Camera", &Obj::Camera, 0x10);
        {
            Snd *s = self->bgm;

            if (!s->playing || s->volume < one) {
                bgm_stop(s->handle, 0);
                s->playing = 0;
                MenuMusic_fadeTo(self->bgm, one, 0.0f);
                Start(self->bgm);
            }
        }
        Task_nextStep(step);
        if (self->arena != -1 && D_00695720[self->arena].kind == 1 && self->score[0] == 0 && self->score[1] == 0) {
            Task_pushStep(step, 0x1C, 0);
        } else {
            Task_pushStep(step, 0x1A, 0);
        }
        break;
    }
    case 1:
        Task_setStep(step, 3);
        Task_pushStep(step, 2, secondsToFrames(0.9f));
        break;
    case 3:
        sound_playUnfiltered(Octaword_fromText("mini02_SYS_fight"));
        Task_nextStep(step);
        break;
    case 4:
        if (self->ui.slots.state[20] == 0) {
            self->fighters[0]->active = 1;
            self->fighters[0]->shown = 1;
            self->fighters[1]->active = 1;
            self->fighters[1]->shown = 1;
            self->ui.slots.setState(20, 4);
            Task_nextStep(step);
        }
        break;
    case 5:
        if (self->time >= 0.0f) {
            self->time -= game_pictureTime;
        } else if (self->time != -1.0f) {
            Task_setStep(step, 0x15);
            break;
        }
        ApeFistGameMain_showTime(self);
        if (self->fighters[0]->life == 0.0f || self->fighters[1]->life == 0.0f) {
            self->fighters[0]->active = 0;
            self->fighters[1]->active = 0;
            Task_setStep(step, 6);
        }
        break;
    case 6:
        self->ui.slots.setTime(21, 0.0f);
        self->ui.slots.setState(21, 1);
        Task_nextStep(step);
        Task_pushStep(step, 0x80000000, secondsToFrames(0.4f));
        break;
    case 7:
        sound_playUnfiltered(Octaword_fromText("mini02_SYS_ko"));
        Task_nextStep(step);
        break;
    case 8:
        if (self->ui.slots.state[21] == 0) {
            Task_nextStep(step);
            Task_pushStep(step, 0x80000000, secondsToFrames(1.0f));
        }
        break;
    case 9:
        self->ui.slots.setState(21, 4);
        if (self->fighters[0]->life > 0.0f) {
            self->score[0]++;
        } else {
            self->score[1]++;
        }
        if (self->players->count == 2) {
            if (self->score[0] >= self->rounds && self->players->wins[0] < 99) {
                self->players->wins[0]++;
            }
            if (self->score[1] >= self->rounds && self->players->wins[1] < 99) {
                self->players->wins[1]++;
            }
        } else if (self->score[0] >= self->rounds) {
            self->streak++;
        }
        ApeFistGameMain_showScore(self);
        self->fighters[0]->shown = 0;
        self->fighters[1]->shown = 0;
        Task_nextStep(step);
        Task_pushStep(step, 0x1B, 0);
        Task_pushStep(step, 0x80000000, secondsToFrames(2.0f));
        break;
    case 10:
        self->phase = 0;
        Task_setStep(step, 0xB);
        break;
    case 11: {
        self->replay = 0.0f;
        self->phase = 2;
        self->speed = 0.5f;
        ApeFistChar_showReplayFrame(self->fighters[0], self->replay);
        ApeFistChar_showReplayFrame(self->fighters[1], self->replay);
        ApeFistGameMain_showNames(self, 0);
        for (s32 i = 0; i < 20; i++) {
            self->ui.slots.setState(i, 4);
        }
        self->ui.slots.setTime(23, 0.0f);
        self->ui.slots.setState(20, 4);
        self->ui.slots.setState(21, 4);
        self->ui.slots.setState(22, 4);
        self->ui.slots.setState(23, 2);
        self->ui.slots.setState(24, 4);
        self->winner = self->fighters[0]->life <= 0.0f;
        s32 kind = self->fighters[self->winner]->kind;
        s32 shot = D_00695F18[kind][Random_int(gameRandom, 0, 10)];
        self->eye = D_00695E40[shot][0];
        self->target = (*(D_00695E40 + shot))[1];
        Task_setStep(TaskList_find(self, "Camera"), D_00695F00[shot]);
        Task_nextStep(step);
        Task_pushStep(step, 0x1A, 0);
        break;
    }
    case 12:
        for (s32 i = 0; i < self->players->count; i++) {
            Pad *p = &menuKeys[i];

            if ((s32)MenuKeys_get(p, 0) == 5 || (s32)MenuKeys_get(p, 0) == 6 || (s32)MenuKeys_get(p, 0) == 9) {
                if (self->score[0] >= self->rounds || self->score[1] >= self->rounds) {
                    Task_setStep(step, 0xD);
                } else {
                    Task_setStep(step, 0x21);
                }
                Task_pushStep(step, 0x1B, 0);
                break;
            }
        }
        if (self->replay > 300.0f - game_pictureRate * 0.5f || !self->replaying) {
            self->phase = 3;
            self->ui.slots.setState(23, 4);
            if (self->score[0] >= self->rounds || self->score[1] >= self->rounds) {
                ResetCamera(self);
                Task_setStep(TaskList_find(self, "Camera"), 0);
            }
            Task_setStep(step, 0xE);
        }
        break;
    case 13:
        effects_removeAll();
        self->ui.slots.setState(23, 4);
        self->replay = self->fighters[0]->frames - 2.0f;
        ApeFistChar_showReplayFrame(self->fighters[0], self->replay);
        ApeFistChar_showReplayFrame(self->fighters[1], self->replay);
        self->phase = 3;
        if (self->score[0] >= self->rounds || self->score[1] >= self->rounds) {
            ResetCamera(self);
            Task_setStep(TaskList_find(self, "Camera"), 0);
        }
        Task_setStep(step, 0xE);
        Task_pushStep(step, 0x1A, 0);
        break;
    case 14: {
        LaneRef left;
        LaneRef right;

        self->ui.slots.setState(21, 4);
        if (self->score[0] >= self->rounds) {
            s32 on = 1;

            SetMotion(self->models[0], "ape_nrm_gmfnd_b");
            left.n = on;
            left.p = &D_006954D0[self->pose].angle;
            self->models[0]->visible = on;
            Puppet_setAngle(self->models[0], Lane((v4si)*left.p, 1));
            Task_setStep(step, 0xF);
        } else if (self->score[1] >= self->rounds) {
            s32 on = 1;

            SetMotion(self->models[1], "ape_nrm_gmfnd_b");
            right.n = on;
            right.p = &D_006954D0[self->pose].angle;
            self->models[1]->visible = on;
            Puppet_setAngle(self->models[1], Lane((v4si)*right.p, 1));
            if (self->players->count == 1) {
                Task_setStep(step, 0x11);
            } else {
                SetMotion(self->models[1], "ape_nrm_gmfnd_b");
                self->models[1]->visible = 1;
                Task_setStep(step, 0xF);
            }
        } else {
            Task_setStep(step, 0x21);
            Task_pushStep(step, 0x1B, 0);
            Task_pushStep(step, 0x80000000, secondsToFrames(1.0f));
        }
        break;
    }
    case 15:
        if (!(self->bgm->GetName() == Octaword_fromText("s_28"))) {
            FadeOut(self->bgm, 2.0f);
        }
        sound_playUnfiltered(Octaword_fromText("mini02_SYS_win"));
        self->ui.slots.setTime(22, 0.0f);
        self->ui.slots.setState(22, 1);
        Task_nextStep(step);
        break;
    case 16:
        Task_setStep(step, 0x21);
        Task_pushStep(step, 0x1B, 0);
        Task_pushStep(step, 0x1F, secondsToFrames(4.0f));
        break;
    case 17:
        FadeOut(self->bgm, 2.0f);
        sound_playUnfiltered(Octaword_fromText("mini02_SYS_gameover"));
        self->ui.slots.setTime(24, 0.0f);
        self->ui.slots.setState(24, 1);
        Task_nextStep(step);
        break;
    case 18:
        if (self->ui.slots.state[24] == 0) {
            Task_setStep(step, 0x21);
            Task_pushStep(step, 0x1B, 0);
            Task_pushStep(step, 0x1F, secondsToFrames(2.0f));
        }
        break;
    case 19: {
        ApeFistGameMain_addTask(self, "Pause", &Obj::Pause, 0x10);
        Step *camera = TaskList_find(self, "Camera");
        if (camera) {
            Task_pushStep(camera, 0x80000001, 0);
        }
        Task_nextStep(step);
    }
    /* fall through */
    case 20:
        if (!TaskList_find(self, "Pause")) {
            Pair sel = *(Pair *)CursorGrid_getPlace(&self->choice);

            if (sel.b == 0) {
                if (self->bgm->GetName() == Octaword_fromText("s_28")) {
                    FadeOut(self->bgm, 0.25f);
                }
                Task_setStep(step, 0x20);
                Task_pushStep(step, 0x1B, 0);
            } else {
                Step *camera = TaskList_find(self, "Camera");

                if (camera) {
                    Task_popStep(camera);
                }
                Task_popStep(step);
            }
        }
        for (s32 i = 0; i < 2; i++) {
            Model **m = (Model **)((u8 *)self + i * 4 + 0xCA8);

            Puppet_preDraw(*m);
            Puppet_draw(*m);
        }
        return;
    case 21:
        self->fighters[0]->active = 0;
        self->fighters[1]->active = 0;
        self->ui.slots.setTime(28, 0.0f);
        self->ui.slots.setState(28, 1);
        Task_nextStep(step);
        Task_pushStep(step, 0x80000000, secondsToFrames(0.3f));
        break;
    case 22:
        sound_playUnfiltered(Octaword_fromText("mini02_SYS_timeup"));
        Task_nextStep(step);
        break;
    case 23:
        if (self->ui.slots.state[28] == 0) {
            if (self->fighters[0]->life == self->fighters[1]->life) {
                self->score[0]++;
                self->score[1]++;
                SetMotion(self->models[0], "ape_nrm_kayui_b");
                self->models[0]->visible = 0;
                SetMotion(self->models[1], "ape_nrm_kayui_b");
                self->models[1]->visible = 0;
                if (self->score[0] >= self->rounds || self->score[1] >= self->rounds) {
                    if (self->score[0] > self->score[1]) {
                        SetLastMotion(self->models[0], "ape_nrm_gmfnd_b");
                        self->models[0]->visible = 1;
                    } else if (self->score[0] < self->score[1]) {
                        SetLastMotion(self->models[1], "ape_nrm_gmfnd_b");
                        self->models[1]->visible = 1;
                    }
                }
            } else if (self->fighters[0]->life > self->fighters[1]->life) {
                SetMotion(self->models[0], "ape_nrm_gmfnd_b");
                self->models[0]->visible = 1;
                SetMotion(self->models[1], "ape_nrm_kayui_b");
                self->models[1]->visible = 0;
                self->score[0]++;
            } else {
                SetMotion(self->models[0], "ape_nrm_kayui_b");
                self->models[0]->visible = 0;
                SetMotion(self->models[1], "ape_nrm_gmfnd_b");
                self->models[1]->visible = 1;
                self->score[1]++;
            }
            if (self->score[0] != self->score[1]) {
                if (self->players->count == 2) {
                    if (self->score[0] >= self->rounds && self->players->wins[0] < 99) {
                        self->players->wins[0]++;
                    }
                    if (self->score[1] >= self->rounds && self->players->wins[1] < 99) {
                        self->players->wins[1]++;
                    }
                } else if (self->score[0] >= self->rounds) {
                    self->streak++;
                }
            }
            ApeFistGameMain_showScore(self);
            Task_nextStep(step);
        }
        break;
    case 24:
        self->ui.slots.setState(28, -1);
        Task_nextStep(step);
        break;
    case 25:
        if (self->ui.slots.state[28] == 0) {
            if (self->score[0] >= self->rounds && self->score[1] >= self->rounds) {
                Task_setStep(step, 0x11);
            } else if (self->score[0] >= self->rounds) {
                Task_setStep(step, 0xF);
            } else if (self->score[1] >= self->rounds) {
                if (self->players->count == 1) {
                    Task_setStep(step, 0x11);
                } else {
                    Task_setStep(step, 0xF);
                }
            } else {
                Task_setStep(step, 0x21);
                Task_pushStep(step, 0x1B, 0);
                Task_pushStep(step, 0x80000000, secondsToFrames(1.0f));
            }
        }
        break;
    case 26:
        screenFade_fromBlack(0.25f);
        Task_setStep(step, 0x1E);
        break;
    case 27:
        screenFade_toBlack(0.25f);
        Task_setStep(step, 0x1E);
        break;
    case 28:
        screenFade_fromWhite(0.5f);
        Task_setStep(step, 0x1E);
        break;
    case 29:
        screenFade_toWhite(0.5f);
        Task_setStep(step, 0x1E);
        break;
    case 30:
        if (!screenFade_isBusy()) {
            Task_popStep(step);
        }
        break;
    case 31:
        for (s32 i = 0; i < self->players->count; i++) {
            Pad *p = &menuKeys[i];

            if ((s32)MenuKeys_get(p, 0) == 5 || (s32)MenuKeys_get(p, 0) == 6 || (s32)MenuKeys_get(p, 0) == 9) {
                Task_popStep(step);
                break;
            }
        }
        break;
    case 32:
        TaskList_deleteAll(Task_getOwner(step));
        return;
    case 33: {
        effects_removeAll();
        Step *camera = TaskList_find(self, "Camera");
        if (camera) {
            camera->v1();
        }
        if (step) {
            step->v1();
        }
        return;
    }
    }
    ApeFistGameMain_updateFighters(self);
}
