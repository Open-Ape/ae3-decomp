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

extern "C" u128 simd_Vector_with(u128, s32, f32);

inline ElemRef::operator f32() const
{
    u128 t, v = p->q;
    /* matching device: retain the EE shift latency and extract the low float word. */
    __asm__("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(i * 4), "r"(v));
    f32 f;
    /* matching device: move the low word to a float register. */
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(t));
    return f;
}

inline void ElemRef::operator=(f32 f)
{
    p->q = simd_Vector_with(p->q, i, f);
}

struct Part {
    u8 pad0[0x40];
    u128 position;
    u8 pad50[0xA0];
    bool looping;
    u8 padF1[0xF];
    f32 length;
    u8 pad104[0x1D];
    bool visible;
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
    f32 frame[32];
    void Set(s32 i, s32 value, s32 shown, f32 start)
    {
        frame[i] = start;
        state[i] = value;
        picture[i] = shown;
    }
    void SetFrame(s32 i, f32 v) { frame[i] = v; }
    void SetPicture(s32 i, s32 v) { picture[i] = v; }
    void SetState(s32 i, s32 v) { state[i] = v; }
    void Set(s32 i, s32 value, f32 start)
    {
        frame[i] = start;
        state[i] = value;
    }
};

struct Loadout {
    s32 players;
    struct { u16 tool, wheel; } slot[4];
};

struct Records {
    u8 pad0[0xC];
    f32 best;
};

struct PadInfo {
    s32 pad0;
    u32 pressed;
    u8 pad8[0x10];
};

/* Four pairs of parts and their last frames, selected by the current set. */
struct Self {
    u8 pad0[0x240];
    Panel panel;
    u8 pad540[0x165C - 0x240 - sizeof(Panel)];
    Loadout *loadout;
    Records *records;
    u8 pad1664[4];
    s32 set, round;
    u8 pad1670[0x20];
    Vec4 eye, target;
    Part *part[4][2];
    f32 last[2][2];
    Part *judge, *runner;
    f32 judgeLast, runnerLast;
    u8 pad16F0[0x4C];
    f32 angle;
    u8 pad1740[0x10];
    Vec4 rotation, velocity;
    u8 pad1770[0x40];
    Vec4 landing;
    u8 pad17C0[0x18];
    s32 failed, variant;
    bool skipped, skippable;
};

extern "C" {
f32 fastSin(f32);
f32 fastCos(f32);
f32 apeThrowGame_angleOfXY(f32, f32);
void Puppet_setPosition(Part *, Vec4 *);
void Puppet_setAngle(Part *, f32);
f32 Puppet_getAngle(Part *);
f32 ApeThrowGame_turnTowards(Self *, u128, u128, f32, f32);
void ApeThrowGame_setApeAngle(Self *, s32, f32);
void ApeThrowGame_setScore(Self *, s32, s32, f32);
f32 ApeThrowGame_getScore(Self *, s32, s32);
f32 ApeThrowGame_getDistance(Self *);
void ApeThrowGame_showScores(Self *, u8);
s32 ApeThrowRanking_findPlace(Records *, f32);
void ApeThrowRanking_insert(Records *, s32, s32, f32);
s32 Task_getStep(Step *);
void Task_nextStep(Step *);
void Task_pushStep(Step *, s32, s32);
void Task_setStep(Step *, s32);
void Task_popStep(Step *);
Step *TaskList_find(Self *, const char *);
void Octaword_fromText(Name *, const char *);
s32 Puppet_setMotion(Part *, const Name &, s32, s32, f32);
void Puppet_applyMotions(Part *);
f32 Puppet_getMotionLength(Part *, s32, s32);
s32 sound_playUnfiltered(const Name &);
s32 secondsToFrames(f32);
s32 Random_int(void *, s32, s32);
extern u8 gameRandom[];
extern PadInfo pads_states[];
}

static inline Vec4 operator*(const Vec4 &v, f32 f)
{
    return Vec4(Q(__builtin_mips5900_vmulf(15, (v4sf)v.q, f, (v4sf)v.q)));
}

static inline Vec4 operator+(Vec4 a, Vec4 b)
{
    return Vec4(Q(__builtin_mips5900_vadd(15, (v4sf)a.q, (v4sf)b.q, (v4sf)a.q)));
}

static inline f32 LaneX(u128 v)
{
    f32 r;
    /* matching device: read the low word of a vector. */
    __asm__("sll %0,%1,0" : "=r"(r) : "r"(v));
    return r;
}

