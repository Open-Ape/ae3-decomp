/* matching device: vectors as a plain vector type (see game/entity.h). */
#define SIMD_VECTOR_AS_FLOATS
#include "game/entity/MGSGrenadeEntity.h"
#include "m2c_ee_packed.h"

/* matching device: -mvu0-use-vf1-vf31 and vf0 for reciprocal square roots. */
typedef float Vec __attribute__((vector_size(16)));
register Vec unit asm("vf0");

typedef simd::Octaword Name;
struct Matrix { Vec x, y, z, pos; };
struct Ray { Vec point, normal; u8 pad[12]; u8 hit; };
struct Entry { Entity *target; s32 part; };
struct List { Entry *items; s32 count; u8 active; };
struct Handle { u16 id, generation; };
struct Candidate { Vec position; s32 priority; };

extern "C" {
extern const s128 D_006FA2A0, D_006FA2B0;
extern s64 D_006A2F28;
extern Candidate D_00693E90;
void FoundObjects_constructInSphere(List *, Vec, f32, Entity *, s32);
void FoundObjects_constructInCapsule(List *, Vec, Vec, f32, Entity *, s32);
void EntityHitList_destruct(List *);
void Matrix_construct(Matrix *);
void LineHit_constructAnyRadius(Ray *, Vec, Vec, f32, Entity *, s32, s32);
f32 Vector_dot(Vec, Vec);
s32 sound_playAt(const Name *, Vec, s32, s32, s32, s32, s32, f32);
void *effects_playAlong(Handle *, Name *, Vec, s128, Vec);
void mgsCamera_shake(Vec);
void Entity_kill(Entity *);
}

static inline Vec add(Vec a, Vec b)
{
    return __builtin_mips5900_vadd(15, a, b, a);
}

static inline Vec sub(Vec a, Vec b)
{
    return __builtin_mips5900_vsub(15, a, b, a);
}

static inline Vec scale(Vec a, f32 f)
{
    return __builtin_mips5900_vmulf(15, a, f, a);
}

static inline Vec products(Vec a, Vec b)
{
    Vec d = __builtin_mips5900_vmul(15, a, b, a);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    return __builtin_mips5900_vaddbc(15, d, d, 4, d);
}

static inline Vec normalized(Vec v)
{
    Vec d = products(v, v);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    return scale(v, inv);
}

