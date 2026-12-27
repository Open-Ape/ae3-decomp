#include "common.h"
#include "m2c_ee_packed.h"

/* matching device: -mvu0-use-vf1-vf31 for the transforms and vf0 for the unit W lane. */
typedef float Vec __attribute__((vector_size(16)));
register Vec unit asm("vf0");

/* matching device: -fforce-addr preserves the draw call argument order.
   Pack the low pair first for the color and rotation vectors. */
static inline s128 pack(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    return m2c_ee_ppacw(zw, xy);
}

struct Inverse {
    union {
        struct { Vec x, y, z, pos; };
        Vec rows[4];
        s128 packed[4];
    };

    /* matching device: the packed Y store and position load keep the timer update
       interleaved with the four row copies. */
    Inverse(const Inverse &b)
    {
        const Vec *p = b.rows;
        s128 *bits = packed;
        const s128 *q = b.packed;
        x = p[0];
        bits[1] = (s128)p[1];
        z = p[2];
        pos = (Vec)q[3];
    }
};

struct Matrix {
    s128 x, y, z, pos;
    Matrix();
};

template<class T> static inline Vec transform(const T &m, Vec p, Vec last)
{
    Vec t = __builtin_mips5900_vmulbc(15, (Vec)m.x, p, 1, p);
    t = __builtin_mips5900_vmaddbc(15, t, (Vec)m.y, p, 2, p);
    t = __builtin_mips5900_vmaddbc(15, t, (Vec)m.z, p, 4, p);
    return __builtin_mips5900_vmaddbc(15, t, (Vec)m.pos, last, 8, p);
}

static inline Vec lengthSquared(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    return __builtin_mips5900_vaddbc(15, d, d, 4, d);
}

static inline Vec normalized(Vec v)
{
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, lengthSquared(v), 1));
    return __builtin_mips5900_vmulf(15, v, inv, v);
}

static inline Vec direction(Vec v)
{
    /* matching device: reuse vf2 for the squared length and final direction. */
    register Vec d asm("vf2") = lengthSquared(v);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    d = __builtin_mips5900_vmulf(15, v, inv, d);
    return d;
}

static inline Vec cross(Vec a, Vec b)
{
    return __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(a, b), b, a);
}

static inline f32 getX(Vec v)
{
    f32 result;
    /* matching device: extract the low word before the transfer to the FPU. */
    asm("sll %0,%1,0" : "=r"(result) : "r"(v));
    return result;
}

static inline Vec withY(s128 v, f32 y)
{
    s128 xy;
    /* matching device: insert Y in the low pair and preserve Z and W. */
    asm("pextlw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(v));
    return (Vec)m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), xy);
}

/* matching device: pack the homogeneous coordinate without changing XYZ. */
static inline s128 asPoint(s128 v)
{
    return m2c_ee_pcpyld(m2c_ee_prot3w(m2c_ee_ppacw_bits(1.0f, v)), v);
}

/* Inferred from the joint lookups, volume check and effect update. */
struct Joint {
    virtual void set(const Matrix &, s32);
};
struct Skeleton {
    virtual void slot0();
    virtual void slot1();
    virtual Joint *find(s128);
    virtual s32 read(s128, Matrix &);
};
struct Status {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual s32 test(s32, s32, s32);
};
struct Params { u8 pad[0x74]; f32 height, width; };
struct Actor_001B6414 {
    u8 pad[0x2C];
    Params *params;
    u8 pad30[0x650];
    u8 target[8];
    Status *status;
    u8 pad68C[0x70];
    f32 angle;
    u8 pad700[0x40];
    Matrix matrix;
};
struct Effect { u8 pad[8]; f32 scale; };
struct Motion { void *model; f32 value; };
struct State_001B6414 {
    void *vtable;
    Actor_001B6414 *actor;
    Motion motion;
    u8 volume[4];
    f32 previousX, remaining, elapsed;
    f32 distance, distanceStep, scale, scaleStep;
    u8 effect[4];
};

extern "C" {
extern const f32 game_pictureTime;
extern const s128 D_006D5C20, D_006D5C30;
extern Vec D_00735460;
Skeleton *EntityHandle_get(void *);
s32 ElephantSuctionVolume_testSphere(void *, const Matrix *, const s128 *, f32, f32, f32);
void ElephantSuctionVolume_drawDebug(void *, const Matrix *, const s128 *, f32, f32);
f32 fastSin(f32);
f32 fastCos(f32);
s128 simd_Vector_make(f32, f32, f32, f32);
Matrix *Matrix_multiply(Matrix *, const Matrix *, const Matrix *);
void enemyEffect_updateMatrix(void *, const Matrix &);
Effect *EffectHandle_playback(void *);
Inverse *Matrix_invert(Matrix *, const Matrix *);
void ElephantTrunk_setBend(Motion *, f32);
s32 enemy_ActionMachine_dispatch(void *, s32);
}

