#include "game/entity/MGSMineEntity.h"
#include "m2c_ee_packed.h"

/* matching device: -mvu0-use-vf1-vf31 enables the vector arithmetic. */
typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0 supplies the constant W lane. */
register Vec unit asm("vf0");

/* Layouts inferred from the uses below and from the matched attack functions. */
/* matching device: a name copied as aligned text, which does not conflict with the vector loads. */
struct Name { char text[32]; } __attribute__((aligned(16)));
struct Handle { u16 id, generation; };
struct Matrix {
    s128 x, y, z;
    Vec position;
    Matrix();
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

/* The noise other objects react to, with its priority. */
struct Noise { s128 position; s32 priority; };

extern "C" {
extern s64 D_006A2F28;
extern Noise D_00693E90;
extern const s128 D_006FB720;
extern const char D_006FB730[];
void mgsCamera_shake(s128) throw();
/* matching device: the list is returned by value here; the definition takes its address as the first argument. */
HitList FoundObjects_constructInSphere(s128, f32, Entity *, s32) throw();
void Matrix_construct(Matrix *) throw();
void Octaword_fromText(Name *, const char *) throw();
/* matching device: the last vector is passed as floats and the result is unused here; the definition takes integers and returns a pointer. */
void effects_playAlong(Handle *, const Name *, s128, s128, Vec) throw();
s32 sound_playAt(const Name *, s128, s32, s32, s32, s32, s32, f32) throw();
void Entity_kill(Entity *) throw();
/* matching device: the vector is returned as floats here; the definition returns integers. */
Vec mgsPlayer_getPosition() throw();
f32 Vector_dot(Vec, Vec) throw();
}

inline Matrix::Matrix() { Matrix_construct(this); }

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
    s128 zw = m2c_ee_ppacw_bits(w, z);
    s128 xy = m2c_ee_ppacw_bits(y, x);
    return m2c_ee_ppacw(zw, xy);
}

static inline s64 nextSerial() { return D_006A2F28++; }

static inline Vec axisZ()
{
    Vec v;
    v = __builtin_mips5900_vsub(11, unit, unit, v);
    return __builtin_mips5900_vaddbc(4, unit, unit, 8, v);
}

static inline bool findMatrix(Target *object, u128 point, Matrix *out) { return object->getMatrix(point, out); }

static inline bool has(const MGSMineEntity *self, s32 flag) { return self->flags & flag; }
static inline bool isTriggered(const MGSMineEntity *self) { return has(self, 1); }

static inline void makeNoise(s128 position, s32 priority)
{
    if (D_00693E90.priority < priority) {
        D_00693E90.position = position;
        D_00693E90.priority = priority;
    }
}

extern "C" void MGSMineEntity_interact(MGSMineEntity *self)
{
    if (self->timer < 0.0f) {
        s64 serial = nextSerial();
        Handle effect;
        {
            Name name = *(Name *)&self->record->explosionEffect;
            effects_playAlong(&effect, &name, self->place, pack(3.0f, 3.0f, 3.0f, 0.0f), axisZ());
        }
        sound_playAt((Name *)&self->record->explosionSound, self->place, 64, 64, 0, 0, 0, 1.0f);
        mgsCamera_shake(self->place);
        HitList hits = FoundObjects_constructInSphere(self->place, self->record->explosionRadius, self, 4);
        for (s32 i = 0; i < hits.count; i++) {
            Target *target = hits.data[i].target;
            Matrix joint;
            Hit message;
            if (target != (Target *)self && findMatrix(target, D_006FB720, &joint)) {
                s32 part = hits.data[i].part;
                f32 strength = self->record->power;
                s128 key = self->record->damageKind;
                Vec direction = normalized(sub(joint.position, self->place));
                message.direction = (s128)direction;
                message.position = (s128)(Vec &)self->place;
                message.power = strength;
                message.kind = key;
                message.serial = serial;
                target->onHit(self, part, &message);
            }
        }
        Entity_kill(self);
        makeNoise(self->place, 9);
    } else if (!isTriggered(self)) {
        Vec offset = sub(mgsPlayer_getPosition(), self->place);
        if (!(Vector_dot(offset, offset) > 100.0f)) {
            Name name;
            self->flags |= 1;
            self->timer = -1.0f;
            Octaword_fromText(&name, D_006FB730);
            sound_playAt(&name, self->place, 64, 64, 0, 0, 0, 1.0f);
        }
    }
}
