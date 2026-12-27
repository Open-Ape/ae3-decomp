#include "game/entity/MGSMMissileEntity.h"
#include "m2c_ee_packed.h"

/* matching device: -mvu0-use-vf1-vf31 enables the vector arithmetic. */
typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0 supplies the constant W lane. */
register Vec unit asm("vf0");

/* Layouts inferred from the uses below and from the matched attack functions. */
typedef simd::Octaword Name;
struct Matrix {
    s128 x, y, z;
    Vec position;
    Matrix() {}
};
extern "C" void EntityHitList_destruct(struct HitList *) throw();
/* matching device: the calls are declared as not throwing; otherwise the hit list gets cleanup code around them. */
struct Target : Entity {
    Target();
    virtual ~Target() throw();
    virtual bool getMatrix(u128 point, Matrix *out) throw();
    virtual s32 onHit(Entity *source, s32 shape, const Hit *hit) throw();
};

struct HitEntry {
    Target *target;
    s32 part;
};

struct HitList {
    HitEntry *data;
    s32 count;
    u8 active;
    ~HitList() { EntityHitList_destruct(this); }
};

struct Ray {
    s128 position, normal;
    u8 pad20[12];
    bool found;
};

extern "C" {
extern s64 D_006A2F28;
extern const s128 D_006FB5E0;
extern const char D_006FB5F0[], D_006FB608[];
Ray LineHit_constructAnyRadius(s128, s128, void *, f32, s32, s32) throw();
void mgsCamera_shake(s128) throw();
/* matching device: the list is returned by value here; the definition takes its address as the first argument. */
HitList FoundObjects_constructInSphere(s128, f32, Entity *, s32) throw();
void Matrix_construct(Matrix *) throw();
void Octaword_fromText(Name *, const char *) throw();
/* matching device: the last vector is passed as floats and the result is unused here; the definition takes integers and returns a pointer. */
void effects_playAlong(MGSMMissileHandle *, const Name *, s128, s128, Vec) throw();
s32 sound_playAt(const Name *, s128, s32, s32, s32, s32, s32, f32) throw();
void Entity_kill(Entity *) throw();
}

static inline Vec sub(Vec a, Vec b) { return __builtin_mips5900_vsub(15, a, b, a); }

static inline Vec normalized(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    v = __builtin_mips5900_vmulf(15, v, inv, v);
    return v;
}

static inline s128 pack(f32 x, f32 y, f32 z, f32 w)
{
    s128 zw, xy;
    /* matching device: the lower pair waits for the upper pair. */
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x), "r"(zw));
    return m2c_ee_ppacw(zw, xy);
}

static inline s64 nextSerial() { return D_006A2F28++; }

static inline Vec axisY()
{
    Vec v;
    v = __builtin_mips5900_vsub(13, unit, unit, v);
    return __builtin_mips5900_vaddbc(2, unit, unit, 8, v);
}

static inline s128 setW(s128 v, f32 w)
{
    return m2c_ee_pcpyld(m2c_ee_prot3w(m2c_ee_ppacw_bits(w, v)), v);
}

static inline bool isDone(const MGSMMissileEntity *self) { return self->flags & 1; }

extern "C" void MGSMMissileEntity_interact(MGSMMissileEntity *self)
{
    Ray ray = LineHit_constructAnyRadius(self->previous, self->current, self->owner, 1.0f, 3, 0);
    if (ray.found) {
        self->current = setW(ray.position, 1.0f);
        self->flags |= 1;
    }
    if (isDone(self)) {
        s64 serial = nextSerial();
        mgsCamera_shake(self->current);
        HitList hits = FoundObjects_constructInSphere(self->current, 20.0f, self, 4);
        Matrix joint;
        Hit message;
        for (s32 i = 0; i < hits.count; i++) {
            Target *target = hits.data[i].target;
            Matrix_construct(&joint);
            if (target != (Target *)self) {
                target->getMatrix(D_006FB5E0, &joint);
                s32 part = hits.data[i].part;
                f32 strength = 20.0f;
                Vec direction = normalized(sub(joint.position, self->current));
                message.direction = (s128)direction;
                message.position = (s128)(Vec &)self->current;
                message.power = strength;
                message.kind = 0;
                message.serial = serial;
                target->onHit(self, part, &message);
            }
        }
        MGSMMissileHandle effect;
        Name name;
        Octaword_fromText(&name, D_006FB5F0);
        effects_playAlong(&effect, &name, self->current, pack(1.0f, 1.0f, 1.0f, 0.0f), axisY());
        Octaword_fromText(&name, D_006FB608);
        sound_playAt(&name, self->current, 64, 64, 0, 0, 0, 1.0f);
        Entity_kill(self);
    }
}
