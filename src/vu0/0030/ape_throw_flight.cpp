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
    u8 pad0[0x40];
    u128 position;
    u8 pad50[0x30];
    u128 scale;
    u8 pad90[0x60];
    bool looping;
    u8 padF1[0xF];
    f32 length;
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

/* The same 32 bytes as an effect key: a separate type, so it does not share a stack slot with a Name. */
struct EffectName {
    s128 lo, hi;
    EffectName(const Name &name) { lo = name.lo; hi = name.hi; }
};

struct Hit {
    Vec4 point, normal;
    u8 pad20[12];
    bool found;
    u8 pad2D[3];
};

struct Tuning {
    s32 id;
    f32 speedLoss, turnRate, fallRate, bounce;
    f32 bonus;
    s32 pad18;
};

struct Slot { u16 pad0, pad2; };

struct Loadout {
    Slot name;
    struct { u16 tool, wheel; } slot[4];
};

/* Four pairs of parts and their last frames, selected by the current set. */
struct Self {
    u8 pad0[0x165C];
    Loadout *loadout;
    u8 pad1660[8];
    s32 set;
    u8 pad166C[0x44];
    Part *part[4][2];
    f32 last[4][2];
    u8 pad16F0[0x50];
    f32 gravity;
    u8 pad1744[0xC];
    Vec4 rotation, velocity;
    f32 speed;
    u8 pad1774[0xC];
    s32 landings;
    u8 pad1784[0xC];
    Vec4 firstPoint, firstNormal, lastPoint, lastNormal;
    s32 mode;
    u8 pad17D4;
    bool flying;
};

extern "C" {
s128 func_0044BD3C(f32, f32, f32, f32);
f32 func_0036DA14(f32);
f32 func_0036DBF4(f32);
f32 func_00304ED4(f32, f32);
v4sf *func_00441F70(Matrix *, const Matrix *, const Matrix *);
/* matching device: the definition returns s32; the result is not used here. */
void func_00275F78(Part *, Matrix *);
void func_00276234(Part *, Vec4 *);
void func_0028FFB0(Hit *, v4sf, v4sf, s32, f32, s32, s32);
f32 func_00300A44(Self *, u128, u128, f32, f32);
s32 func_0025B1E0(Step *);
void func_0025B2AC(Step *);
void func_0025B208(Step *, s32, s32);
void func_0025B284(Step *, s32);
void func_0025B2E0(Step *);
void func_0035AB88(Name *, const char *);
s32 func_00276B68(Part *, const Name &, s32, s32, f32);
void func_002767F4(Part *);
f32 func_002773D4(Part *, s32, s32);
/* matching device: the definition takes the channel as u32. */
void func_00277118(Part *, s32, f32);
s32 func_00364818(const Name &);
/* matching device: the definition takes a plain result pointer and a quadword pointer, and returns the result pointer; it is not used here. */
void func_00165578(void *, const EffectName &, u128);
extern f32 D_00635484;
extern Tuning D_00696690[];
extern const Name D_00703BB0;
}

struct Rows {
    u128 x;
    v4si y;
    u128 z;
    v4sf w;
    Rows() {}
    Rows(const Rows &m) { x = m.x; y = m.y; z = m.z; w = m.w; }
};
extern "C" void func_00441F40(Rows *);

static inline Rows Translate(u128 t)
{
    Rows m;
    func_00441F40(&m);
    v4sf w;
    w = __builtin_mips5900_vmove(7, (v4sf)t, w);
    w = __builtin_mips5900_vmove(8, vz, w);
    v2di z = (v2di)(__int128_t)0;
    /* The axis variable is reused for the Z row, as in func_003A1C70. */
    u128 axis = (u128)vz;
    v2di r3 = __builtin_mips5900_pcpyud(z, (v2di)__builtin_mips5900_prot3w((v4si)axis));
    v2di r1 = __builtin_mips5900_pcpyud(r3, z);
    u128 r0 = (u128)__builtin_mips5900_prot3w((v4si)r1);
    axis = (u128)__builtin_mips5900_prot3w((v4si)r0);
    m.w = w;
    m.y = (v4si)r1;
    m.x = r0;
    m.z = axis;
    return Rows(m);
}

