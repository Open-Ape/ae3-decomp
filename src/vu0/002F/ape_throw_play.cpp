#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef short v8hi __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* matching device: use VU registers and the fixed vf0 basis. */
register v4sf vz asm("vf0");

static inline u128 Q(v4sf a) { return (u128)a; }
static inline u128 Q(v4si a) { return (u128)a; }

static inline u128 MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy;
    u128 zw;
    /* matching device: pack the scalar lanes without a memory round trip. */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    /* matching device: pack the scalar lanes without a memory round trip. */
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return Q(__builtin_mips5900_ppacw((v4si)zw, xy));
}

struct Vec4;

/* A lane of a vector: the read shifts it down, the write goes through the out-of-line setter. */
struct ElemRef {
    Vec4 *const p;
    s32 i;
    ElemRef(Vec4 *p_, s32 i_) : p(p_), i(i_) {}
    operator f32() const;
    void operator=(f32 f);
};

struct Vec4 {
    u128 q;
    Vec4() {}
    Vec4(u128 a) { q = a; }
    ElemRef operator[](s32 i) { return ElemRef(this, i); }
};

extern "C" u128 func_0044BD80(u128, s32, f32);

inline ElemRef::operator f32() const
{
    u128 t;
    /* matching device: retain the EE shift latency and extract the low float word. */
    __asm__("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(i * 4), "r"(p->q));
    f32 f;
    /* matching device: move the low word to a float register. */
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(t));
    return f;
}

inline void ElemRef::operator=(f32 f)
{
    p->q = func_0044BD80(p->q, i, f);
}

struct Matrix {
    Vec4 r[4];
    Matrix();
};

struct Part {
    u8 pad0[0xF0];
    bool looping;
    u8 padF1[0xF];
    f32 length;
    u8 pad104[0x1D];
    bool visible;
    void Loop(s32 on) { looping = on; }
    void Show(s32 on) { visible = on; }
};

struct Step {
    virtual void first();
    virtual void finish();
};

/* A 32-byte name. */
struct Name {
    s128 lo, hi;
    Name() {}
};

/* The pictures of the score display. */
struct Panel {
    u8 pad0[0x80];
    s32 state[32];
    s32 picture[32];
    u8 pad180[0x100];
    f32 frame[32], from[32], to[32];
    void SetState(s32 i, s32 value) { state[i] = value; }
    /* Plays a picture between two frames. */
    void Play(s32 i, f32 start, f32 end)
    {
        frame[i] = start;
        from[i] = start;
        to[i] = end;
    }
    void Play(s32 i, s32 value, f32 start, f32 end)
    {
        Play(i, start, end);
        state[i] = value;
    }
};

struct Tuning {
    s32 id;
    f32 speedLoss, turnRate, fallRate, bounce;
    f32 chance, mode;
};

struct Loadout {
    s32 players;
    struct { u16 tool, wheel; } slot[4];
};

struct Music {
    u8 pad0[0x30];
    s32 handle;
    bool playing;
    f32 volume;
};

struct PadInfo {
    s32 held;
    u32 pressed;
    u8 pad8[0x10];
};

struct Stick {
    u8 pad0[0xD0];
    f32 tilt;
    u8 padD4[0x1C];
};

struct Bank {
    u8 pad0[0x30];
    void *sound;
};

struct Pair {
    s32 first, second;
};

struct Self;

typedef void (Self::*Handler)(Step *);

/* Four pairs of parts and their last frames, selected by the current set. */
struct Self {
    u8 pad0[0x240];
    Panel panel;
    u8 pad640[0x165C - 0x240 - sizeof(Panel)];
    Loadout *loadout;
    u8 pad1660[8];
    s32 set, round;
    u8 pad1670[0x20];
    Vec4 eye, target;
    Part *part[4][2];
    f32 last[2][2];
    Part *judge, *runner;
    f32 judgeLast, runnerLast;
    Part *shadow;
    s32 music;
    Music *sound;
    u8 pad16FC[0xC];
    f32 direction, turn;
    f32 power;
    u8 pad1714[0x24];
    f32 time, angle, gravity, thrown;
    u8 pad1748[8];
    Vec4 rotation, velocity;
    f32 speed, lean, wobble, tilt;
    s32 landings;
    u8 pad1784[0xC];
    Vec4 firstPoint, firstNormal, lastPoint, lastNormal;
    s32 mode;
    bool spinning;
    u8 pad17D5[0xB];
    bool skipped;
    u8 pad17E1[0x1F];
    u8 list[4];

