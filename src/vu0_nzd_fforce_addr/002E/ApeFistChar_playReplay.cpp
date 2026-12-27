#include "common.h"
#include "name_compare.h"

/* matching device: -mvu0-use-vf1-vf31 for VU0 math and -fforce-addr for the frame addresses. */
typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
static inline u128 Q(v4sf a) { return (u128)a; }
static inline u128 Q(v4si a) { return (u128)a; }
static inline v4sf F(u128 a) { return (v4sf)a; }

static inline u128 MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    /* matching device: interleave scalar pairs before packing all four lanes. */
    v4si xy;
    u128 zw;
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return Q(__builtin_mips5900_ppacw((v4si)zw, xy));
}

struct Vec4;

struct ElemRef {
    Vec4 *const p;
    const s32 i;
    ElemRef(Vec4 *p_, s32 i_) : p(p_), i(i_) {}
    operator f32() const;
    void operator=(f32) const;
};

struct Vec4 {
    u128 q;
    Vec4() {}
    Vec4(u128 a) { q = a; }
    ElemRef operator[](s32 i) { return ElemRef(this, i); }
};

inline ElemRef::operator f32() const
{
    /* matching device: retain the EE shift latency and extract the low float word. */
    u128 t;
    __asm__("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(i * 4), "r"(p->q));
    f32 f;
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(t));
    return f;
}

/* Plain form of ElemRef for the one lane that is stored in a fixed order. */
struct LaneRef {
    Vec4 *p;
    s32 i;
};

struct Matrix {
    Vec4 r[4];
    Matrix();
};

struct Name {
    u128 a, b;
    bool operator==(const Name &other) const
    {
        return sameName(a, other.a) && sameName(b, other.b);
    }
};

/* The offsets follow the model calls and the 300-entry recording loop. */
struct Frame {
    f32 p[3], yaw, time;
    s32 state, event, value;
    const Name *motion;
};
struct Model {
    u8 pad0[0xF0];
    bool playing;
    u8 padF1[0xF];
    f32 time;
    u8 pad104[0x1D];
    bool enabled;
};
struct Parent {
    u8 pad0[0x50];
    Vec4 position, rotation;
};
struct Recorder {
    u8 pad0[0x24C];
    f32 speed;
    Model *model;
    u8 pad254[0xC];
    Vec4 position, rotation;
    u8 pad280[0x14];
    s32 state;
    u8 queue[4];
    f32 rate;
    u8 pad2A0[0x20];
    Parent *parent;
    s32 cursor, count;
    f32 previous;
    Frame frames[300];
    s32 timer, duration, slots[3];
    u8 pad2D14[0x10];
    const Name *motion;
    s32 event, value;
    u8 pad2D30[2];
    u8 recording;
};

extern "C" {
extern const Name D_00701D70;
s128 simd_Vector_make(f32, f32, f32, f32);
/* matching device: matrix pointers instead of vector pointers. */
v4sf *Matrix_multiply(Matrix *, const Matrix *, const Matrix *);
f32 fastSin(f32);
f32 fastCos(f32);
void Puppet_setRate(Model *, u32, f32);
/* matching device: the position is passed by reference. */
void Puppet_setPosition(Model *, const Vec4 &);
void Puppet_setAngle(Model *, f32);
void Puppet_preDraw(Model *);
void Puppet_draw(Model *);
void Puppet_update(Model *);
void Puppet_updateSimulations(Model *);
Matrix Puppet_markMatrixByName(Model *, const Name &);
void *EffectHandle_placement(void *);
/* matching device: the matrix is passed by reference. */
void EffectPlacement_setMatrix(void *, const Matrix &);
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix r;
    Matrix_multiply(&r, &a, &b);
    return r;
}

static inline Vec4 operator*(const Matrix &m, Vec4 p)
{
    v4sf t, o;
    t = __builtin_mips5900_vmulbc(15, F(m.r[0].q), F(p.q), 1, t);
    t = __builtin_mips5900_vmaddbc(15, t, F(m.r[1].q), F(p.q), 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, F(m.r[2].q), F(p.q), 4, t);
    o = __builtin_mips5900_vmaddbc(15, t, F(m.r[3].q), F(p.q), 8, o);
    return Vec4(Q(o));
}

static inline Matrix RotY(f32 a)
{
    Matrix m;
    f32 s = fastSin(a);
    f32 c = fastCos(a);
    u128 r0 = MakeVec4(c, 0.0f, -s, 0.0f);
    u128 r1 = simd_Vector_make(0.0f, 1.0f, 0.0f, 0.0f);
    u128 r2 = simd_Vector_make(s, 0.0f, c, 0.0f);
    u128 r3 = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    m.r[0].q = r0;
    m.r[1].q = r1;
    m.r[2].q = r2;
    m.r[3].q = r3;
    return Matrix(m);
}

