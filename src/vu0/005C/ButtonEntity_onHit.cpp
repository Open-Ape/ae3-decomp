/* matching device: -mvu0-use-vf1-vf31 enables the VU0 vector operations. */
#include "m2c_ee_packed.h"
#include "game/entity/ButtonEntity.h"

/* matching device: a hit as it is copied, without vector fields. */
struct HitWords {
    u128 direction, position;
    f32 power;
    u128 kind, serial;
};
struct Name { s128 lo, hi; };
typedef float Vec __attribute__((vector_size(16)));
struct Matrix { Vec row[4]; };

extern "C" {
/* matching device: the matched definition takes the history as an integer address. */
s32 func_0044BE58(ButtonEntityHits *, Hit *);
Entity *getPlayer();
/* matching device: the matched definition returns its output pointer and takes the last argument as a bool. */
void func_0026B5B4(Matrix *, void *, s32);
f32 Timer_get(const f32 *);
void Timer_set(f32 *, f32);
s32 isPlayer(s32);
s32 func_002216C0(Entity *);
/* matching device: the 32-byte name is passed as an explicit return buffer. */
void Octaword_fromText(Name *, const char *);
/* matching device: the matched definition returns a pointer, which is unused here. */
void func_00375E28(void *, const Name *);
const Name *func_003A5AB8();
const Name *func_003A5AC4();
Entity *func_0032D214();
extern s32 D_0064991C;
extern const char D_00716BC0[];
}

static inline s32 equal(s128 a, s128 b)
{
    s128 mask = m2c_ee_pceqw(a, b);
    s32 result;
    /* matching device: reduce four equal words to a single flag. */
    asm("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(result) : "r"(mask));
    return result;
}

static inline bool sameName(const Entity &source, const Name &b)
{
    return equal(source.name.lo, b.lo) && equal(source.name.hi, b.hi);
}

static inline Vec normalized(Vec v)
{
    /* matching device: use the constant W lane of vf0 for the numerator. */
    register Vec zero asm("vf0");
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(zero, 8, d, 1));
    d = __builtin_mips5900_vmulf(15, v, inv, d);
    return d;
}

static inline f32 dot(Vec a, Vec b)
{
    Vec d = __builtin_mips5900_vmul(15, a, b, a);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 result;
    /* matching device: extract the low word of the packed dot product. */
    asm("sll %0,%1,0" : "=r"(result) : "r"(d));
    return result;
}

static inline Vec horizontal(Vec value)
{
    s128 v = (s128)value;
    s128 xy;
    /* matching device: replace Y with the low word of the zero scalar. */
    asm("pextlw %0,%1,%2" : "=r"(xy) : "r"(0.0f), "r"(v));
    return (Vec)m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), xy);
}

static inline Vec transform(const Matrix &m, const s128 &v)
{
    Vec a = __builtin_mips5900_vmulbc(15, m.row[0], (Vec)v, 1, m.row[0]);
    a = __builtin_mips5900_vmaddbc(15, a, m.row[1], (Vec)v, 2, a);
    a = __builtin_mips5900_vmaddbc(15, a, m.row[2], (Vec)v, 4, a);
    return __builtin_mips5900_vmaddbc(15, a, m.row[3], (Vec)v, 8, a);
}

static inline bool locked(ButtonEntity *self)
{
    if (self->settings.once == 1 && self->settings.on == 1)
        return true;
    return false;
}

static inline s32 mode(ButtonEntity *self)
{
    return self->settings.lever ? 1 : self->settings.playerOnly ? 2 : 0;
}

extern "C" s32 ButtonEntity_onHit(ButtonEntity *self, Entity *from, s32 part, Hit *hit)
{
    /* matching device: the hit is allocated s2 before the source. */
    register Entity *source asm("s3") = from;

    ButtonEntityHits *ring = &self->hits;
    if (!func_0044BE58(ring, hit))
        return 0;
    s32 index = self->hits.next;
    s32 slot = ring->next;
    self->hits.next = index == 7 ? 0 : index + 1;
    (HitWords &)ring->entries[slot] = (const HitWords &)*hit;
    if (self->settings.playerOnly && source != getPlayer())
        return 0;
    if (self->blocked)
        return 2;
    if (locked(self))
        return 0;

    Matrix matrix;
    Name event;
    f32 reset;
    Name *sent;
    if (mode(self) != 1) {
        func_0026B5B4(&matrix, self->model, 0);
        /* matching device: pack the offset from scalar float bits. */
        s128 offset = m2c_ee_vec4_bits(0.0f, 0.0f, 10.0f, 1.0f);
        Vec point = transform(matrix, offset);
        Vec pos = self->position;
        Vec forward = normalized(horizontal(__builtin_mips5900_vsub(15, point, pos, point)));
        Vec toward = normalized(__builtin_mips5900_vsub(15, source->position, pos, source->position));
        if (dot(forward, toward) < 0.0f)
            return 0;
        if (dot(forward, (Vec)hit->direction) > 0.0f)
            return 0;
    }
    if (Timer_get(&self->hitTime) > 0.5f) {
        Timer_set(&reset, 0.0f);
        self->hitTime = reset;
        if (self->settings.playerOnly) {
            if (isPlayer((s32)source)) {
                if (D_0064991C != 5)
                    return 0;
                /* matching device: the event address is formed before the damage test on this path. */
                sent = &event;
                if (!(hit->power >= 0.0f))
                    return 0;
                goto send;
            } else {
                return 0;
            }
        } else if (self->settings.namedOnly) {
            if (!sameName(*source, *func_003A5AB8()) && !sameName(*source, *func_003A5AC4()))
                return 2;
        } else {
            if (func_002216C0(source))
                goto accepted;
            if (!isPlayer((s32)source) && source != func_0032D214())
                return 0;
        }
        sent = &event;
    send:
        Octaword_fromText(sent, D_00716BC0);
        func_00375E28(self->events, sent);
    accepted:
        self->hit = 1;
        self->pending = 0;
        self->side = self->side != 1;
        return 1;
    }
    if (!self->pending) {
        self->pending = 1;
        return 2;
    }
    return 0;
}