    /* matching device: the labels name the step functions of the other objects, so that their member pointers are real constants. */
    void Throw(Step *) asm("func_00303D40");
    void Fly(Step *) asm("func_00302BF4");
    void ShowResult(Step *) asm("func_0030135C");
    void Pause(Step *) asm("func_003042C8");
};

extern "C" {
s128 func_0044BD3C(f32, f32, f32, f32);
f32 func_0036DA14(f32);
f32 func_0036DBF4(f32);
v4sf *func_00441F70(Matrix *, const Matrix *, const Matrix *);
void func_00441F40(Matrix *);
void func_00276234(Part *, Vec4 *);
u8 func_00276598(Part *, f32);
void func_0027651C(Part *, s32);
void func_00278014(Part *);
void func_002782D0(Part *);
void func_002782E0(Part *);
void func_00278550(Part *);
s32 func_0025B1E0(Step *);
void func_0025B2AC(Step *);
void func_0025B208(Step *, s32, s32);
void func_0025B284(Step *, s32);
void func_0025B2E0(Step *);
Step *func_0025B758(Self *, const char *);
/* matching device: the definition returns the same address as an int. */
void *func_0025B540(Step *);
void func_0025B844(void *);
void func_0035AB88(Name *, const char *);
s32 func_00276B68(Part *, const Name &, s32, s32, f32);
void func_002767F4(Part *);
f32 func_002773D4(Part *, s32, s32);
s32 func_00364818(const Name &);
s32 func_00362178(const Name &);
/* matching device: the definition takes the name address as an s32. */
void func_0028FA34(s32, const Name &, f32, f32);
s32 func_00370660(f32);
f32 func_0036F4D4(void *);
/* matching device: the definition returns s32; the result is not used here. */
void func_00362C94(s32);
/* matching device: the definition takes the handle as a pointer. */
void func_00362DA4(s32, f32);
/* matching device: the definition takes the color as u32. */
void func_00274460(void *, s32, s32, f32);
void func_0025AB24(void *, f32, f32);
/* matching device: the definition takes the address as an s32 and returns a plain pointer. */
Pair *func_00256F00(void *);
/* matching device: the definition takes the name address as an s32 and the handler as a plain pair, and returns the new object; the result is not used here. */
void func_005562D8(Self *, const char *, Handler, s32);
void func_00168A3C();
void func_0026CD6C(f32);
void func_0026CCF0(f32);
s32 func_0026CC60();
void func_0026F184();
void func_003647B8();
void func_002FD5D0(Self *);
s32 func_002FD604(Self *);
void func_002FD92C(Self *, f32, f32, f32);
void func_002FDAFC(Self *, bool, f32, f32);
void func_002FE41C(Self *, bool);
void func_002FE96C(Self *, u8);
/* matching device: the definition takes the flag as s32; callers narrow it to u8. */
void func_002FEA6C(Self *, u8);
void func_00300E5C(Self *, s32, s32, f32);
void func_003011F8(Self *);
extern f32 D_00635484, D_00635488;
extern s32 D_00635470;
extern PadInfo D_006496F8[];
extern Stick D_00649730[];
extern Bank *D_00649434;
extern Tuning D_00696690[];
extern u8 D_00698E48[];
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix r;
    func_00441F70(&r, &a, &b);
    return r;
}

static inline Matrix RotY(f32 a)
{
    Matrix m;
    f32 s = func_0036DA14(a);
    f32 c = func_0036DBF4(a);
    u128 r0 = MakeVec4(c, 0.0f, -s, 0.0f), r1 = func_0044BD3C(0.0f, 1.0f, 0.0f, 0.0f),
         r2 = func_0044BD3C(s, 0.0f, c, 0.0f), r3 = func_0044BD3C(0.0f, 0.0f, 0.0f, 1.0f);
    m.r[0].q = r0;
    m.r[1].q = r1;
    m.r[2].q = r2;
    m.r[3].q = r3;
    return Matrix(m);
}

