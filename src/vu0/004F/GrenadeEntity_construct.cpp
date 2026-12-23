/*
 * Constructor of a thrown grenade. It looks the grenade up by name in its table, works out the arc from the start to the
 * target position, creates the model at the start and plays its motion, and starts the effect that follows it.
 */
/* matching device: the folder flag enables the EE vector operations. */
#include "game/entity/GrenadeEntity.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

register v4sf vz asm("vf0");

struct Matrix {
    s128 x, y, z, w;
    Matrix();
};

/* matching device: the translation is built with a vector row, then copied row by row into a result of plain quadwords;
 * the two types give each its own stack slot */
struct Frame {
    s128 x, y, z;
    v4sf w;
    Frame();
};

struct Rows {
    s128 x, y, z, w;
    Rows(const Frame &m) { x = m.x; y = m.y; z = m.z; w = (s128)m.w; }
};

/* matching device: names are held as quadwords but compared and cleared as vectors */
#define VEC(x) (*(v4si *)&(x))

struct Name {
    s128 a, b;
    Name()
    {
        v4si zero = (v4si)(__int128_t)0;
        VEC(a) = zero;
        VEC(b) = zero;
    }
    Name(const char *text);
};

struct Effect {
    s16 index, id;
} __attribute__((packed, aligned(2)));

static inline s32 equal(s128 a, s128 b)
{
    s128 eq = (s128)__builtin_mips5900_pceqw((v4si)a, (v4si)b);
    s32 result;
    /* matching device: turn the four word results into one flag */
    asm("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(result) : "r"(eq));
    return result;
}

static inline bool motionIs(const GrenadeEntityParams *entry, const Name &o)
{
    return equal((s128)VEC(entry->motion.lo), (s128)VEC(o.a)) && equal((s128)VEC(entry->motion.hi), (s128)VEC(o.b));
}

extern "C" {
extern s64 D_006A2F28;
extern void *GrenadeEntity_vtable[];
extern u8 D_00698E48[];
extern const char D_006E9C50[], D_006E9C88[], D_006E9C90[];
void Entity_construct_base(GrenadeEntity *, const char *, s32, s32, s32);
s32 func_001D5518();
s32 func_00246F88(const char *, s32);
GrenadeEntityParams *func_001D54D4(s32, const Name &);
void Octaword_fromText(void *, const char *);
f32 func_0036F548(void *, f32, f32);
void func_00441F40(void *);
void func_00441F70(void *, const void *, const void *);
u128 func_0044BD3C(f32, f32, f32, f32);
Matrix *func_004585E0(void *, u128);
Matrix *func_00359E74(void *, u128);
void *func_00281870();
void *func_0028197C(void *, const Name &);
s32 func_0027F8CC(void *, const Name &, const Matrix &, s32);
void *func_0023F4A0();
/* matching device: 0023F6C4 is defined with integer arguments and an s32 result. The registers are the same. */
void func_0023F6C4(void *, const Name &, s32);
Effect *func_00238C80(Effect *, u128, const Name *, u128, f32);
void GrenadeEntity_construct(GrenadeEntity *, s32, const char *, u128, u128);
}

inline Name::Name(const char *text) { Octaword_fromText(this, text); }
inline Matrix::Matrix() { func_00441F40(this); }
inline Frame::Frame() { func_00441F40(this); }

static inline u128 Vector(f32 x, f32 y, f32 z, f32 w)
{
    u128 xy, zw;
    /* matching device: pack the scalar words directly */
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (u128)__builtin_mips5900_ppacw((v4si)zw, (v4si)xy);
}

static inline f32 getY(u128 v)
{
    f32 y;
    /* matching device: read the low word without a conversion */
    asm("sll %0,%1,0" : "=r"(y) : "r"(__builtin_mips5900_prot3w((v4si)v)));
    return y;
}

static inline u128 setY(v4sf v, f32 y)
{
    v4si lo;
    /* matching device: interleave the new Y word with the original X */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(v));
    v2di hi = __builtin_mips5900_pcpyud((v2di)v, (v2di)v);
    return (u128)__builtin_mips5900_pcpyld(hi, (v2di)lo);
}

static inline u128 setW(v4sf v, f32 w)
{
    v4si hi;
    /* matching device: pair the new W word with the original Z */
    asm("ppacw %0,%1,%2" : "=r"(hi) : "r"(w), "r"(v));
    return (u128)__builtin_mips5900_pcpyld((v2di)__builtin_mips5900_prot3w(hi), (v2di)v);
}

static inline v4sf difference(v4sf a, v4sf b)
{
    v4sf r;
    r = __builtin_mips5900_vsub(15, a, b, r);
    return r;
}

/* matching device: the same difference as a quadword, so that the height is read from a value of its own */
static inline u128 difference128(v4sf a, v4sf b)
{
    v4sf r;
    r = __builtin_mips5900_vsub(15, a, b, r);
    return (u128)r;
}

