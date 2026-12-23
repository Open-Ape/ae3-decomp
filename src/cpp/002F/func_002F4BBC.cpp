#include "common.h"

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

/* matching device: reduce the vector comparison to a scalar. */
static inline s32 Eq128(v4si a, v4si b)
{
    v4si t = __builtin_mips5900_pceqw(a, b);
    s32 r;
    /* matching device: reduce the four packed comparison flags to one. */
    __asm__("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(r) : "r"(t));
    return r;
}

struct Name {
    s128 a, b;
    bool operator==(const Name &o) const { return Eq128((v4si)a, (v4si)o.a) && Eq128((v4si)b, (v4si)o.b); }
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
    void Camera(Step *) __asm__("func_002F6A38");
    void Pause(Step *) __asm__("func_002F5FA8");
};
typedef void (Obj::*Handler)(Step *);

extern "C" {
extern s32 D_00635470;
extern f32 D_00635484;
extern f32 D_00635488;
extern PadInfo D_006496F8[];
extern Pose D_006954D0[];
extern f32 D_00695440[];
extern Arena D_00695720[];
extern s128 D_00695E40[][2];
extern s32 D_00695F00[];
extern s32 D_00695F18[][10];
extern u8 D_00698E48[];
extern Pad D_00699D38[];
void func_001656BC(void);
s32 func_0025B1E0(Step *);
void func_0025B208(Step *, s32, s32);
void func_0025B284(Step *, s32);
void func_0025B2AC(Step *);
void func_0025B2E0(Step *);
Obj *func_0025B540(Step *);
Step *func_0025B758(Obj *, const char *);
void func_0025B844(Obj *);
void func_0025AB24(void *, f32, f32);
void *func_00256F00(void *);
void func_0026CD6C(f32);
void func_0026CCF0(f32);
s32 func_0026CC60(void);
void func_0026CDE0(f32);
void func_0026CE64(f32);
void *func_002716BC(void);
void func_00276598(Model *, f32);
s32 func_00276B68(Model *, const Name &, u8, u32, f32);
void func_002767F4(Model *);
f32 func_002773D4(Model *, s32, s32);
void func_00278014(Model *);
void func_002782D0(Model *);
void func_002EEC54(Fighter *, f32);
void func_002F2DBC(Obj *, u8);
void func_002F4724(Obj *);
void func_002F4788(Obj *);
void func_002F48B4(Obj *);
Name Octaword_fromText(const char *) throw();
s32 func_00362178(const Name &);
void func_00362C94(s32);
void func_00362D14(s32, u8);
void func_00362DA4(s32, f32);
s32 func_00364818(const Name &);
s32 func_0036F508(void *, s32, s32);
s32 func_00370660(f32);
s32 func_003713F8(void *, const Name &);
void *func_0038AA78(Pad *, s32);
void *func_00554F84(Obj *, const char *, Handler, s32);
void func_002F4BBC(Obj *self, Step *step);
}

static inline void Start(Snd *s)
{
    func_00362C94(s->handle);
    func_00362DA4(s->handle, s->volume);
    s->playing = 1;
}

static inline void SetMotion(Model *m, const char *name)
{
    Name key = Octaword_fromText(name);

    if (func_00276B68(m, key, 1, 0, 0.0f)) {
        func_002767F4(m);
    }
    func_002773D4(m, 0, 0);
}

/* As SetMotion, for the last motion of a block. */
static inline void SetLastMotion(Model *m, const char *name)
{
    Name key = Octaword_fromText(name);

    /* matching device: separate the argument moves from the call before them, so that they are ordered freely. */
    __asm__("");
    if (func_00276B68(m, key, 1, 0, 0.0f)) {
        func_002767F4(m);
    }
    func_002773D4(m, 0, 0);
}

static inline void FadeOut(Snd *s, f32 seconds)
{
    func_0025AB24(s, 0.0f, seconds);
}

static inline void ResetCamera(Obj *self)
{
    self->eye = Vec4(0.0f, 0.0f, 1.0f, 0.0f);
    self->target = Vec4(0.0f, 7.0f, 0.0f, 0.0f);
}

void func_002F4BBC(Obj *self, Step *step)
{
    for (s32 i = 0; i < self->players->count; i++) {
        if (i == 1 && !D_00635470 && !(D_006496F8[1].held & 0x400)) {
            break;
        }
        if ((D_006496F8[i].pressed & 2) && func_0025B1E0(step) > 0 && func_0025B1E0(step) < 6) {
            func_00362178(Octaword_fromText("COM3_NSYS_OK"));
            func_0025B208(step, 0x13, 0);
            break;
        }
    }

    switch (func_0025B1E0(step)) {
    case 0: {
        f32 one = 1.0f;

        self->time = D_00695440[func_003713F8(func_002716BC(), Octaword_fromText("apefist_time"))];
        func_002F4724(self);
        self->phase = 1;
        self->ui.slots.setTime(20, 0.0f);
        self->ui.slots.setState(20, 1);
        self->ui.slots.setTime(1, one);
        self->ui.slots.setTime(2, one);
        self->ui.slots.setTime(3, one);
        self->ui.slots.setTime(4, one);
        func_002F48B4(self);
        self->eye = Vec4(0.0f, 0.0f, one, 0.0f);
        self->target = Vec4(0.0f, 7.0f, 0.0f, 0.0f);
        func_00554F84(self, "Camera", &Obj::Camera, 0x10);
        {
            Snd *s = self->bgm;

            if (!s->playing || s->volume < one) {
                func_00362D14(s->handle, 0);
                s->playing = 0;
                func_0025AB24(self->bgm, one, 0.0f);
                Start(self->bgm);
            }
        }
        func_0025B2AC(step);
        if (self->arena != -1 && D_00695720[self->arena].kind == 1 && self->score[0] == 0 && self->score[1] == 0) {
            func_0025B208(step, 0x1C, 0);
        } else {
            func_0025B208(step, 0x1A, 0);
        }
        break;
    }
    case 1:
        func_0025B284(step, 3);
        func_0025B208(step, 2, func_00370660(0.9f));
        break;
    case 3:
        func_00364818(Octaword_fromText("mini02_SYS_fight"));
        func_0025B2AC(step);
        break;
    case 4:
        if (self->ui.slots.state[20] == 0) {
            self->fighters[0]->active = 1;
            self->fighters[0]->shown = 1;
            self->fighters[1]->active = 1;
            self->fighters[1]->shown = 1;
            self->ui.slots.setState(20, 4);
            func_0025B2AC(step);
        }
        break;
    case 5:
        if (self->time >= 0.0f) {
            self->time -= D_00635488;
        } else if (self->time != -1.0f) {
            func_0025B284(step, 0x15);
            break;
        }
        func_002F4724(self);
        if (self->fighters[0]->life == 0.0f || self->fighters[1]->life == 0.0f) {
            self->fighters[0]->active = 0;
            self->fighters[1]->active = 0;
            func_0025B284(step, 6);
        }
        break;
    case 6:
        self->ui.slots.setTime(21, 0.0f);
        self->ui.slots.setState(21, 1);
        func_0025B2AC(step);
        func_0025B208(step, 0x80000000, func_00370660(0.4f));
        break;
    case 7:
        func_00364818(Octaword_fromText("mini02_SYS_ko"));
        func_0025B2AC(step);
        break;
    case 8:
        if (self->ui.slots.state[21] == 0) {
            func_0025B2AC(step);
            func_0025B208(step, 0x80000000, func_00370660(1.0f));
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
        func_002F48B4(self);
        self->fighters[0]->shown = 0;
        self->fighters[1]->shown = 0;
        func_0025B2AC(step);
        func_0025B208(step, 0x1B, 0);
        func_0025B208(step, 0x80000000, func_00370660(2.0f));
        break;
    case 10:
        self->phase = 0;
        func_0025B284(step, 0xB);
        break;
    case 11: {
        self->replay = 0.0f;
        self->phase = 2;
        self->speed = 0.5f;
        func_002EEC54(self->fighters[0], self->replay);
        func_002EEC54(self->fighters[1], self->replay);
        func_002F2DBC(self, 0);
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
        s32 shot = D_00695F18[kind][func_0036F508(D_00698E48, 0, 10)];
        self->eye = D_00695E40[shot][0];
        self->target = (*(D_00695E40 + shot))[1];
        func_0025B284(func_0025B758(self, "Camera"), D_00695F00[shot]);
        func_0025B2AC(step);
        func_0025B208(step, 0x1A, 0);
        break;
    }
    case 12:
        for (s32 i = 0; i < self->players->count; i++) {
            Pad *p = &D_00699D38[i];

            if ((s32)func_0038AA78(p, 0) == 5 || (s32)func_0038AA78(p, 0) == 6 || (s32)func_0038AA78(p, 0) == 9) {
                if (self->score[0] >= self->rounds || self->score[1] >= self->rounds) {
                    func_0025B284(step, 0xD);
                } else {
                    func_0025B284(step, 0x21);
                }
                func_0025B208(step, 0x1B, 0);
                break;
            }
        }
        if (self->replay > 300.0f - D_00635484 * 0.5f || !self->replaying) {
            self->phase = 3;
            self->ui.slots.setState(23, 4);
            if (self->score[0] >= self->rounds || self->score[1] >= self->rounds) {
                ResetCamera(self);
                func_0025B284(func_0025B758(self, "Camera"), 0);
            }
            func_0025B284(step, 0xE);
        }
        break;
    case 13:
        func_001656BC();
        self->ui.slots.setState(23, 4);
        self->replay = self->fighters[0]->frames - 2.0f;
        func_002EEC54(self->fighters[0], self->replay);
        func_002EEC54(self->fighters[1], self->replay);
        self->phase = 3;
        if (self->score[0] >= self->rounds || self->score[1] >= self->rounds) {
            ResetCamera(self);
            func_0025B284(func_0025B758(self, "Camera"), 0);
        }
        func_0025B284(step, 0xE);
        func_0025B208(step, 0x1A, 0);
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
            func_00276598(self->models[0], Lane((v4si)*left.p, 1));
            func_0025B284(step, 0xF);
        } else if (self->score[1] >= self->rounds) {
            s32 on = 1;

            SetMotion(self->models[1], "ape_nrm_gmfnd_b");
            right.n = on;
            right.p = &D_006954D0[self->pose].angle;
            self->models[1]->visible = on;
            func_00276598(self->models[1], Lane((v4si)*right.p, 1));
            if (self->players->count == 1) {
                func_0025B284(step, 0x11);
            } else {
                SetMotion(self->models[1], "ape_nrm_gmfnd_b");
                self->models[1]->visible = 1;
                func_0025B284(step, 0xF);
            }
        } else {
            func_0025B284(step, 0x21);
            func_0025B208(step, 0x1B, 0);
            func_0025B208(step, 0x80000000, func_00370660(1.0f));
        }
        break;
    }
    case 15:
        if (!(self->bgm->GetName() == Octaword_fromText("s_28"))) {
            FadeOut(self->bgm, 2.0f);
        }
        func_00364818(Octaword_fromText("mini02_SYS_win"));
        self->ui.slots.setTime(22, 0.0f);
        self->ui.slots.setState(22, 1);
        func_0025B2AC(step);
        break;
    case 16:
        func_0025B284(step, 0x21);
        func_0025B208(step, 0x1B, 0);
        func_0025B208(step, 0x1F, func_00370660(4.0f));
        break;
    case 17:
        FadeOut(self->bgm, 2.0f);
        func_00364818(Octaword_fromText("mini02_SYS_gameover"));
        self->ui.slots.setTime(24, 0.0f);
        self->ui.slots.setState(24, 1);
        func_0025B2AC(step);
        break;
    case 18:
        if (self->ui.slots.state[24] == 0) {
            func_0025B284(step, 0x21);
            func_0025B208(step, 0x1B, 0);
            func_0025B208(step, 0x1F, func_00370660(2.0f));
        }
        break;
    case 19: {
        func_00554F84(self, "Pause", &Obj::Pause, 0x10);
        Step *camera = func_0025B758(self, "Camera");
        if (camera) {
            func_0025B208(camera, 0x80000001, 0);
        }
        func_0025B2AC(step);
    }
    /* fall through */
    case 20:
        if (!func_0025B758(self, "Pause")) {
            Pair sel = *(Pair *)func_00256F00(&self->choice);

            if (sel.b == 0) {
                if (self->bgm->GetName() == Octaword_fromText("s_28")) {
                    FadeOut(self->bgm, 0.25f);
                }
                func_0025B284(step, 0x20);
                func_0025B208(step, 0x1B, 0);
            } else {
                Step *camera = func_0025B758(self, "Camera");

                if (camera) {
                    func_0025B2E0(camera);
                }
                func_0025B2E0(step);
            }
        }
        for (s32 i = 0; i < 2; i++) {
            Model **m = (Model **)((u8 *)self + i * 4 + 0xCA8);

            func_00278014(*m);
            func_002782D0(*m);
        }
        return;
    case 21:
        self->fighters[0]->active = 0;
        self->fighters[1]->active = 0;
        self->ui.slots.setTime(28, 0.0f);
        self->ui.slots.setState(28, 1);
        func_0025B2AC(step);
        func_0025B208(step, 0x80000000, func_00370660(0.3f));
        break;
    case 22:
        func_00364818(Octaword_fromText("mini02_SYS_timeup"));
        func_0025B2AC(step);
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
            func_002F48B4(self);
            func_0025B2AC(step);
        }
        break;
    case 24:
        self->ui.slots.setState(28, -1);
        func_0025B2AC(step);
        break;
    case 25:
        if (self->ui.slots.state[28] == 0) {
            if (self->score[0] >= self->rounds && self->score[1] >= self->rounds) {
                func_0025B284(step, 0x11);
            } else if (self->score[0] >= self->rounds) {
                func_0025B284(step, 0xF);
            } else if (self->score[1] >= self->rounds) {
                if (self->players->count == 1) {
                    func_0025B284(step, 0x11);
                } else {
                    func_0025B284(step, 0xF);
                }
            } else {
                func_0025B284(step, 0x21);
                func_0025B208(step, 0x1B, 0);
                func_0025B208(step, 0x80000000, func_00370660(1.0f));
            }
        }
        break;
    case 26:
        func_0026CD6C(0.25f);
        func_0025B284(step, 0x1E);
        break;
    case 27:
        func_0026CCF0(0.25f);
        func_0025B284(step, 0x1E);
        break;
    case 28:
        func_0026CE64(0.5f);
        func_0025B284(step, 0x1E);
        break;
    case 29:
        func_0026CDE0(0.5f);
        func_0025B284(step, 0x1E);
        break;
    case 30:
        if (!func_0026CC60()) {
            func_0025B2E0(step);
        }
        break;
    case 31:
        for (s32 i = 0; i < self->players->count; i++) {
            Pad *p = &D_00699D38[i];

            if ((s32)func_0038AA78(p, 0) == 5 || (s32)func_0038AA78(p, 0) == 6 || (s32)func_0038AA78(p, 0) == 9) {
                func_0025B2E0(step);
                break;
            }
        }
        break;
    case 32:
        func_0025B844(func_0025B540(step));
        return;
    case 33: {
        func_001656BC();
        Step *camera = func_0025B758(self, "Camera");
        if (camera) {
            camera->v1();
        }
        if (step) {
            step->v1();
        }
        return;
    }
    }
    func_002F4788(self);
}