static inline Matrix RotZ(f32 a)
{
    Matrix m;
    f32 s = func_0036DA14(a);
    f32 c = func_0036DBF4(a);
    u128 r0 = MakeVec4(c, s, 0.0f, 0.0f), r1 = func_0044BD3C(-s, c, 0.0f, 0.0f),
         r2 = func_0044BD3C(0.0f, 0.0f, 1.0f, 0.0f), r3 = func_0044BD3C(0.0f, 0.0f, 0.0f, 1.0f);
    m.r[0].q = r0;
    m.r[1].q = r1;
    m.r[2].q = r2;
    m.r[3].q = r3;
    return Matrix(m);
}

static inline Vec4 operator*(const Matrix &m, Vec4 p)
{
    v4sf t, o;
    t = __builtin_mips5900_vmulbc(15, (v4sf)m.r[0].q, (v4sf)p.q, 1, t);
    t = __builtin_mips5900_vmaddbc(15, t, (v4sf)m.r[1].q, (v4sf)p.q, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, (v4sf)m.r[2].q, (v4sf)p.q, 4, t);
    o = __builtin_mips5900_vmaddbc(15, t, (v4sf)m.r[3].q, (v4sf)p.q, 8, o);
    return Vec4(Q(o));
}

/* The packed mask of a four-lane compare. */
static inline u128 EqualLanes(u128 a, u128 b)
{
    v4si mask = __builtin_mips5900_pceqw((v4si)a, (v4si)b);
    return (u128)__builtin_mips5900_ppach((v8hi)(__int128_t)0, (v8hi)mask);
}

static inline bool operator!=(Vec4 a, Vec4 b)
{
    s32 differs;
    /* matching device: reduce the inverted mask to a flag. */
    __asm__("nor %0,$0,%1\n\tsltu %0,$0,%0" : "=r"(differs) : "r"(EqualLanes(a.q, b.q)));
    return differs;
}

/* The same value in all four lanes. */
static inline u128 Splat(f32 f)
{
    u128 pair;
    /* matching device: pack the scalar lanes without a memory round trip. */
    __asm__("ppacw %0,%1,%2" : "=r"(pair) : "r"(f), "r"(f));
    return Q(__builtin_mips5900_ppacw((v4si)pair, (v4si)pair));
}

static inline f32 absf(f32 x)
{
    /* matching device: absolute value in one variable. */
    __asm__("abs.s %0,%1" : "=f"(x) : "f"(x));
    return x;
}

/* Starts a motion on a part and returns its last frame. */
static inline f32 Begin(Part *part, const char *name, s32 loop)
{
    Name key;
    func_0035AB88(&key, name);
    if (func_00276B68(part, key, loop, 0, 0.0f))
        func_002767F4(part);
    return func_002773D4(part, 0, 0);
}

/* Starts a looping motion on a part. */
static inline void Restart(Part *part, const char *name)
{
    Name key;
    func_0035AB88(&key, name);
    if (func_00276B68(part, key, 1, 0, 0.0f))
        func_002767F4(part);
    func_002773D4(part, 0, 0);
}

static inline void PlaySound(const char *name)
{
    Name key;
    func_0035AB88(&key, name);
    func_00364818(key);
}

static inline void Rumble(Self *self, const char *name)
{
    Name key;
    func_0035AB88(&key, name);
    func_0028FA34(self->set, key, 1.0f, 1.0f);
}

static inline const Tuning &Tool(Self *self) { return D_00696690[self->loadout->slot[self->set].tool]; }

/* The wheel rows follow the eight tool rows. */
static inline const Tuning *Wheel(Self *self) { return &D_00696690[self->loadout->slot[self->set].wheel]; }

static inline f32 Drag(Self *self)
{
    if (self->mode == 1 || self->mode == 5)
        return 0.0f;
    return Wheel(self)[8].speedLoss;
}

/* The arrow and the current angle point to the same side. */
static inline bool SameSide(Self *self)
{
    if ((self->rotation[1] >= 0.0f && self->angle >= 0.0f) || (self->rotation[1] < 0.0f && self->angle < 0.0f))
        return true;
    return false;
}

/* The distance between the arrow and the current angle. */
static inline f32 AngleGap(Self *self)
{
    f32 gap;
    if (SameSide(self)) {
        gap = absf(absf(self->rotation[1]) - absf(self->angle));
    } else {
        gap = absf(absf(self->rotation[1]) + absf(self->angle));
        if (gap >= 3.1415927f)
            gap = 6.2831855f - gap;
    }
    return gap;
}