static inline Vec4 operator-(Vec4 a, Vec4 b)
{
    return Vec4(Q(__builtin_mips5900_vsub(15, (v4sf)a.q, (v4sf)b.q, (v4sf)a.q)));
}

static inline f32 LaneZ(u128 v) { return LaneX((u128)__builtin_mips5900_pcpyud((v2di)v, (v2di)(__int128_t)0)); }

/* Starts a motion on a part and returns its last frame. */
static inline f32 Begin(Part *part, const char *name, s32 loop)
{
    Name key;
    Octaword_fromText(&key, name);
    if (Puppet_setMotion(part, key, loop, 0, 0.0f))
        Puppet_applyMotions(part);
    return Puppet_getMotionLength(part, 0, 0);
}

/* The same as Begin, for the final idle motion. */
static inline f32 BeginAfter(Part *part, const char *name, s32 loop)
{
    Name key;
    Octaword_fromText(&key, name);
    /* matching device: empty barrier, keeps the argument moves out of the group behind the call. */
    __asm__("");
    if (Puppet_setMotion(part, key, loop, 0, 0.0f))
        Puppet_applyMotions(part);
    return Puppet_getMotionLength(part, 0, 0);
}

static inline void PlaySound(const char *name)
{
    Name key;
    Octaword_fromText(&key, name);
    sound_playUnfiltered(key);
}

static inline bool Pressed(s32 i, u32 mask) { return pads_states[i].pressed & mask; }

static inline void Turn(Self *self)
{
    self->angle = ApeThrowGame_turnTowards(self, self->part[self->set][0]->position, self->eye.q, self->angle, 0.02617993765f);
    ApeThrowGame_setApeAngle(self, 0, self->angle);
}

static inline f32 Root(f32 x)
{
    /* matching device: two latency slots before sqrt.s; .set noreorder keeps it out of the next delay slot. */
    __asm__(".set push\n\t.set noreorder\n\tnop\n\tnop\n\tsqrt.s %0,%1\n\t.set pop" : "=f"(x) : "f"(x));
    return x;
}

static inline f32 Length(u128 v)
{
    v4sf s = __builtin_mips5900_vmul(15, (v4sf)v, (v4sf)v, (v4sf)v);
    s = __builtin_mips5900_vaddbc(11, s, s, 2, s);
    s = __builtin_mips5900_vaddbc(15, s, s, 4, s);
    f32 r;
    /* matching device: read the low word of the running value itself. */
    __asm__("sll %0,%1,0" : "=r"(r) : "r"(s));
    return Root(r);
}