struct M44 {
    v4sf r0, r1, r2, r3;
};

struct ScaleMatrix {
    v4sf r[4];
    ScaleMatrix() {}
    ScaleMatrix &scale(v4sf s)
    {
        v4sf z = __builtin_mips5900_vsub(11, s, s, s);
        v4sf x = __builtin_mips5900_vsub(14, s, s, s);
        s = __builtin_mips5900_vsub(13, s, s, s);
        r[1] = s;
        r[0] = x;
        r[2] = z;
        r[3] = vz;
        return *this;
    }
};

static inline M44 ScaleV(u128 v)
{
    ScaleMatrix m;
    M44 t;
    func_00441F40((Rows *)&m);
    t.r3 = vz;
    m.scale((v4sf)v);
    t.r0 = m.r[0];
    t.r1 = m.r[1];
    t.r2 = m.r[2];
    return t;
}

static inline Matrix operator*(const Matrix &a, const M44 &b)
{
    Matrix r;
    func_00441F70(&r, &a, (const Matrix *)&b);
    return r;
}

static inline Matrix operator*(const Rows &a, const Matrix &b)
{
    Matrix r;
    func_00441F70(&r, (const Matrix *)&a, &b);
    return r;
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

static inline Matrix RotX(f32 a)
{
    Matrix m;
    f32 s = func_0036DA14(a);
    f32 c = func_0036DBF4(a);
    u128 r0 = MakeVec4(1.0f, 0.0f, 0.0f, 0.0f), r1 = func_0044BD3C(0.0f, c, s, 0.0f),
         r2 = func_0044BD3C(0.0f, -s, c, 0.0f), r3 = func_0044BD3C(0.0f, 0.0f, 0.0f, 1.0f);
    m.r[0].q = r0;
    m.r[1].q = r1;
    m.r[2].q = r2;
    m.r[3].q = r3;
    return Matrix(m);
}

/* The packed mask of a four-lane compare. */
static inline u128 EqualLanes(u128 a, u128 b)
{
    v4si mask = __builtin_mips5900_pceqw((v4si)a, (v4si)b);
    return (u128)__builtin_mips5900_ppach((v8hi)(__int128_t)0, (v8hi)mask);
}

static inline s32 Equal(u128 a, u128 b)
{
    s32 equal;
    /* matching device: reduce the inverted mask to a flag. */
    __asm__("nor %0,$0,%1\n\tsltiu %0,%0,1" : "=r"(equal) : "r"(EqualLanes(a, b)));
    return equal;
}

static inline s32 NotEqual(u128 a, u128 b)
{
    s32 differs;
    /* matching device: reduce the inverted mask to a flag. */
    __asm__("nor %0,$0,%1\n\tsltu %0,$0,%0" : "=r"(differs) : "r"(EqualLanes(a, b)));
    return differs;
}

/* The same value in all four lanes. */
static inline u128 Splat(f32 f)
{
    v4si pair;
    /* matching device: pack the scalar lanes without a memory round trip. */
    __asm__("ppacw %0,%1,%1" : "=r"(pair) : "r"(f));
    return Q(__builtin_mips5900_ppacw(pair, pair));
}

static inline Vec4 operator*(const Vec4 &v, f32 f)
{
    return Vec4(Q(__builtin_mips5900_vmulf(15, (v4sf)v.q, f, (v4sf)v.q)));
}

static inline Vec4 operator+(const Vec4 &a, const Vec4 &b)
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

static inline f32 LaneY(u128 v) { return LaneX((u128)__builtin_mips5900_prot3w((v4si)v)); }

static inline u128 WithY(u128 v, f32 y)
{
    v2di low;
    /* matching device: interleave X and the new Y. */
    __asm__("pextlw %0,%1,%2" : "=r"(low) : "r"(y), "r"(v));
    return (u128)__builtin_mips5900_pcpyld(__builtin_mips5900_pcpyud((v2di)v, (v2di)v), low);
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
    return Root(LaneX(Q(s)));
}

/* Starts a motion on the second part of the current pair. */
static inline f32 Begin(Self *self, s32 set, const char *name)
{
    Part *part = self->part[set][1];
    Name key;
    func_0035AB88(&key, name);
    if (func_00276B68(part, key, 0, 0, 0.0f))
        func_002767F4(part);
    return func_002773D4(part, 0, 0);
}

/* The wheel rows follow the eight tool rows. */
static inline const Tuning &Wheel(Self *self)
{
    const Tuning *row = &D_00696690[self->loadout->slot[self->set].wheel];
    return row[8];
}

static inline void Place(Part *part, Vec4 *position) { func_00276234(part, position); }

static inline f32 FallRate(Self *self)
{
    if (self->mode == 3 || self->mode == 5)
        return 100.0f;
    return Wheel(self).fallRate;
}

static inline f32 Bounce(Self *self)
{
    if (self->mode == 4 || self->mode == 5)
        return 100.0f;
    return Wheel(self).bounce;
}

static inline void PlaySound(const char *name)
{
    Name key;
    func_0035AB88(&key, name);
    func_00364818(key);
}

static inline void SpawnEffect(const Name &name, u128 position)
{
    s32 handle[4];
    EffectName copy(name);
    func_00165578(handle, copy, position);
}

/* Throws the ape, bounces it off the ground and leaves it dizzy where it stops. */
extern "C" void func_00302BF4(Self *self, Step *step)
{
    f32 limit = 0.08f;
    switch (func_0025B1E0(step)) {
    case 0: {
        self->flying = true;
        s32 set = self->set;
        self->last[set][1] = Begin(self, set, "ape_mng_fly0_b");
        func_00277118(self->part[self->set][1], 0, 1.0f);
        self->part[self->set][1]->looping = false;
        func_0025B2AC(step);
        func_0025B208(step, 10, 0);
        break;
    }
    case 1:
        Begin(self, self->set, "ape_mng_fly2_b");
        func_00277118(self->part[self->set][1], 0, 1.0f);
        self->part[self->set][1]->looping = true;
        func_0025B2AC(step);
        break;
    case 2:
        limit = limit - FallRate(self) * (0.01f * 0.01f);
        if (self->velocity[1] <= -limit || self->velocity[1] == 0.0f)
            func_0025B2AC(step);
        break;
    case 3:
        Begin(self, self->set, "ape_mng_fly1_b");
        func_00277118(self->part[self->set][1], 0, 1.0f);
        self->part[self->set][1]->looping = true;
        func_0025B2AC(step);
        break;
    case 4:
        if (self->landings) {
            /* matching device: both arms are the same; the test keeps the unused lane reference. */
            if (self->firstNormal[1] > 0.999f && self->rotation[0] > 0.0f)
                func_0025B284(step, 7);
            else
                func_0025B284(step, 7);
        }
        break;
    case 5:
        self->part[self->set][1]->looping = false;
        func_0025B2AC(step);
        break;
    case 6:
        func_0025B284(step, 11);
        break;
    case 7: {
        s32 set = self->set;
        self->last[set][1] = Begin(self, set, "ape_mng_land_b");
        self->part[self->set][1]->looping = false;
        self->rotation[0] = 0.0f;
        func_0025B2AC(step);
        break;
    }
    case 8:
        if (Equal(self->velocity.q, Splat(0.0f))) {
            func_0025B2AC(step);
            func_0025B208(step, 10, 0);
        }
        break;
    case 9: {
        s32 set = self->set;
        self->last[set][1] = Begin(self, set, "ape_nrm_piyo1_b");
        self->part[self->set][1]->looping = true;
        func_0025B284(step, 11);
        break;
    }
    case 10:
        if (self->last[self->set][1] == self->part[self->set][1]->length)
            func_0025B2E0(step);
        break;
    case 11:
        if (step)
            step->finish();
        break;
    }

    if (NotEqual(self->velocity.q, Splat(0.0f))) {
        Matrix result;
        Matrix rot;
        Vec4 next, normal;
        v4sf position;
        if (self->flying) {
            f32 turn = (self->mode == 6 ? 1.5707964f : 0.15707962f) / D_00635484;
            /* One variable holds the turn rate and then the speed loss, in percent. */
            f32 rate;
            if (self->mode == 2 || self->mode == 5)
                rate = 100.0f;
            else
                rate = Wheel(self).turnRate;
            turn = turn * rate * 0.01f;
            self->rotation[1] = func_00300A44(self, self->part[self->set][1]->position,
                                              MakeVec4(1000.0f, 0.0f, 0.0f, 0.0f), self->rotation[1], turn);
            self->velocity[0] = self->speed * func_0036DA14(self->rotation[1]);
            self->velocity[2] = self->speed * func_0036DBF4(self->rotation[1]);
            if (self->mode == 1 || self->mode == 5)
                rate = 0.0f;
            else
                rate = Wheel(self).speedLoss;
            turn = (1.0f - rate * 0.01f) * 0.001f;
            self->speed *= 1.0f - turn;
        }
        position = (v4sf)self->part[self->set][1]->position;
#ifdef VERSION_SCPS_15096
        next = self->velocity + Vec4((u128)position);
#else
        next = Vec4((u128)position) + self->velocity * (59.94f / D_00635484);
#endif
        Place(self->part[self->set][1], &next);
        Hit hit;
        func_0028FFB0(&hit, position, (v4sf)next.q, 0, 0.0f, 0, 0);
        if (hit.found || next[1] < -5.0f) {
            self->flying = false;
            Place(self->part[self->set][1], (Vec4 *)&position);
            normal = hit.normal;
            if (normal[1] > 0.999f) {
                if (self->velocity[1] < -0.4f || self->landings == 0) {
                    PlaySound("mini01_landing_standup");
                    Name effect = D_00703BB0;
                    SpawnEffect(effect, (u128)position);
                }
            } else {
                if (self->velocity[1] < -0.4f || self->landings == 0) {
                    PlaySound("mini01_landing_crash");
                }
            }
            if (self->landings == 0) {
                self->firstPoint = self->part[self->set][1]->position;
                self->firstNormal = normal;
            }
            self->landings++;
            self->lastPoint = self->part[self->set][1]->position;
            self->lastNormal = normal;
            for (s32 i = 0; i < 3; i++) {
                if (normal[i] > 0.01f)
                    self->velocity[i] = self->velocity[i] * -normal[i];
                else if (normal[i] < -0.01f)
                    self->velocity[i] = self->velocity[i] * normal[i];
                f32 bounce = Bounce(self) * (0.01f * 0.2f) + 0.2f;
                self->velocity[i] = self->velocity[i] * bounce;
            }
            if (self->velocity[0] < 0.04f && self->velocity[0] > -0.04f && self->velocity[2] < 0.04f &&
                self->velocity[2] > -0.04f)
                self->velocity = Splat(0.0f);
        } else {
            self->gravity = limit <? self->gravity + 0.01f;
#ifdef VERSION_SCPS_15096
            self->velocity[1] = self->velocity[1] - self->gravity;
#else
            self->velocity[1] = self->velocity[1] - self->gravity * (59.94f / D_00635484);
#endif
        }
        if (self->landings == 0)
            self->rotation[0] = -func_00304ED4(Length(WithY(self->velocity.q, 0.0f)), LaneY(self->velocity.q));
        rot = RotY(self->rotation[1]) * RotX(self->rotation[0]);
        result = Translate(self->part[self->set][1]->position) * rot * ScaleV(self->part[self->set][1]->scale);
        func_00275F78(self->part[self->set][1], &result);
    }
}