static inline Matrix rotationX(f32 angle)
{
    Matrix m;
    f32 s = fastSin(angle);
    f32 c = fastCos(angle);
    s128 x = pack(1.0f, 0.0f, 0.0f, 0.0f);
    s128 y = simd_Vector_make(0.0f, c, s, 0.0f);
    s128 z = simd_Vector_make(0.0f, -s, c, 0.0f);
    s128 pos = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    m.x = x;
    m.y = y;
    m.z = z;
    m.pos = pos;
    return Matrix(m);
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix m;
    Matrix_multiply(&m, &a, &b);
    return m;
}

static inline Matrix translation(s128 pos)
{
    Matrix m;
    /* matching device: the two masked writes define all four lanes before use. */
    Vec w;
    w = __builtin_mips5900_vmove(7, (Vec)pos, w);
    w = __builtin_mips5900_vmove(8, unit, w);
    s128 r = m2c_ee_pcpyud(0, m2c_ee_prot3w((s128)unit));
    s128 y = m2c_ee_pcpyud(r, 0);
    s128 x = m2c_ee_prot3w(y);
    s128 z = m2c_ee_prot3w(x);
    m.pos = (s128)w;
    m.x = x;
    m.y = y;
    m.z = z;
    return Matrix(m);
}

static inline Inverse inverse(const Matrix &m)
{
    Matrix temp;
    return *Matrix_invert(&temp, &m);
}

/* Pulls the player while in range, tries to catch them near the trunk and cancels after the trunk straightens on
 * timeout. */
extern "C" s32 ElephantSuction_updateBusy(State_001B6414 *self, void *event)
{
    Matrix m = self->actor->matrix;
    Matrix waist;
    EntityHandle_get(self->actor->target)->read(D_006D5C20, waist);
    Vec point = transform(m, D_00735460, D_00735460);
    Vec diff = __builtin_mips5900_vsub(15, point, (Vec)waist.pos, point);
    s128 displacement = (s128)diff;
    Params *p = self->actor->params;
    s32 hit = ElephantSuctionVolume_testSphere(self->volume, &m, &waist.pos, p->height, p->width, 5.0f);
    s128 packed;
    if (hit)
        packed = pack(1.0f, 0.0f, 0.0f, 1.0f);
    else
        packed = pack(0.0f, 1.0f, 0.0f, 1.0f);
    s128 color = packed;
    p = self->actor->params;
    ElephantSuctionVolume_drawDebug(self->volume, &m, &color, p->height, p->width);

    Vec flat = normalized(withY(m.z, 0.0f));
    m.z = (s128)flat;
    Vec forward = direction(withY((s128)flat, -0.2f));
    Vec right = cross((Vec)m.y, forward);
    Vec up = cross(forward, right);
    m.z = (s128)forward;
    m.x = (s128)right;
    m.y = (s128)up;
    enemyEffect_updateMatrix(self->effect, m * rotationX(1.570796371f));
    EffectHandle_playback(self->effect)->scale = self->scale;
    self->scale += self->scaleStep;

    if (hit) {
        /* matching device: keep the displacement in vf1 until it has been normalized. */
        register Vec v asm("vf1") = (Vec)displacement;

        Vec d = lengthSquared(v);
        f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
        Vec dir = __builtin_mips5900_vmulf(15, v, inv, d);
        /* matching device: reuse vf1 for the distance broadcast. */
        register Vec scale asm("vf1") = __builtin_mips5900_vpromotef(self->distance);
        Vec offset = __builtin_mips5900_vmulbc(15, dir, scale, 1, scale);
        s128 position = asPoint((s128)offset);
        Joint *joint = EntityHandle_get(self->actor->target)->find(D_006D5C30);
        joint->set(translation(position), 0);
    }
    self->distance += self->distanceStep;
    Inverse inv = inverse(m);
    m.x = (s128)inv.x;
    m.y = (s128)inv.y;
    m.z = (s128)inv.z;
    m.pos = (s128)inv.pos;
    Vec local = transform(inv, (Vec)waist.pos, unit);
    s32 result = 0;
    f32 value = self->motion.value;
    self->remaining -= game_pictureTime;
    if (self->remaining < 0.0f) {
        if (value < 0.0f) {
            value += game_pictureTime;
            if (value > 0.0f) {
                value = 0.0f;
                result = 1;
            }
        } else {
            value -= game_pictureTime;
            if (value < 0.0f) {
                value = 0.0f;
                result = 1;
            }
        }
    } else {
        f32 x = getX(local);
        if (x * self->previousX >= 0.0f) {
            f32 next = x < 0.0f ? value - game_pictureTime : value + game_pictureTime;
            value = (next >? -1.0f) <? 1.0f;
        }
        self->previousX = x;
        if (__builtin_sqrtf(getX(lengthSquared((Vec)displacement))) < 10.0f) {
            self->elapsed += game_pictureTime;
            if (self->elapsed > 0.1f && self->actor->status && (u8)self->actor->status->test(1, 0, 0))
                result = 2;
        } else {
            self->elapsed = 0.0f;
        }
    }
    ElephantTrunk_setBend(&self->motion, value);
    enemy_ActionMachine_dispatch(event, result);
    Actor_001B6414 *actor = self->actor;
    actor->angle += 0.5f;
    if (actor->angle > 3.141592741f)
        actor->angle -= 6.283185482f;
    return 0;
}
