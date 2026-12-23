/* matching device: -mvu0-use-vf1-vf31 enables the VU0 vector builtins, -fforce-addr keeps the address of each part in
   a register and -fno-exceptions removes the cleanup around new. */
// boss_TomoukiTestRobo_doUpdate: update of an actor. Runs the handler of the current state, moves along a line or
// along an arc when the speeds of the two sides differ, turns the head and arm joints, updates the color overlay,
// creates the effects that were requested, and scales two parts with the speed. Field names are inferred from their
// use.
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* matching device: vf0 is the constant vector (0, 0, 0, 1). */
register v4sf vz asm("vf0");

static inline u128 Q(v4sf a) { return (u128)a; }
static inline u128 Q(v4si a) { return (u128)a; }
static inline v4sf F(u128 a) { return (v4sf)a; }

static inline u128 Vec(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy;
    u128 zw;
    /* matching device: each inner pack takes the low words of two scalar inputs. The two results have different types so
       that the scheduler keeps them together. */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return Q(__builtin_mips5900_ppacw((v4si)zw, (v4si)xy));
}

static inline f32 GetX(u128 v)
{
    f32 f;
    /* matching device: read the low word as a float without conversion. */
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}

static inline f32 GetW(u128 v)
{
    return GetX(Q(__builtin_mips5900_prot3w((v4si)__builtin_mips5900_pcpyud((v2di)v, (v2di)(u128)0))));
}

static inline u128 SetW(u128 v, f32 w)
{
    v4si t;
    /* matching device: join the new W with the original Z. */
    __asm__("ppacw %0,%1,%2" : "=r"(t) : "r"(w), "r"(v));
    return (u128)__builtin_mips5900_pcpyld((v2di)__builtin_mips5900_prot3w(t), (v2di)v);
}

static inline v4sf Add(v4sf a, v4sf b) { return __builtin_mips5900_vadd(15, a, b, a); }
static inline v4sf Sub(v4sf a, v4sf b) { return __builtin_mips5900_vsub(15, a, b, a); }
static inline v4sf Mul(v4sf a, f32 b) { return __builtin_mips5900_vmulf(15, a, b, a); }

static inline v4sf Cross(v4sf a, v4sf b)
{
    return __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(a, b), b, a);
}

static inline v4sf Normalized(v4sf v)
{
    v4sf d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vz, 8, d, 1));
    d = __builtin_mips5900_vmulf(15, v, inv, d);
    return d;
}

static inline f32 Length(v4sf v)
{
    v4sf d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    return __builtin_sqrtf(GetX(Q(d)));
}

struct Vec4 {
    u128 q;
    Vec4() {}
};

struct Matrix;
struct Name { u128 a, b; };
struct Lane { u128 *p; s32 i; u8 pad[8]; };
/* matching device: a second type for the written lane, so that it gets its own stack slot. */
struct LaneRef { u128 *p; s32 i; u8 pad[8]; };

