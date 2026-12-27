/* matching device: enable VU0 vector operations with -mvu0-use-vf1-vf31. */
#include "m2c_ee_packed.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* matching device: vf0 supplies the unit W lane and the rotated basis. */
register v4sf vz asm("vf0");

struct Matrix {
    v4sf r[4];
};

struct Rows {
    v4si x, y, z;
    v4sf w;
};

extern "C" {
void Matrix_construct(void *);
v4sf *Matrix_multiply(void *, const void *, const void *);
Matrix *Matrix_fromQuaternion(Matrix *, v4sf);
}

static inline void Translate(Rows &m, Rows &copy, u128 t)
{
    Matrix_construct(&m);
    v2di z = (v2di)(__int128_t)0;
    v2di r3 = __builtin_mips5900_pcpyud(z, (v2di)__builtin_mips5900_prot3w((v4si)vz));
    v2di r1 = __builtin_mips5900_pcpyud(r3, z);
    v4si r0 = __builtin_mips5900_prot3w((v4si)r1);
    v4si r2 = __builtin_mips5900_prot3w(r0);
    v4sf w;
    /* matching device: transfer vf0 before writing XYZ and W. The two moves define all lanes. */
    __asm__("" : "=j"(w) : "r"((u128)vz));
    w = __builtin_mips5900_vmove(7, (v4sf)t, w);
    w = __builtin_mips5900_vmove(8, vz, w);
    m.w = w;
    m.x = r0;
    m.y = (v4si)r1;
    m.z = r2;
    copy.w = w;
    copy.x = r0;
    copy.y = (v4si)r1;
    copy.z = r2;
}

/* The two position stores and the target lookup suggest these layouts. */
struct Output { u8 pad[0x30]; v4sf eye; s128 center; };
struct Owner {
    u8 pad[0x94];
    f32 forward;
    u8 pad98[8];
    v4sf position;
    u8 padB0[0x7C];
    Output *out;
};
struct Target { u8 pad[0x30]; v4sf position; };
struct VWorking {
    u8 pad[0x14];
    Owner *owner;
    u8 pad18[0x28];
    v4sf previous, eye;
};
struct Name { u128 lo, hi; };
struct EntityState { void *vt; u8 pad[0x3C]; f32 timer; };

extern "C" {
Target *getPlayer();
s128 simd_withW(s128, f32);
s32 RoundCameraEntity_isPlayerInside(Owner *);
EntityState *_Znwj(u32);
void Octaword_fromText(Name *, const char *);
void EntityState_construct_base(EntityState *, const Name &);
void Timer_set(f32 *, f32);
void EntityState_changeTo(VWorking *, EntityState *);
extern const char D_0071C5B8[];
extern u8 RoundCamera_VWaitingForTouchState_vtable[];
}

static inline v4sf flat(v4sf v)
{
    v2di hi = __builtin_mips5900_pcpyud((v2di)v, (v2di)v);
    v2di lo;
    /* matching device: clear the Y lane with a packed word interleave. */
    __asm__("pextlw %0,%1,%2" : "=r"(lo) : "r"(0.0f), "r"(v));
    return (v4sf)__builtin_mips5900_pcpyld(hi, lo);
}

static inline v4sf sub(v4sf a, v4sf b)
{
    return __builtin_mips5900_vsub(15, a, b, a);
}

static inline v4sf add(v4sf a, v4sf b)
{
    return __builtin_mips5900_vadd(15, a, b, a);
}

static inline v4sf scale(v4sf a, f32 k)
{
    return __builtin_mips5900_vmulf(15, a, k, a);
}

static inline f32 getX(v4sf v)
{
    f32 x;
    /* matching device: extract the low word for transfer to the FPU. */
    __asm__("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

static inline v4sf dot(v4sf a, v4sf b)
{
    v4sf v = __builtin_mips5900_vmul(15, a, b, a);
    v = __builtin_mips5900_vaddbc(11, v, v, 2, v);
    return __builtin_mips5900_vaddbc(15, v, v, 4, v);
}

/* matching device: keep the four squared lengths in their respective VU registers. */
#define DEFINE_NORMALIZE(name, reg) \
static inline v4sf name(v4sf v) \
{ \
    register v4sf sum asm(reg) = __builtin_mips5900_vmul(15, v, v, v); \
    sum = __builtin_mips5900_vaddbc(11, sum, sum, 2, sum); \
    sum = __builtin_mips5900_vaddbc(15, sum, sum, 4, sum); \
    return __builtin_mips5900_vmulf(15, v, __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vz, 8, sum, 1)), v); \
}

DEFINE_NORMALIZE(normalizeCurrent, "vf3")
DEFINE_NORMALIZE(normalizeNext, "vf2")
DEFINE_NORMALIZE(normalizeForward, "vf5")
DEFINE_NORMALIZE(normalizeAim, "vf4")
#undef DEFINE_NORMALIZE