static inline f32 low(Vec v)
{
    f32 f;
    /* matching device: read the packed low lane as a float. */
    asm("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}

static inline Vec point(Vec v)
{
    /* matching device: interleave the new W with the original Z. */
    s128 t = m2c_ee_ppacw_bits(1.0f, v);
    return (Vec)m2c_ee_pcpyld(m2c_ee_prot3w(t), (s128)v);
}

static inline Vec unitY()
{
    Vec v;
    /* matching device: the two masked operations define all four lanes. */
    asm("" : "=j"(v));
    v = __builtin_mips5900_vsub(13, unit, unit, v);
    return __builtin_mips5900_vaddbc(2, unit, unit, 8, v);
}

static inline Vec unitZ()
{
    /* The subtract sets XYW. The following add overwrites Z before use. */
    Vec v;
    v = __builtin_mips5900_vsub(11, unit, unit, v);
    return __builtin_mips5900_vaddbc(4, unit, unit, 8, v);
}

static inline bool moving(u8 flags)
{
    s32 active = (flags ^ 1) & 1;
    return active;
}

static inline f32 magnitude(f32 v)
{
    f32 a;
    /* matching device: take the absolute value before loading the speed threshold. */
    asm("abs.s %0,%1" : "=f"(a) : "f"(v));
    return a;
}

static inline bool stopped(f32 slope, Vec velocity, f32 speed)
{
    return slope > 0.5f && magnitude(speed) < 0.7f &&
           low(products(velocity, velocity)) <= 0.36f;
}

extern "C" void MGSGrenadeEntity_interact(MGSGrenadeEntity *self)
{
    Ray ray;
    List path;
    Matrix m;
    bool isMoving = moving(*(u8 *)&self->flags);
    bool contact = false;
    if (isMoving) {
        /* matching device: keep velocity, position and length in vf1, vf2 and vf3. */
        register Vec vel asm("vf1") = self->velocity;
        register Vec pos asm("vf2") = self->next;
        register Vec sq asm("vf3") = products(vel, vel);
        /* matching device: separate the velocity input from the normalized result. */
        asm("" : "+j"(vel) : "j"(sq));
        f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, sq, 1));
        Vec dir = __builtin_mips5900_vmulf(15, vel, inv, vel);

        /* matching device: reuse vf1 for the low lane of the radius. */
        register Vec bits asm("vf1");
        /* matching device: bind the scalar to X for the broadcast multiply. */
        asm("" : "=j"(bits) : "0"(self->record->hitRadius));
        Vec r = (Vec)bits;
        /* matching device: form the offset in vf1 and the endpoint in vf2. */
        register Vec extent asm("vf1") = __builtin_mips5900_vmulbc(15, dir, r, 1, dir);
        register Vec end asm("vf2") = add(pos, extent);
        /* matching device: keep the direction live through the endpoint add. */
        asm("" : "+j"(end) : "j"(dir));
        LineHit_constructAnyRadius(&ray, self->current, end, 0.0f, 0, 3, 0);

        if (ray.hit) {
            Vec surface = point(ray.point);
            Vec old = self->current;
            /* matching device: use vf3 for the reverse displacement and vf7 for its length. */
            register Vec rev asm("vf3") = sub(old, self->next);
            register Vec sqBack asm("vf7") = products(rev, rev);
            /* matching device: separate the displacement from the normalized result. */
            asm("" : "+j"(rev) : "j"(sqBack));
            f32 invBack = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, sqBack, 1));
            /* matching device: reuse vf7 for the direction and keep velocity in vf6. */
            register Vec back asm("vf7") = __builtin_mips5900_vmulf(15, rev, invBack, rev);
            Vec normal = ray.normal;
            register Vec velocity asm("vf6") = self->velocity;
            Vec up = unitY();
            f32 bounce = 2.0f - self->record->damping;
            /* matching device: reuse the displacement register for the radius. */
            register Vec rad asm("vf3");
            /* matching device: only X is read by the broadcast multiply. */
            asm("" : "=j"(rad) : "0"(self->record->hitRadius));
            Vec offset = __builtin_mips5900_vmulbc(15, back, rad, 1, back);
            Vec next = add(surface, offset);
            f32 speed = low(products(velocity, normal));
            Vec change = scale(scale(normal, speed), bounce);
            Vec reflected = sub(velocity, change);
            self->next = next;
            /* matching device: keep the offset direction live through both updates. */
            asm("" : "+j"(next), "+j"(reflected) : "j"(back));
            /* matching device: start the slope product in vf1. */
            register Vec vertical0 asm("vf1") = __builtin_mips5900_vmul(15, normal, up, normal);
            Vec verticalPart1 = __builtin_mips5900_vaddbc(11, vertical0, vertical0, 2, vertical0);
            Vec verticalPart2 = __builtin_mips5900_vaddbc(15, verticalPart1, verticalPart1, 4, verticalPart1);
            f32 slope = low(verticalPart2);
            self->velocity = reflected;
            if (stopped(slope, reflected, speed)) {
                self->velocity = __builtin_mips5900_vmulbc(15, self->velocity, unit, 1, self->velocity);
                self->flags |= 1;
            } else {
                sound_playAt(&self->record->bounceSound, old, 64, 64, 0, 0, 0, 1.0f);
            }
        }

        FoundObjects_constructInCapsule(&path, self->current, self->next, self->record->hitRadius, self, 4);
        /* matching device: load the endpoints into vf3 and vf4 before subtracting into vf2. */
        register Vec current asm("vf3") = self->next;
        register Vec start asm("vf4") = self->current;
        register Vec delta asm("vf2") = sub(current, start);
        Vec dist2 = products(delta, delta);
        f32 reciprocal = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, dist2, 1));
        Vec axis = scale(delta, reciprocal);
        /* matching device: copy the full displacement to vf3 before scaling in place. */
        register Vec travel asm("vf3") = __builtin_mips5900_vmove(15, delta, delta);
        /* matching device: finish normalization before transferring the distance arguments. */
        asm("" : "+j"(travel) : "j"(axis));
        f32 distance = __builtin_sqrtf(Vector_dot(travel, travel));
        /* matching device: reserve s2 for the index and leave s3 for the axis. */
        for (register s32 i asm("s2") = 0; i < path.count; ++i) {
            Entity *t = path.items[i].target;
            Matrix_construct(&m);
            if (t == self->owner)
                continue;
            t->getMatrix(D_006FA2A0, &m);
            s128 prev = (s128)self->current;
            Vec rel = sub(m.pos, (Vec)prev);
            f32 fraction = low(products(axis, rel)) / distance;
            if (fraction < 0.0f)
                *(s128 *)&self->next = prev;
            else if (fraction < 1.0f)
                self->next = add((Vec)prev, scale(scale(axis, fraction), distance));
            contact = true;
            break;
        }
        EntityHitList_destruct(&path);
    }

    self->current = self->next;
    if (self->timer < 0.0f || contact) {
        Handle handle;
        Name name;
        List nearby;
        s64 serial = D_006A2F28++;
        name = self->record->explosionEffect;
        /* matching device: pack the effect scale with a zero W lane. */
        s128 size = m2c_ee_vec4_bits(3.0f, 3.0f, 3.0f, 0.0f);
        effects_playAlong(&handle, &name, self->current, size, unitZ());
        sound_playAt(&self->record->explosionSound, self->current, 64, 64, 0, 0, 0, 1.0f);
        mgsCamera_shake(self->current);

        FoundObjects_constructInSphere(&nearby, self->current, self->record->explosionRadius, self, 4);
        for (s32 i = 0; i < nearby.count; ++i) {
            Entity *t = nearby.items[i].target;
            Matrix_construct(&m);
            if (t != self) {
                t->getMatrix(D_006FA2B0, &m);
                Hit msg;
                Vec d = sub(m.pos, self->current);
                s32 part = nearby.items[i].part;
                f32 strength = self->record->power;
                s128 key = self->record->damageKind;
                Vec dir = normalized(d);
                *(s128 *)&msg.position = (s128)self->current;
                msg.power = strength;
                msg.kind = key;
                *(s128 *)&msg.direction = (s128)dir;
                msg.serial = serial;
                t->onHit(self, part, &msg);
            }
        }
        Vec blast = self->current;
        if (D_00693E90.priority < 9) {
            D_00693E90.position = blast;
            D_00693E90.priority = 9;
        }
        Entity_kill(self);
        EntityHitList_destruct(&nearby);
    }
}