static inline f32 Read(const Lane &l)
{
    u128 t;
    /* matching device: select a word with the EE shift sequence. */
    __asm__("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(l.i * 4), "r"(*l.p));
    return GetX(t);
}

extern "C" {
void func_00441F40(Matrix *);
Matrix *func_00441F70(Matrix *, const Matrix *, const Matrix *);
}

struct Matrix {
    u128 x, y, z, w;
    Matrix() { func_00441F40(this); }
};

struct boss_TomoukiTestRobo;
struct Methods { u8 gap[0x2C]; Matrix (*world)(boss_TomoukiTestRobo *); };

/* The position of one side with its speed. */
struct Key { u128 v; f32 s; u8 pad[12]; };

/* A part with its own matrix, created on first use. */
struct Part {
    u8 pad[0x24];
    Matrix *m;
    void set(Matrix v)
    {
        if (!m)
            m = new Matrix;
        *m = v;
    }
};

struct boss_TomoukiTestRobo {
    Methods *methods;
    u8 pad4[0x54];
    s32 state;
    u8 pad5C[0x84];
    u8 *model;
    u8 padE4[0xC];
    u128 position;
    u128 direction;
    u8 pad110[0x10];
    f32 dt;
    u8 pad124[0xC];
    Key current, target;
    u128 velocity;
    u8 pad180[0x14];
    u8 pad194[0x14];
    u8 pad1A8[0x40];
    u8 locked, visible;
    f32 aim, turn;
    u8 unk1F4, unk1F5;
    f32 lean;
    u8 pad1FC[0x3B4];
    Part first;
    u8 pad5D8[0xB8];
    Part second;
};

#define AT(type, off) (*(type *)((u8 *)p + (off)))

extern "C" {
extern u8 D_00698E48[];
extern const char D_006C1790[], D_006C17A0[], D_006C17B0[], D_006C17C0[], D_006C17C8[], D_006C11B0[];
s32 func_0036F508(void *, s32, s32);
u128 func_00359D08();
void func_0010D080(void *, u128);
void func_0010CD14(void *);
void func_0010A474(void *, void *);
void func_0010B244(void *, void *);
u8 *func_0010F894(void *);
u128 func_001063BC(u128);
f32 func_00106E84(u128, u128);
void Octaword_fromText(Name *, const char *);
s32 func_0023C194(void *, const Name *, s32);
Matrix *func_0023CDB4(void *);
f32 fastSin(f32);
f32 fastCos(f32);
u128 func_0044BD3C(f32, f32, f32, f32);
void func_002464D0(void *);
void func_0026AF80(void *, s32);
void func_0026AF54(void *, f32);
void func_0026AF28(void *, u128);
Matrix func_00105710(void *, const char *);
u128 func_00468E24(Matrix *, u128);
void BulletEntity_006AEAB8_create(Name *, const char *, u128, u128, void *);
void boss_Missile_006A5320_construct(void *, u128, u128);
u128 func_0044BD80(u128, s32, f32);
s32 func_00108894(u128, f32);
u128 func_001088D4(u128, f32);
void func_0010A86C(void *);
void func_0023964C(void *);
f32 func_001044B8(boss_TomoukiTestRobo *, s32);
void func_00484438(boss_TomoukiTestRobo *);
void func_0048489C(boss_TomoukiTestRobo *);
void func_00484A24(boss_TomoukiTestRobo *);
void func_00484CF4(boss_TomoukiTestRobo *);
void func_00485298(boss_TomoukiTestRobo *);
}

template <class L>
static inline void Set(L &l, u128 *v, s32 i, f32 f)
{
    l.p = v;
    l.i = i;
    *v = func_0044BD80(*v, i, f);
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix r;
    func_00441F70(&r, &a, &b);
    return r;
}

static inline v4sf Rotate(const Matrix &m, v4sf v)
{
    v4sf t = v;
    t = __builtin_mips5900_vmulbc(15, F(m.x), v, 1, t);
    t = __builtin_mips5900_vmaddbc(15, t, F(m.y), v, 2, t);
    return __builtin_mips5900_vmaddbc(15, t, F(m.z), v, 4, t);
}

static inline Matrix RotateX(f32 angle)
{
    Matrix m;
    f32 s = fastSin(angle);
    f32 c = fastCos(angle);
    u128 x = Vec(1.0f, 0.0f, 0.0f, 0.0f);
    u128 y = func_0044BD3C(0.0f, c, s, 0.0f);
    u128 z = func_0044BD3C(0.0f, -s, c, 0.0f);
    u128 w = func_0044BD3C(0.0f, 0.0f, 0.0f, 1.0f);
    m.x = x;
    m.y = y;
    m.z = z;
    m.w = w;
    return Matrix(m);
}

static inline Matrix RotateZ(f32 angle)
{
    Matrix m;
    f32 s = fastSin(angle);
    f32 c = fastCos(angle);
    u128 x = Vec(c, s, 0.0f, 0.0f);
    u128 y = func_0044BD3C(-s, c, 0.0f, 0.0f);
    u128 z = func_0044BD3C(0.0f, 0.0f, 1.0f, 0.0f);
    u128 w = func_0044BD3C(0.0f, 0.0f, 0.0f, 1.0f);
    m.x = x;
    m.y = y;
    m.z = z;
    m.w = w;
    return Matrix(m);
}

static inline Matrix Scale(f32 x, f32 y, f32 z)
{
    Matrix m;
    u128 v = func_0044BD3C(x, y, z, 0.0f);
    v4sf a = F(v), b = F(v), c = F(v);
    m.x = Q(__builtin_mips5900_vsub(14, a, a, a));
    m.y = Q(__builtin_mips5900_vsub(13, b, b, b));
    m.z = Q(__builtin_mips5900_vsub(11, c, c, c));
    m.w = Q(vz);
    return Matrix(m);
}

static inline s32 Joint(void *joints, Name &name, const char *text)
{
    Octaword_fromText(&name, text);
    return func_0023C194(joints, &name, 0);
}

static inline f32 Abs(f32 a)
{
    /* matching device: abs.s without the FPU latency of the builtin. */
    asm("abs.s %0,%0" : "+f"(a));
    return a;
}

/* matching device: min.s and max.s in place, so that each bound is loaded just before its use. */
static inline f32 Min(f32 a, f32 b)
{
    asm("min.s %0,%0,%1" : "+f"(a) : "f"(b));
    return a;
}

static inline f32 Max(f32 a, f32 b)
{
    asm("max.s %0,%0,%1" : "+f"(a) : "f"(b));
    return a;
}

static inline f32 Clamp(f32 v, f32 lo, f32 hi)
{
    return Max(lo, Min(hi, v));
}

extern "C" void boss_TomoukiTestRobo_doUpdate(boss_TomoukiTestRobo *p)
{
    switch (p->state) {
    case 1: func_00484438(p); break;
    case 3: func_0048489C(p); break;
    case 4: func_00484A24(p); break;
    case 6: func_00484CF4(p); break;
    case 7: func_00485298(p); break;
    case 8:
        if (func_001044B8(p, 1) == 0.0f) {
            p->current.s = 0.0f;
            p->unk1F5 = true;
            p->target.s = 0.0f;
        }
        break;
    case 0: case 2: case 5: break;
    }

    f32 speed = p->current.s, goal = p->target.s;
    func_0010A474(&AT(u8, 0x2250), &AT(u8, 0x124));
    func_0010B244(&AT(u8, 0x2270), &AT(u8, 0x128));
    if (AT(f32, 0x1AC4) / AT(f32, 0x1ACC) < 0.25f && !func_0036F508(D_00698E48, 0, 25)) {
        void *effect = &AT(u8, 0x850);
        v4sf point = Add(Add(F(p->position), Mul(F(func_00359D08()), 5.0f)), Mul(F(p->direction), 10.0f));
        func_0010D080(effect, Q(Add(point, F(Vec(0.0f, 5.0f, 0.0f, 0.0f)))));
        func_0010CD14(effect);
    }

    f32 level;
    u128 delta;
    if (speed == goal) {
        level = 0.5f;
        delta = Q(Mul(F(p->direction), p->current.s));
    } else {
        f32 a = p->current.s, b = p->target.s;
        f32 distance = Length(Sub(F(p->current.v), F(p->target.v)));
        f32 radius = Clamp(-(distance * (a + b)) / ((b - a) + (b - a)), 1000.0f, -1000.0f);
        level = (a - b) * 0.01f + 0.5f;
        level = Max(Min(level, 1.0f), 0.0f);
        Vec4 points[2];
        for (s32 i = 0; i < 2; ++i) {
            Key &key = (&p->current)[i];
            Lane lane;
            lane.p = &key.v;
            lane.i = 0;
            f32 r = radius - Read(lane);
            f32 angle = key.s * p->dt / r;
            v4sf v = F(Vec(r - fastCos(angle) * r, 0.0f, fastSin(angle) * r, 0.0f));
            points[i].q = Q(Add(v, F(key.v)));
        }
        v4sf middle = Mul(Add(F(points[0].q), F(points[1].q)), 0.5f);
        /* The world matrix is read again for the second vector. */
        {
            Matrix m = p->methods->world(p);
            p->direction = Q(Rotate(m, Normalized(Cross(Sub(F(points[1].q), F(points[0].q)), F(Vec(0.0f, 1.0f, 0.0f, 0.0f))))));
        }
        {
            Matrix m = p->methods->world(p);
            delta = Q(Rotate(m, Mul(middle, 1.0f / p->dt)));
        }
    }
    p->velocity = delta;
    p->position = Q(Add(F(p->position), Mul(*(v4sf *)&p->velocity, p->dt)));
    *(f32 *)(p->model + 0x1D0) = level;

    void *joints = *(void **)(func_0010F894(p->model) + 0xFC);
    f32 aim = func_00106E84(p->direction, func_001063BC(p->position));
    p->visible = true;
    if (aim > -1.2566371f && aim < 1.2566371f)
        p->visible = false;
    if (aim > 1.8849556f)
        aim = 3.1415927f - aim;
    if (aim < -1.8849556f)
        aim = -3.1415927f - aim;
    /* matching device: clamp in place, as in Min and Max. */
    asm("min.s %0,%0,%1" : "+f"(aim) : "f"(1.2566371f));
    asm("max.s %0,%0,%1" : "+f"(aim) : "f"(-1.2566371f));
    p->aim = aim;
    if (!p->locked) {
        p->aim = 0;
        p->visible = true;
    }
    p->turn += (p->aim - p->turn) * p->dt * 4.0f;

    Name name;
    {
        s32 index = Joint(joints, name, D_006C1790);
        Matrix *out = &func_0023CDB4(joints)[index];
        *out = func_0023CDB4(joints)[index] * RotateX(p->turn);
    }
    p->lean = Abs(p->turn) * 0.15f;
    {
        s32 index = Joint(joints, name, D_006C17A0);
        Matrix *out = &func_0023CDB4(joints)[index];
        *out = func_0023CDB4(joints)[index] * RotateZ(p->lean);
    }
    {
        s32 index = Joint(joints, name, D_006C17A0);
        Matrix *out = &func_0023CDB4(joints)[index];
        *out = func_0023CDB4(joints)[index] * RotateZ(p->lean);
    }

    func_002464D0(&AT(u8, 0x1AE0));
    bool active = AT(u32, 0x1B00) != 0;
    u128 color = AT(u128, 0x1AF0);
    if (active) {
        func_0026AF80(func_0010F894(p->model), active);
        func_0026AF54(func_0010F894(p->model), GetW(color));
        func_0026AF28(func_0010F894(p->model), SetW(color, 1.0f));
    }
    if (p->unk1F4) {
        p->unk1F4 = false;
        Matrix muzzle = func_00105710(func_0010F894(p->model), D_006C17B0);
        u128 aimed = func_00468E24(&muzzle, func_0044BD3C(0.0f, -1.0f, 0.0f, 0.0f));
        u128 at = muzzle.w;
        Name label;
        Octaword_fromText(&label, D_006C17C0);
        BulletEntity_006AEAB8_create(&label, D_006C17C8, at, aimed, p);
        func_0010CD14(&AT(u8, 0x1340));
    }
    if (p->unk1F5) {
        p->unk1F5 = false;
        Matrix muzzle = func_00105710(func_0010F894(p->model), D_006C11B0);
        u128 at = muzzle.w;
        u128 aimed = func_00468E24(&muzzle, func_0044BD3C(0.0f, -1.0f, 0.0f, 0.0f));
        boss_Missile_006A5320_construct(::operator new(0x8B0), at, aimed);
    }
    p->position = Q(Add(F(p->position), F(AT(u128, 0x1B40))));
    {
        LaneRef height;
        Set(height, &p->position, 1, 0.0f);
    }
    if (func_00108894(p->position, 700.0f))
        p->position = func_001088D4(p->position, 700.0f);
    func_0010A86C(&AT(u8, 0x1A8));
    func_0023964C(&AT(u8, 0x194));

    f32 size = Length(F(p->velocity)) * 0.0041666664f;
    /* matching device: the label gives the matrix its address name. */
    static Matrix scale asm("D_007714F0");
    scale = Scale(size, size, size);
    p->first.set(scale);
    p->second.set(scale);
}

/* matching device: give the guard byte its address name. */
asm("D_0072C758 = _ZGVZ29boss_TomoukiTestRobo_doUpdateE5scale");