/* Scores a throw and plays the reactions of the player and the two judges. */
extern "C" void ApeThrowGame_runResult(Self *self, Step *step)
{
    switch (Task_getStep(step)) {
    case 0:
        if (self->landing[0] > -490.0f && self->landing[2] > -300.0f && self->landing[2] < 300.0f) {
            self->failed = 0;
            Task_setStep(step, 8);
        } else {
            self->failed = 1;
            Task_setStep(step, 1);
        }
        self->skipped = false;
        self->rotation = MakeVec4(0.0f, self->angle, 0.0f, 0.0f);
        self->skippable = false;
        break;
    case 1:
        Task_nextStep(step);
        Task_pushStep(step, 23, 0);
        self->variant = 0;
        if (self->landing[0] > -600.0f && self->landing[0] < 600.0f && self->landing[1] < 10.0f &&
            self->landing[2] > -340.0f && self->landing[2] < 340.0f) {
            self->variant = 1;
            Task_pushStep(step, 27, 0);
        }
        break;
    case 2:
        PlaySound("mini01_score_no");
        self->panel.Set(16, 1, 0.0f);
        self->panel.Set(17, 1, 0.0f);
        for (s32 i = 0; i < 7; i++) {
            self->panel.Set(i + 18, 0, -1, 0.0f);
        }
        Task_nextStep(step);
        break;
    case 3:
        if (self->panel.state[16] == 0) {
            f32 best;
            self->panel.state[7] = 4;
            ApeThrowGame_setScore(self, self->set, self->round, -1.0f);
            s32 next = 4;
            if (self->loadout->players == 1) {
                best = ApeThrowGame_getScore(self, self->set, -2);
                if (best == -1.0f) {
                    if (self->round == 1)
                        next = 5;
                    if (self->round == 2)
                        next = 6;
                } else {
                    best = ApeThrowGame_getScore(self, self->set, -1);
                    if (!(best > 40.0f))
                        next = 5;
                }
            } else {
                best = ApeThrowGame_getScore(self, self->set, -2);
                if (best == -1.0f) {
                    if (self->round == 1)
                        next = 5;
                    if (self->round == 2)
                        next = 6;
                } else {
                    best = ApeThrowGame_getScore(self, self->set, -1);
                    f32 other = ApeThrowGame_getScore(self, 1 - self->set, -1);
                    if (!(best > other)) {
                        if (self->round == 1)
                            next = 5;
                        if (self->round == 2)
                            next = 6;
                    }
                }
            }
            self->skippable = true;
            Task_setStep(step, next);
        }
        break;
    case 4:
        {
            s32 set = self->set;
            self->last[set][0] = Begin(self->part[set][0], "ape_nrm_kayui_b", 1);
        }
        self->part[self->set][0]->looping = false;
        Task_setStep(step, 22);
        Task_pushStep(step, 21, 0);
        break;
    case 5:
        PlaySound("mini01_cheer_booing");
        {
            s32 set = self->set;
            self->last[set][0] = Begin(self->part[set][0], "ape_ext_vexation_b", 1);
        }
        self->part[self->set][0]->looping = false;
        Task_setStep(step, 22);
        Task_pushStep(step, 21, 0);
        break;
    case 6:
        PlaySound("mini01_cheer_booing");
        {
            s32 set = self->set;
            self->last[set][0] = Begin(self->part[set][0], "ape_ext_hopeless1_b", 1);
        }
        self->part[self->set][0]->looping = false;
        Task_nextStep(step);
        Task_pushStep(step, 21, 0);
        break;
    case 7:
        {
            s32 set = self->set;
            self->last[set][0] = Begin(self->part[set][0], "ape_ext_hopeless2_b", 0);
        }
        self->part[self->set][0]->looping = false;
        Task_setStep(step, 22);
        Task_pushStep(step, 21, 0);
        break;
    case 8:
        Task_nextStep(step);
        Task_pushStep(step, 23, 0);
        if (self->landing[0] < 600.0f && self->landing[1] < 10.0f)
            Task_pushStep(step, 27, 0);
        break;
    case 9: {
        self->panel.Set(16, 1, 0.0f);
        self->panel.Set(17, 0, 0.0f);
        self->panel.Set(23, 1, 0.0f);
        self->panel.Set(24, 1, 0.0f);
        s32 value = (s32)(ApeThrowGame_getDistance(self) * 100.0f);
        f32 digits[5];
        digits[0] = value / 10000;
        value %= 10000;
        digits[1] = value / 1000;
        value %= 1000;
        digits[2] = value / 100;
        value %= 100;
        digits[3] = value / 10;
        digits[4] = value % 10;
        s32 shown = 0;
        for (s32 i = 0; i < 5; i++) {
            if (digits[i] == 0.0f && i < 2 && !shown) {
                self->panel.SetFrame(i + 18, 0.0f); self->panel.SetPicture(i + 18, -1); self->panel.SetState(i + 18, 0);
            } else {
                self->panel.SetPicture(i + 18, 2);
                shown = 1;
 self->panel.SetFrame(i + 18, digits[i]); self->panel.SetState(i + 18, 0);
            }
        }
        if (self->loadout->players == 1) {
            f32 score = ApeThrowGame_getDistance(self);
            f32 best = ApeThrowGame_getScore(self, self->set, -2);
            if (!ApeThrowRanking_findPlace(self->records, score)) {
                PlaySound("mini01_newscore");
            } else if (best < score) {
                if (score > 40.0f)
                    PlaySound("mini01_score_big");
                else
                    PlaySound("mini01_score_mid");
            } else {
                PlaySound("mini01_score_small");
            }
        } else {
            f32 score = ApeThrowGame_getDistance(self);
            f32 best = ApeThrowGame_getScore(self, self->set, -1);
            f32 other = ApeThrowGame_getScore(self, 1 - self->set, -1);
            if (score > self->records->best && score > other)
                PlaySound("mini01_newscore");
            else if (score > best && score > other && other > 0.0f)
                PlaySound("mini01_score_big");
            else if (score > best)
                PlaySound("mini01_score_mid");
            else
                PlaySound("mini01_score_small");
        }
        Task_nextStep(step);
        break;
    }
    case 10:
        if (self->panel.state[16] == 0) {
            s32 next = 19;
            f32 score;
            self->panel.state[7] = 4;
        if (self->loadout->players == 1) {
            score = ApeThrowGame_getDistance(self);
            f32 best = ApeThrowGame_getScore(self, self->set, -2);
            if (!ApeThrowRanking_findPlace(self->records, score)) {
                next = 14;
            } else if (best < score) {
                if (score > 40.0f)
                    next = 16;
                else
                    next = 18;
            }
        } else {
            score = ApeThrowGame_getDistance(self);
            f32 best = ApeThrowGame_getScore(self, self->set, -1);
            f32 other = ApeThrowGame_getScore(self, 1 - self->set, -1);
            if (score > self->records->best && score > other)
                next = 14;
            else if (score > best && score > other && other > 0.0f)
                next = 16;
            else if (score > best)
                next = 18;
            else
                next = 19;
        }
            ApeThrowRanking_insert(self->records, self->loadout->slot[self->set].tool, self->loadout->slot[self->set].wheel, score);
            ApeThrowGame_setScore(self, self->set, self->round, ApeThrowGame_getDistance(self));
            self->skippable = true;
            Task_setStep(step, next);
        }
        break;
    case 14:
        PlaySound("mini01_cheer_big");
        {
            s32 set = self->set;
            self->last[set][0] = Begin(self->part[set][0], "ape_dnc_jin1_b", 0);
        }
        self->part[self->set][0]->looping = true;
        Task_setStep(step, 22);
        Task_pushStep(step, 15, secondsToFrames(7.0f));
        break;
    case 15:
        Turn(self);
        break;
    case 16:
        PlaySound("mini01_cheer_big");
        if (Random_int(gameRandom, 0, 99) >= 50) {
            self->variant = 0;
        {
            s32 set = self->set;
            self->last[set][0] = Begin(self->part[set][0], "ape_dnc_twi1_b", 1);
        }
        self->part[self->set][0]->looping = false;
            Task_nextStep(step);
        } else {
            self->variant = 1;
        {
            s32 set = self->set;
            self->last[set][0] = Begin(self->part[set][0], "ape_dnc_mon1_b", 1);
        }
        self->part[self->set][0]->looping = false;
            Task_nextStep(step);
        }
        break;
    case 17: {
        Turn(self);
        s32 set = self->set;
        Part *part = self->part[set][0];
        /* matching device: reserve s2 here so that the row pointer goes to the next saved register; emits nothing. */
        register s32 busy __asm__("s2");
        __asm__ __volatile__("" : "=r"(busy));
        if (self->last[set][0] == part->length) {
            if (self->variant == 0)
                self->last[set][0] = Begin(part, "ape_dnc_twi2_b", 1);
            else
                self->last[set][0] = Begin(part, "ape_dnc_mon2_b", 1);
            self->part[self->set][0]->looping = true;
            Task_setStep(step, 22);
            Task_pushStep(step, 0x80000000, secondsToFrames(2.0f));
        }
        break;
    }
    case 18:
        PlaySound("mini01_cheer_mid");
        if (Random_int(gameRandom, 0, 99) >= 50) {
        {
            s32 set = self->set;
            self->last[set][0] = Begin(self->part[set][0], "ape_nrm_hasyagi1_b", 1);
        }
        self->part[self->set][0]->looping = true;
        } else {
        {
            s32 set = self->set;
            self->last[set][0] = Begin(self->part[set][0], "ape_nrm_gmfnd_b", 1);
        }
        self->part[self->set][0]->looping = true;
        }
        Task_setStep(step, 22);
        Task_pushStep(step, 0x80000000, secondsToFrames(2.0f));
        break;
    case 19:
        PlaySound("mini01_cheer_small");
        {
            s32 set = self->set;
            self->last[set][0] = Begin(self->part[set][0], "ape_nrm_safe_b", 1);
        }
        self->part[self->set][0]->looping = false;
        Task_nextStep(step);
        Task_pushStep(step, 21, 0);
        break;
    case 20:
        {
            s32 set = self->set;
            self->last[set][0] = Begin(self->part[set][0], "ape_nrm_std_b", 0);
        }
        self->part[self->set][0]->looping = true;
        Task_setStep(step, 22);
        break;
    case 21:
        if (self->last[self->set][0] == self->part[self->set][0]->length)
            Task_popStep(step);
        break;
    case 22:
        Task_setStep(step, 32);
        break;
    case 23:
        ApeThrowGame_showScores(self, 1);
        self->judge->visible = false;
        Begin(self->judge, "ape_nrm_std_b", 1);
        self->judge->looping = false;
        self->eye = MakeVec4(-600.0f, 30.0f, 0.0f, 0.0f);
        self->target = MakeVec4(-520.0f, 20.0f, 0.0f, 0.0f);
        self->judge->visible = true;
        Task_setStep(TaskList_find(self, "Camera"), 0);
        Task_nextStep(step);
        Task_pushStep(step, 0x80000000, secondsToFrames(0.5f));
        break;
    case 24:
        if (self->failed)
            self->judgeLast = Begin(self->judge, "ape_mng_flagdown0_b", 1);
        else
            self->judgeLast = Begin(self->judge, "ape_mng_flagup0_b", 1);
        self->judge->looping = false;
        Task_nextStep(step);
        break;
    case 25:
        if (self->failed) {
            if (self->judgeLast * 0.8f < self->judge->length) {
                PlaySound("mini01_error");
                Task_nextStep(step);
            }
        } else {
            if (self->judgeLast * 0.5f < self->judge->length) {
                PlaySound("mini01_OK");
                Task_nextStep(step);
            }
        }
        break;
    case 26:
        if (self->judgeLast == self->judge->length) {
            if (self->failed)
                Begin(self->judge, "ape_mng_flagdown1_b", 1);
            else
                Begin(self->judge, "ape_mng_flagup1_b", 1);
            self->judge->looping = true;
            Task_popStep(step);
        }
        break;
    case 27: {
        Vec4 from, to;
        from = self->part[self->set][0]->position;
        to = self->part[self->set][1]->position;
        f32 angle = apeThrowGame_angleOfXY(LaneX(to.q) - LaneX(from.q), LaneZ(to.q) - LaneZ(from.q));
        f32 distance = Length((to - from).q) + 100.0f;
        self->eye = from + Vec4(MakeVec4(fastCos(angle) * distance, 30.0f, fastSin(angle) * distance, 0.0f));
        self->target = from + Vec4(MakeVec4(fastCos(angle) * distance * 0.5f, 0.0f, fastSin(angle) * distance * 0.5f, 0.0f));
        Task_setStep(TaskList_find(self, "Camera"), 0);
        if (to[2] > 0.0f)
            angle = -angle;
        else
            angle = 3.1415927f - angle;
        Puppet_setAngle(self->runner, angle);
        from = to - Vec4(MakeVec4(fastSin(angle) * 70.0f, 0.0f, fastCos(angle) * 70.0f, 0.0f));
        from[1] = 0.0f;
        Puppet_setPosition(self->runner, &from);
        Begin(self->runner, "ape_nrm_run_b", 1);
        Task_nextStep(step);
        break;
    }
    case 28: {
        Vec4 position, goal;
        position = self->runner->position;
        goal = self->part[self->set][1]->position;
        f32 angle = Puppet_getAngle(self->runner);
        position = position + Vec4(MakeVec4(fastSin(angle), 0.0f, fastCos(angle), 0.0f));
        Puppet_setPosition(self->runner, &position);
        if (Length((goal - position).q) < 35.0f) {
            self->runnerLast = Begin(self->runner, "ape_nrm_runstop_b", 0);
            self->runner->looping = false;
            Task_nextStep(step);
        }
        break;
    }
    case 29: {
        Vec4 position, goal;
        position = self->runner->position;
        goal = self->part[self->set][1]->position;
        f32 angle = Puppet_getAngle(self->runner);
        position = position + Vec4(MakeVec4(fastSin(angle) * 0.5f, 0.0f, fastCos(angle) * 0.5f, 0.0f));
        if (Length((goal - position).q) > 27.0f) {
            Puppet_setPosition(self->runner, &position);
        } else if (self->runnerLast == self->runner->length) {
            self->runnerLast = BeginAfter(self->runner, "ape_nrm_std_b", 0);
            self->runner->looping = true;
            Task_nextStep(step);
            Task_pushStep(step, 0x80000000, secondsToFrames(1.0f));
        }
        break;
    }
    case 30:
        if (self->failed)
            self->runnerLast = Begin(self->runner, "ape_mng_flagdown0_b", 1);
        else
            self->runnerLast = Begin(self->runner, "ape_mng_flagup0_b", 1);
        self->runner->looping = false;
        Task_nextStep(step);
        break;
    case 31:
        if (self->runnerLast == self->runner->length) {
            if (self->failed)
                Begin(self->runner, "ape_mng_flagdown1_b", 1);
            else
                Begin(self->runner, "ape_mng_flagup1_b", 1);
            self->runner->looping = true;
            Task_popStep(step);
        }
        break;
    case 32:
        if (step)
            step->finish();
        return;
    }
    if (self->skippable) {
        for (s32 i = 0; i < self->loadout->players; i++) {
            if (Pressed(i, 0x40) || Pressed(i, 0x80) || Pressed(i, 0x100) || Pressed(i, 0x200)) {
                self->skipped = true;
                Task_setStep(step, 32);
                break;
            }
        }
    }
}