static inline s128 adjustHeading(v4sf from, v4sf to)
{
    v4sf a = normalizeCurrent(from);
    v4sf b = normalizeNext(flat(to));
    f32 d = getX(dot(a, b)) + 1.0f;
    v4sf acc = __builtin_mips5900_vopmula(a, b);
    v4sf cross = __builtin_mips5900_vopmsub(acc, b, a);
    f32 len = __builtin_sqrtf(d + d);
    v4sf scaled = scale(cross, 1.0f / len);
    return simd_withW((s128)scaled, len * 0.5f);
}

static inline s128 aimAtTarget(v4sf from, v4sf to)
{
    v4sf a = normalizeForward(from);
    /* matching device: use vf4 for the normalized aim. */
    register v4sf b asm("vf4") = normalizeAim(to);
    f32 d = getX(dot(a, b)) + 1.0f;
    /* matching device: retain both input vectors through the dot product. */
    __asm__("" : "+j"(b) : "j"(from), "j"(to));
    v4sf acc = __builtin_mips5900_vopmula(a, b);
    v4sf cross = __builtin_mips5900_vopmsub(acc, b, a);
    /* matching device: keep the cross product separate from both normalized inputs. */
    __asm__("" : "+j"(cross) : "j"(a), "j"(b));
    f32 len = __builtin_sqrtf(d + d);
    v4sf scaled = scale(cross, 1.0f / len);
    return simd_withW((s128)scaled, len * 0.5f);
}

static inline v4sf transform(const Matrix &m, v4sf p)
{
    v4sf acc = __builtin_mips5900_vmulbc(15, m.r[0], p, 1, m.r[0]);
    acc = __builtin_mips5900_vmaddbc(15, acc, m.r[1], p, 2, m.r[1]);
    acc = __builtin_mips5900_vmaddbc(15, acc, m.r[2], p, 4, m.r[2]);
    return __builtin_mips5900_vmaddbc(15, acc, m.r[3], p, 8, m.r[3]);
}

extern "C" void VWorking_onUpdate(VWorking *self)
{
    v4sf target = getPlayer()->position;
    v4sf delta = sub(flat(target), flat(self->owner->position));
    f32 distance = __builtin_sqrtf(getX(dot(delta, delta)));
    /* matching device: pack coordinates directly from their scalar words. */
    v4sf raw = (v4sf)m2c_ee_vec4_bits(0.0f, 0.0f, self->owner->forward, 1.0f);
    Target *target2 = getPlayer();
    /* matching device: move the forward vector into vf3 before normalization. */
    register v4sf forward asm("vf3") = raw;
    Owner *source = self->owner;
    /* matching device: order the owner load between the forward transfer and its square. */
    __asm__("" : "+r"(source) : "j"(forward));
    v4sf to = sub(target2->position, source->position);
    Matrix pitch;
    /* matching device: reuse each matrix slot for the translation rows. */
    union { Matrix m; Rows rows; } tmp, first;
    s128 q = aimAtTarget(forward, to);
    Matrix_construct(&tmp);
    pitch = *Matrix_fromQuaternion(&tmp.m, (v4sf)q);
    Translate(first.rows, tmp.rows, (u128)self->owner->position);
    Matrix_construct(&first);
    Matrix_multiply(&first, &tmp, &pitch);

    /* matching device: retain the target position in s1 across the vector transfer. */
    register v4sf pos asm("s1") = getPlayer()->position;
    v4sf diff = sub(pos, self->previous);
    /* matching device: scale the target displacement in vf2. */
    register v4sf rawChange asm("vf2") = scale(diff, 40.0f);
    /* matching device: finish scaling before the next target lookup. */
    __asm__("" : "+j"(rawChange));
    v4sf change = rawChange;
    v4sf current = sub(getPlayer()->position, self->owner->position);
    v4sf next = sub(add(getPlayer()->position, change), self->owner->position);
    Matrix yaw, second;
    q = adjustHeading(flat(current), next);
    Matrix_construct(&second);
    yaw = *Matrix_fromQuaternion(&second, (v4sf)q);
    Matrix_construct(&second);
    Matrix_multiply(&second, &first, &yaw);

    Owner *owner = self->owner;
    Output *out = owner->out;
    /* matching device: pack the range and height with unit W lanes. */
    v4sf offset = (v4sf)m2c_ee_vec4_bits(0.0f, 0.0f, distance + 20.0f, 1.0f);
    v4sf height = (v4sf)m2c_ee_vec4_bits(0.0f, 30.0f, 0.0f, 1.0f);
    v4sf goal = add(transform(second, offset), height);
    v4sf eye = self->eye;
    Name name;
    v4sf step = sub(goal, eye);
    /* matching device: retain the local copy of the unscaled displacement. */
    volatile v4sf saved = step;
    self->eye = add(eye, scale(step, 0.1f));
    out->eye = self->eye;
    out->center = (s128)owner->position;
    if (!RoundCameraEntity_isPlayerInside(owner)) {
        EntityState *child = _Znwj(0x50);
        Octaword_fromText(&name, D_0071C5B8);
        EntityState_construct_base(child, name);
        child->vt = RoundCamera_VWaitingForTouchState_vtable;
        Timer_set(&child->timer, 0.0f);
        EntityState_changeTo(self, child);
    } else {
        __builtin_memcpy(&self->previous, &getPlayer()->position, 16);
    }
}