static inline Matrix RotX(f32 a)
{
    Matrix m;
    f32 s = fastSin(a);
    f32 c = fastCos(a);
    u128 r0 = MakeVec4(1.0f, 0.0f, 0.0f, 0.0f);
    u128 r1 = simd_Vector_make(0.0f, c, s, 0.0f);
    u128 r2 = simd_Vector_make(0.0f, -s, c, 0.0f);
    u128 r3 = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    m.r[0].q = r0;
    m.r[1].q = r1;
    m.r[2].q = r2;
    m.r[3].q = r3;
    return Matrix(m);
}

static inline Matrix RotZ(f32 a)
{
    Matrix m;
    f32 s = fastSin(a);
    f32 c = fastCos(a);
    u128 r0 = MakeVec4(c, s, 0.0f, 0.0f);
    u128 r1 = simd_Vector_make(-s, c, 0.0f, 0.0f);
    u128 r2 = simd_Vector_make(0.0f, 0.0f, 1.0f, 0.0f);
    u128 r3 = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    m.r[0].q = r0;
    m.r[1].q = r1;
    m.r[2].q = r2;
    m.r[3].q = r3;
    return Matrix(m);
}

static inline void refresh(Recorder *self)
{
    Puppet_preDraw(self->model);
    Puppet_draw(self->model);
    Puppet_update(self->model);
    Puppet_updateSimulations(self->model);
}

extern "C" {
u128 simd_Vector_with(u128, s32, f32);
/* matching device: name by pointer, and s32 for the force and index arguments. */
s32 Puppet_setMotion(Model *, const Name *, s32, s32, f32);
void Puppet_applyMotions(Model *);
f32 Puppet_getMotionLength(Model *, s32, s32);
void ApeFistChar_setLampColor(Recorder *, s32);
}

inline void ElemRef::operator=(f32 value) const
{
    p->q = simd_Vector_with(p->q, i, value);
}

static inline Vec4 operator+(Vec4 a, const Vec4 &b)
{
    return Vec4(Q(__builtin_mips5900_vadd(15, F(a.q), F(b.q), F(a.q))));
}

static inline void setMotion(Model *model, const Name *name)
{
    if (Puppet_setMotion(model, name, 0, 0, 0.0f))
        Puppet_applyMotions(model);
    Puppet_getMotionLength(model, 0, 0);
}

/* The nontrivial copy passes the result of ApeFistChar_showEffect through a hidden pointer, as in its definition. */
struct Handle {
    u16 index, generation;
    Handle(const Handle &h) : index(h.index), generation(h.generation) {}
};
struct Effect { u8 pad[8]; f32 speed; };
struct System { u8 pad[0x30]; void *view; };
extern "C" {
Effect *EffectHandle_playback(void *);
s32 EffectHandle_isAlive(void *);
Handle ApeFistChar_showEffect(Recorder *, s32);
s32 secondsToFrames(f32);
s32 ApeFistChar_playSound(Recorder *, s32);
void sound_setPitch(s32, s32);
void sound_setVolume(s32, s32);
void drawZoomedPicture(void *, s32, u32, f32);
extern System *renderContexts;
extern f32 game_pictureRate;
}

static inline void playSound(Recorder *self, s32 id, f32 speed, s32 volume)
{
    s32 handle = ApeFistChar_playSound(self, id);
    sound_setPitch(handle, (s32)(speed * 4096.0f));
    sound_setVolume(handle, volume);
}

/* Shows the recorded fight at the given time in frames, with effects, slowed sounds and picture blur; returns 0 when
 * the record is over. */