static inline void FadeOut(Music *sound, f32 seconds) { func_0025AB24(sound, 0.0f, seconds); }

/* The ape moves and has not landed yet. */
static inline bool Flying(Self *self)
{
    if (self->velocity != Vec4(Splat(0.0f)) && self->landings == 0)
        return true;
    return false;
}

static inline void Wait(Step *step, f32 seconds) { func_0025B208(step, 0x80000000, func_00370660(seconds)); }

static inline void CountDown(Self *self, Step *step)
{
    if (self->time > 0.0f)
        self->time -= D_00635488;
    else
        func_0025B284(step, 12);
}

/* Runs one round of the throwing game: spin, aim, throw, result and pause. */
extern "C" void func_002FEAB8(Self *self, Step *step)
{
    for (s32 i = 0; i < self->loadout->players; i++) {
        if (i == 1 && D_00635470 == 0 && !(D_006496F8[1].held & 0x400))
            break;
        if ((D_006496F8[i].pressed & 2) && func_0025B1E0(step) >= 2 && func_0025B1E0(step) < 17) {
            func_003647B8();
            Name key;
            func_0035AB88(&key, "COM3_NSYS_OK");
            func_00362178(key);
            func_0025B208(step, 17, 0);
            break;
        }
    }
    if (func_0025B1E0(step) != 17 && func_0025B1E0(step) != 18)
        func_0026F184();

    switch (func_0025B1E0(step)) {
    case 0: {
        self->angle = 0.0f;
        self->wobble = 0.0f;
        func_002FD5D0(self);
        self->landings = 0;
        self->firstPoint = Splat(0.0f);
        self->firstNormal = Splat(0.0f);
        self->lastPoint = Splat(0.0f);
        self->lastNormal = Splat(0.0f);
        if (self->loadout->players == 2) {
            func_0027651C(self->part[1 - self->set][0], 0);
            func_0027651C(self->part[1 - self->set][1], 0);
        }
        func_0027651C(self->part[self->set][0], 1);
        self->part[self->set][0]->Show(0);
        Restart(self->part[self->set][0], "ape_mng_senrot2_b");
        self->part[self->set][0]->Loop(1);
        self->part[self->set][0]->Show(1);
        func_0027651C(self->part[self->set][1], 1);
        self->part[self->set][1]->Show(0);
        Restart(self->part[self->set][1], "ape_mng_humrot2_b");
        self->part[self->set][1]->Loop(1);
        self->part[self->set][1]->Show(1);
        func_002FDAFC(self, false, 0.0f, 0.0f);

        self->judge->Show(0);
        Restart(self->judge, "ape_nrm_std_b");
        self->judge->Loop(1);
        self->judge->Show(1);
        func_00276598(self->judge, -2.3561945f);
        Vec4 judgeAt = MakeVec4(-490.0f, 0.0f, 50.0f, 1.0f);
        func_00276234(self->judge, &judgeAt);
        self->runner->Show(0);
        Restart(self->runner, "ape_nrm_std_b");
        self->runner->Loop(1);
        self->runner->Show(1);
        func_00276598(self->runner, 0.78539819f);
        Vec4 runnerAt = MakeVec4(490.0f, 0.0f, -50.0f, 1.0f);
        func_00276234(self->runner, &runnerAt);

        self->eye = MakeVec4(-600.0f, 30.0f, 0.0f, 0.0f);
        self->target = MakeVec4(-520.0f, 20.0f, 0.0f, 0.0f);
        func_0025B284(func_0025B758(self, "Camera"), 0);
        self->rotation = MakeVec4(0.0f, self->angle, 0.0f, 0.0f);
        func_002FE41C(self, true);
        func_002FE96C(self, true);
        func_002FEA6C(self, true);

        self->panel.Play(3, 2, 30.0f, 59.0f);
        self->panel.Play(4, 2, 30.0f, 59.0f);
        self->panel.Play(5, 10.0f, 20.0f);
        self->panel.state[6] = 4;
        self->panel.state[7] = 4;
        self->panel.state[13] = 1;
        self->panel.frame[13] = 0.0f;
        self->panel.frame[14] = self->round + 1;
        for (s32 i = 0; i < 9; i++)
            self->panel.SetState(i + 16, 4);
        self->panel.state[15] = 4;
        self->time = 20.0f;
        func_003011F8(self);
        if (func_0036F4D4(D_00698E48) * 100.0f <= Wheel(self)[8].chance)
            self->mode = (s32)Wheel(self)[8].mode;
        else
            self->mode = 0;
        func_0025B2AC(step);
        func_0025B208(step, 19, 0);
        break;
    }
    case 1:
        PlaySound("mini01_shot_count");
        func_0025B2AC(step);
        Wait(step, 0.5f);
        break;
    case 2:
        self->judgeLast = Begin(self->judge, "ape_mng_flagup0_b", 1);
        self->judge->looping = false;
        func_0025B2AC(step);
        break;
    case 3:
        if (self->judgeLast * 0.5f < self->judge->length) {
            PlaySound("mini01_start");
            Music *sound = self->sound;
            if (!sound->playing) {
                func_00362C94(sound->handle);
                func_00362DA4(sound->handle, sound->volume);
                sound->playing = true;
            }
            func_0025B2AC(step);
        }
        break;
    case 4:
        if (self->judgeLast == self->judge->length) {
            self->judgeLast = Begin(self->judge, "ape_mng_flagup1_b", 1);
            self->judge->looping = true;
            f32 first[2][3] = { { 60.0f, 82.0f, 103.0f }, { 124.0f, 145.0f, 166.0f } };
            f32 start = first[self->set][self->round];
            self->spinning = true;
            self->panel.frame[7] = start;
            self->panel.from[7] = start;
            self->panel.to[7] = start + 20.0f;
            self->panel.state[7] = 2;
            func_0025B2AC(step);
        }
        break;
    case 5: {
        s32 swing = func_002FD604(self);
        if (swing == 0) {
            if (self->power > 2.0f) {
                self->rotation[2] = self->angle;
                func_0025B2AC(step);
            } else {
                func_002FD92C(self, -0.05f, -0.05f, 0.7f);
            }
        } else if (swing == 2) {
            f32 drag = Drag(self);
            f32 push = Tool(self).fallRate * 0.00019999998f;
            push = push + -0.03f - drag * 0.00019999998f;
            func_002FD92C(self, push, push, 0.7f);
        }
        f32 speed = func_0036DA14(self->angle);
        if (speed > 0.1f) {
            speed = 1.0f - speed * (1.0f - (0.4f - Tool(self).turnRate * 0.0009999999f));
        } else if (speed > -0.8f) {
            if (!self->spinning) {
                PlaySound("mini01_spin_mid");
                Rumble(self, "rock");
                self->spinning = true;
            }
            speed = 1.0f;
        } else {
            self->spinning = false;
            speed = 1.0f;
        }
        func_002FDAFC(self, true, speed, 0.6f);
        self->rotation = MakeVec4(0.0f, self->angle, 0.0f, 0.0f);
        func_002FE41C(self, true);
        if (self->power == 10.0f)
            self->panel.state[6] = 2;
        else
            self->panel.state[6] = 4;
        CountDown(self, step);
        break;
    }
    case 6:
        if (self->direction > 0.0f) {
            Begin(self->part[self->set][0], "ape_mng_senrot2r_b", 1);
            Begin(self->part[self->set][1], "ape_mng_humrot2r_b", 1);
        } else {
            Begin(self->part[self->set][0], "ape_mng_senrot2l_b", 1);
            Begin(self->part[self->set][1], "ape_mng_humrot2l_b", 1);
        }
        self->lean = 0.8f;
        self->tilt = (func_0036DBF4(AngleGap(self)) + 1.0f) * 0.5f;
        func_0025B2AC(step);
    case 7: {
        self->lean -= 0.05f;
        f32 floor = 0.25f - Tool(self).bounce * 0.0019999999f;
        if (self->lean < floor)
            self->lean = floor;
        func_002FDAFC(self, false, self->lean, self->tilt);
        func_00274460(D_00649434->sound, (s32)(90.0f - self->lean * 90.0f), 0x808080, 1.0f);
        self->wobble += 1.2499999f / D_00635484;
        if (self->wobble > 0.9f)
            self->wobble = 0.0f;
        self->rotation = MakeVec4(absf(self->wobble) * -1.5707964f, self->rotation[1], 0.0f, 0.0f);
        f32 gap;
        if (SameSide(self)) {
            gap = absf(absf(self->rotation[1]) - absf(self->angle));
        } else {
            gap = absf(absf(self->rotation[1]) + absf(self->angle));
            if (gap >= 3.1415927f)
                gap = 6.2831855f - gap;
        }
        self->tilt = (func_0036DBF4(gap) + 1.0f) * 0.5f;
        if (self->lean != floor)
            gap = 3.1415927f;
        if (gap < 0.78539819f || D_00649730[self->set].tilt >= 1.0f) {
            if (gap < 0.78539819f) {
                self->wobble = 0.0f;
                self->rotation = MakeVec4(self->wobble, self->rotation[1], 0.0f, 0.0f);
            }
            PlaySound("mini01_throw");
            Rumble(self, "getyou");
            func_0025B2AC(step);
        }
        func_002FE41C(self, true);
        if (self->wobble > 0.45f && self->wobble < 0.55f)
            self->panel.Play(5, 10.0f, 19.0f);
        else if (self->wobble > 0.2f && self->wobble < 0.8f)
            self->panel.Play(5, 0.0f, 9.0f);
        else
            self->panel.Play(5, 20.0f, 29.0f);
        CountDown(self, step);
        break;
    }
    case 8: {
        self->lean += 0.05f;
        if (self->lean > 1.0f)
            self->lean = 1.0f;
        func_002FDAFC(self, false, self->lean, self->tilt);
        func_00274460(D_00649434->sound, (s32)(90.0f - self->lean * 90.0f), 0x808080, 1.0f);
        f32 gap = AngleGap(self);
        self->tilt = (func_0036DBF4(gap) + 1.0f) * 0.5f;
        if (gap < 0.31415927f) {
            /* matching device: the shared constant is set before the calls. */
            s32 shown = 2;
            Matrix turn = RotY(self->rotation[1] - 1.5707964f) * RotZ(-self->rotation[0]);
            self->thrown = self->power;
            self->velocity = turn * Vec4(MakeVec4(self->power, 0.0f, 0.0f, 1.0f));
            self->speed = self->thrown * func_0036DBF4(-self->rotation[0]);
            self->gravity = 0.0f;
            func_005562D8(self, "ApeThrower", &Self::Throw, 16);
            func_005562D8(self, "FlyingApe", &Self::Fly, 16);
            if (self->rotation[0] > -0.47123891f) {
                self->panel.Play(3, shown, 0.0f, 29.0f);
                self->panel.Play(4, shown, 0.0f, 29.0f);
            } else if (self->rotation[0] < -1.0995574f) {
                self->panel.Play(3, shown, 60.0f, 90.0f);
                self->panel.Play(4, shown, 60.0f, 90.0f);
            }
            func_002FE96C(self, false);
            func_002FEA6C(self, false);
            func_002FE41C(self, false);
            func_00168A3C();
            func_0025B2AC(step);
        }
        break;
    }
    case 9: {
        if (Flying(self)) {
            if (self->velocity[1] > 0.0f) {
                func_00274460(D_00649434->sound, 0x40, 0x808080, 1.0125f);
                func_0025B284(func_0025B758(self, "Camera"), 1);
            } else {
                self->eye = MakeVec4(0.0f, 200.0f, 400.0f, 0.0f);
                func_0025B284(func_0025B758(self, "Camera"), 3);
            }
        } else {
            self->eye = MakeVec4(0.0f, 200.0f, 400.0f, 0.0f);
            func_0025B284(func_0025B758(self, "Camera"), 3);
        }
        if (!func_0025B758(self, "ApeThrower") && !func_0025B758(self, "FlyingApe")) {
            func_0025B2AC(step);
            Wait(step, 1.0f);
        }
        break;
    }
    case 10:
        func_005562D8(self, "Result", &Self::ShowResult, 16);
        func_0025B2AC(step);
        break;
    case 11:
        if (!func_0025B758(self, "Result")) {
            func_0025B284(step, 24);
            func_0025B208(step, 21, 0);
            if (!self->skipped)
                Wait(step, 0.5f);
        }
        break;
    case 12:
        self->judgeLast = Begin(self->judge, "ape_mng_flagdown0_b", 1);
        self->judge->looping = false;
        func_0025B2AC(step);
        break;
    case 13:
        if (self->judgeLast * 0.8f < self->judge->length) {
            PlaySound("mini01_error");
            func_0025B2AC(step);
        }
    case 14:
        func_002FD92C(self, -0.05f, 0.0f, 0.7f);
        func_002FDAFC(self, false, 1.0f, 0.6f);
        if (self->judgeLast == self->judge->length) {
            Begin(self->judge, "ape_mng_flagdown1_b", 1);
            self->judge->looping = true;
            func_0025B2AC(step);
        }
        break;
    case 15:
        func_002FD92C(self, -0.05f, 0.0f, 0.7f);
        func_002FDAFC(self, false, 1.0f, 0.6f);
        if (self->turn < 0.05f) {
            PlaySound("mini01_score_no");
            self->panel.state[15] = 1;
            self->panel.frame[15] = 0.0f;
            func_0025B2AC(step);
        }
        break;
    case 16:
        if (self->panel.state[15] == 0) {
            self->panel.state[7] = 4;
            func_00300E5C(self, self->set, self->round, -1.0f);
            PlaySound("mini01_cheer_booing");
            func_0025B284(step, 24);
            func_0025B208(step, 21, 0);
            Wait(step, 2.0f);
        }
        break;
    case 17: {
        func_005562D8(self, "Pause", &Self::Pause, 16);
        Step *other = func_0025B758(self, "ApeThrower");
        if (other)
            func_0025B208(other, 0x80000001, 0);
        other = func_0025B758(self, "FlyingApe");
        if (other)
            func_0025B208(other, 0x80000001, 0);
        other = func_0025B758(self, "Result");
        if (other)
            func_0025B208(other, 0x80000001, 0);
        func_0025B2AC(step);
    }
    case 18:
        if (!func_0025B758(self, "Pause")) {
            Pair choice = *func_00256F00(self->list);
            if (choice.second == 0) {
                FadeOut(self->sound, 0.25f);
                self->music = -1;
                func_0025B284(step, 23);
                func_0025B208(step, 21, 0);
            } else {
                Step *other = func_0025B758(self, "ApeThrower");
                if (other)
                    func_0025B2E0(other);
                other = func_0025B758(self, "FlyingApe");
                if (other)
                    func_0025B2E0(other);
                other = func_0025B758(self, "Result");
                if (other)
                    func_0025B2E0(other);
                func_0025B2E0(step);
            }
        }
        break;
    case 19:
        func_0026CD6C(0.25f);
        func_0025B284(step, 20);
        break;
    case 20:
        func_002FDAFC(self, false, 0.0f, 0.0f);
    case 22:
        if (!func_0026CC60())
            func_0025B2E0(step);
        break;
    case 21:
        if ((self->loadout->players == 1 && self->round == 2) ||
            (self->loadout->players == 2 && self->set == 1 && self->round == 2))
            FadeOut(self->sound, 0.25f);
        func_0026CCF0(0.25f);
        func_0025B284(step, 22);
        break;
    case 23:
        func_0025B844(func_0025B540(step));
        return;
    case 24:
        func_003647B8();
        if (step)
            step->finish();
        break;
    }

    for (s32 i = 0; i < self->loadout->players; i++) {
        for (s32 j = 0; j < 2; j++) {
            if (self->part[i][j]) {
                func_00278014(self->part[i][j]);
                func_002782D0(self->part[i][j]);
                if (func_0025B1E0(step) != 18) {
                    func_002782E0(self->part[i][j]);
                    func_00278550(self->part[i][j]);
                }
            }
        }
    }
    for (s32 i = 0; i < 2; i++) {
        if ((&self->judge)[i]) {
            func_00278014((&self->judge)[i]);
            func_002782D0((&self->judge)[i]);
            if (func_0025B1E0(step) != 18) {
                func_002782E0((&self->judge)[i]);
                func_00278550((&self->judge)[i]);
            }
        }
    }
    if (self->shadow) {
        func_00278014(self->shadow);
        func_002782D0(self->shadow);
        if (func_0025B1E0(step) != 18)
            func_002782E0(self->shadow);
    }
    self->panel.frame[1] = self->power * 9.999999f;
    self->panel.frame[2] = self->wobble * 100.0f;
    func_003011F8(self);
}