static inline v4sf scaled(v4sf v, f32 f)
{
    v4sf r;
    r = __builtin_mips5900_vmulf(15, v, f, r);
    return r;
}

static inline v4sf unitY()
{
    v4sf v;
    v = __builtin_mips5900_vsub(13, vz, vz, v);
    v = __builtin_mips5900_vaddbc(2, vz, vz, 8, v);
    return v;
}

static inline v4sf cross(v4sf a, v4sf b)
{
    v4sf acc = __builtin_mips5900_vopmula(a, b);
    return __builtin_mips5900_vopmsub(acc, b, a);
}

static inline v4sf normalize(v4sf v)
{
    v4sf d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vz, 8, d, 1));
    return scaled(v, inv);
}

static inline Rows Translate(u128 t)
{
    Frame m;
    v4sf w;
    w = __builtin_mips5900_vmove(7, (v4sf)t, w);
    w = __builtin_mips5900_vmove(8, vz, w);
    v2di z = (v2di)(__int128_t)0;
    v2di r3 = __builtin_mips5900_pcpyud(z, (v2di)__builtin_mips5900_prot3w((v4si)vz));
    u128 r1 = (u128)__builtin_mips5900_pcpyud(r3, z);
    v4si r0 = __builtin_mips5900_prot3w((v4si)r1);
    v4si r2 = __builtin_mips5900_prot3w((v4si)r0);
    m.x = (s128)r0;
    m.y = (s128)r1;
    m.z = (s128)r2;
    m.w = w;
    return Rows(m);
}

static inline Matrix Rotate(u128 rotation)
{
    Matrix m;
    return *func_00359E74(&m, rotation);
}

static inline Matrix Scale(f32 s)
{
    Matrix m;
    Matrix *result = func_004585E0(&m, func_0044BD3C(s, s, s, 0.0f));
    /* matching device: an empty statement that emits nothing; it decides which value gets the last saved register */
    asm("" : "+r"(result));
    return *result;
}

template <class A> static inline Matrix operator*(const A &a, const Matrix &b)
{
    Matrix r;
    func_00441F70(&r, &a, &b);
    return r;
}

static inline void *findModelSet()
{
    return func_0028197C(func_00281870(), Name(D_006E9C50));
}

/* matching device: (u128 &) reads or writes a vector as a quadword, which keeps the order of the loads and stores. */
void GrenadeEntity_construct(GrenadeEntity *self, s32 id, const char *name, u128 start, u128 target)
{
    Entity_construct_base(self, D_006E9C88, 0x110, id, 7);
    *(void ***)self = GrenadeEntity_vtable;
    self->link.shot = 0;
    self->link.params = 0;
    self->link.event = 0;
    self->link.target = 0;
    self->link.listener = 0;
    s64 serial = D_006A2F28++;
    ((Effect *)self->trail)->index = -1;
    ((Effect *)self->trail)->id = -1;
    self->serial = serial;

    s32 table = func_00246F88(D_006E9C90, func_001D5518());
    GrenadeEntityParams *entry = func_001D54D4(table, Name(name));
    (u128 &)self->position = start;
    self->params = entry;
    self->ownParams = 0;
    (u128 &)self->location = start;
    (u128 &)self->previous = start;
    (u128 &)self->goal = target;

    f32 height = self->params->arcHeight;
    f32 duration = self->params->arcTime;
    v4sf delta = difference((v4sf)target, (v4sf)start);
    f32 speed = (height + height) / duration;
    f32 gravity = height * -2.0f / (duration * duration);
    self->acceleration = scaled(unitY(), gravity);
    f32 y = getY(difference128((v4sf)target, (v4sf)start));
    f32 time = duration + __builtin_sqrtf(((speed * speed) / (gravity * gravity) + (y + y) / gravity) >? 0.0f);
    u128 velocity = setY(scaled(delta, 1.0f / time), speed);
    self->velocity = (simd::Vector)velocity;

    u128 up = Vector(0.0f, 1.0f, 0.0f, 0.0f);
    v4sf side = cross((v4sf)velocity, (v4sf)up);
    f32 angle = func_0036F548(D_00698E48, 0.05f, 0.2f);
    self->rotation = (simd::Vector)Vector(0.0f, 0.0f, 0.0f, 1.0f);
    (u128 &)self->turn = setW(normalize(side), angle);
    self->timeLeft = self->params->lifetime;
    self->model = (void *)func_0027F8CC(findModelSet(), Name(self->params->model),
                                Translate((u128)self->location) * Rotate((u128)self->rotation)
                                    * Scale(self->params->scale), 0);
    if (!motionIs(self->params, Name()))
        func_0023F6C4(func_0023F4A0(), (const Name &)self->params->motion, (s32)self->model);
    self->stopped = false;
    Name effectName = (const Name &)self->params->trailEffect;
    Effect effect;
    func_00238C80(&effect, (u128)self->location, &effectName, up, 1.0f);
    *(Effect *)self->trail = effect;
}