/* matching device: -mno-check-zero-division for modulo by the buffer capacity. */
extern "C" s8 ApeFistChar_playReplay(Recorder *self, f32 input)
{
    /* matching device: use f24 for the input time and leave f25 for its fractional part. */
    register f32 frame asm("$f24") = input;
    s32 index = (s32)frame;
    f32 fraction = frame - index;
    if (self->model) {
        if (index >= self->count - 1)
            return 0;

        s32 current, next;
        if (self->count < 300) {
            current = index;
            next = index + 1;
        } else {
            current = (self->cursor + index) % 300;
            next = (self->cursor + index + 1) % 300;
        }
        Matrix world;
        const Matrix &rotated = RotY(self->parent->rotation[1]) * RotX(self->parent->rotation[0]) *
                                RotZ(self->parent->rotation[2]);

        /* matching device: keep all four matrix rows live across the frame loads. */
        register u128 y asm("t4") = rotated.r[1].q;
        register u128 z asm("t3") = rotated.r[2].q;
        register u128 x asm("t1") = rotated.r[0].q;
        register u128 w asm("t2") = rotated.r[3].q;
        world.r[1].q = y;
        world.r[2].q = z;
        world.r[0].q = x;
        world.r[3].q = w;

        Vec4 start = MakeVec4(self->frames[current].p[0], self->frames[current].p[1], self->frames[current].p[2], 0.0f);
        Vec4 end = MakeVec4(self->frames[next].p[0], self->frames[next].p[1], self->frames[next].p[2], 0.0f);
        Vec4 offset;
        /* matching device: order the two VU transfers and reuse vf2 for the scaled delta. */
        register v4sf p asm("vf1") = F(start.q);
        register v4sf q asm("vf2") = F(end.q);
        v4sf delta;
        register v4sf scaled asm("vf2");
        asm("" : "+j"(p), "+j"(q) : "r"(start.q));
        /* matching device: transfer the fraction through t0 between the vector loads and subtraction. */
        register f32 factor asm("t0");
        asm("mfc1 %0,%1" : "=r"(factor) : "f"(fraction), "j"(p));
        asm("" : "+j"(q), "+r"(factor));
        delta = __builtin_mips5900_vsub(15, q, p, delta);
        scaled = __builtin_mips5900_vmulf(15, delta, factor, scaled);
        /* matching device: spill the delta and open the lane reference only after the scaled delta is formed. */
        LaneRef slot;
        asm("sqc2 %2,%0" : "=m"(offset.q), "=m"(slot) : "j"(delta), "j"(scaled));
        self->position.q = Q(__builtin_mips5900_vadd(15, p, scaled, p));
        slot.p = &self->rotation;
        slot.i = 1;
        self->rotation.q = simd_Vector_with(self->rotation.q, 1, self->frames[current].yaw);
        self->rotation[1] = self->rotation[1] + (self->frames[next].yaw - self->rotation[1]) * fraction;

        f32 advance = 0.0f;
        if (*self->frames[current].motion == *self->frames[next].motion &&
            self->frames[next].time > self->frames[current].time)
            advance = self->frames[next].time - self->frames[current].time;
        advance = self->frames[current].time + advance * fraction;

        f32 speed = frame - self->previous;
        self->previous = frame;
        if (speed <= 0.0f)
            speed = 1.0f;
        Puppet_setRate(self->model, 0, speed);
        setMotion(self->model, self->frames[current].motion);
        Model *active = self->model;
        active->time = advance;
        active->playing = false;
        offset = world * self->position + self->parent->position;
        Puppet_setPosition(active, offset);

        /* matching device: reload the rotation pointer in t5 before extracting its second lane. */
        register Vec4 *lane asm("t5") = &self->rotation;
        u128 bits;
        asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2"
            : "=r"(bits) : "r"(4), "r"(self->rotation.q), "r"(lane));
        /* matching device: retain the lane reference and transfer its low word through t6. */
        const ElemRef &yaw = self->rotation[1];
        (void)yaw;
        register f32 value asm("t6");
        asm("sll %0,%1,0" : "=r"(value) : "r"(bits));
        /* matching device: keep the pointer live until the shift has completed. */
        asm("" : "+r"(value) : "r"(lane));
        Puppet_setAngle(self->model, value);
        refresh(self);
        if (self->state != self->frames[current].state) {
            self->state = self->frames[current].state;
            ApeFistChar_setLampColor(self, self->state);
        }
        Name name;
        name = D_00701D70;
        world = Puppet_markMatrixByName(self->model, name);
        EffectPlacement_setMatrix(EffectHandle_placement(self->queue), world);
        EffectHandle_playback(self->queue)->speed = speed;
        Handle effect = ApeFistChar_showEffect(self, self->frames[current].event);
        if (EffectHandle_isAlive(&effect))
            EffectHandle_playback(&effect)->speed = speed;

        for (s32 i = 0; i < 3; ++i) {
            s32 at = (s32)frame - secondsToFrames(i * 0.166666657f);
            /* matching device: keep the slot index live across the time conversion. */
            asm("" : : "r"(i));
            if (at < 0 || at >= self->count - 1)
                continue;
            current = at;
            if (self->count >= 300)
                current = (self->cursor + at) % 300;
            if (self->slots[i] == self->frames[current].value)
                continue;
            self->slots[i] = self->frames[current].value;
            if (self->slots[i] < 4 && i == 0) {
                playSound(self, self->slots[0], speed, 126);
                playSound(self, self->slots[0], speed, 126);
            }
            if (self->slots[i] >= 4) {
                s32 volume = (3 - i) * 42;
                playSound(self, self->slots[i], speed, volume);
                s32 sound = ApeFistChar_playSound(self, self->slots[i]);
                sound_setPitch(sound, (s32)(speed * 4096.0f));
                sound_setVolume(sound, volume / 3);
            }
        }

        if (self->timer && --self->timer >= 0) {
            s32 alpha = 80;
            if (self->timer < 10)
                alpha = self->timer * 8;
            else if (self->timer >= self->duration - 10)
                alpha = (self->duration - self->timer) * 8;
            drawZoomedPicture(renderContexts->view, alpha, 0x808080, 1.0f);
        }
        /* A lookahead past the end keeps the last valid frame index. */
        index += 2;
        if (index < self->count) {
            current = index;
            if (self->count >= 300)
                current = (self->cursor + index) % 300;
        }
        s32 event = self->frames[current].event;
        if (event == 1 || event == 2)
            self->duration = self->timer = (s32)(game_pictureRate * 0.85f);
        else if (event == 5)
            self->duration = self->timer = 1024;
        else if (event == 4)
            self->timer = (s32)(game_pictureRate * 1.7f);
        return 1;
    }
    return 0;
}
