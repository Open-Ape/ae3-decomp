#include "common.h"
#include "m2c_ee_packed.h"

/* matching device: -mvu0-use-vf1-vf31 and vf0 for reciprocal square roots. */
typedef float Vec __attribute__((vector_size(16)));
register Vec unit asm("vf0");

/* Inferred from motion, query result strides, effect keys and hit callbacks. */
struct Name { s128 lo, hi; };
struct Matrix { Vec x, y, z, pos; };
struct Ray { Vec point, normal; u8 pad[12]; u8 hit; };
struct Message {
    Vec direction;
    s128 position;
    f32 strength;
    s128 key;
    s64 serial;
};
struct Obj;
struct VTable {
    u8 pad[12];
    s32 (*lookup)(Obj *, s128, Matrix *);
    u8 gap[8];
    s32 (*notify)(Obj *, Obj *, s32, Message *);
};
struct Entry { Obj *target; s32 part; };
struct List { Entry *items; s32 count; u8 active; };
struct Handle { u16 id, generation; };
struct Params {
    u8 pad[0x40];
    s128 key;
    u8 pad50[0x30];
    Name effect;
    u8 padA0[0x80];
    Name bounce;
    u8 pad140[0x20];
    Name blast;
    u8 pad180[0x20];
    f32 radius, strength, range;
    u8 pad1AC[0x10];
    f32 damping;
};
struct Obj {
    VTable *vt;
    u8 pad[0x5C];
    union { Vec position; s128 positionQ; };
    union { Vec previous; s128 previousQ; };
    u8 pad80[0x10];
    Vec velocity;
    u8 padA0[8];
    Params *params;
    u8 padAC[4];
    f32 timer;
    u32 flags;
    Obj *owner;
};
struct Candidate { Vec position; s32 priority; };

extern "C" {
extern const s128 D_006FA2A0, D_006FA2B0;
extern s64 D_006A2F28;
extern Candidate D_00693E90;
void func_0028552C(List *, Vec, Obj *, s32, f32);
void func_0028565C(List *, Vec, Vec, Obj *, s32, f32);
void func_0044BE94(List *);
void func_00441F40(Matrix *);
void func_0028FFB0(Ray *, Vec, Vec, f32, Obj *, s32, s32);
f32 func_004748AC(Vec, Vec);
s32 func_0036252C(const Name *, Vec, s32, s32, s32, s32, s32, f32);
void *func_00165494(Handle *, Name *, Vec, s128, Vec);
void func_002BD410(Vec);
void func_0020AF68(Obj *);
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

extern "C" void func_0054673C(Obj *self)
{
    Ray ray;
    List path;
    Matrix m;
    bool isMoving = moving(*(u8 *)&self->flags);
    bool contact = false;
    if (isMoving) {
        /* matching device: keep velocity, position and length in vf1, vf2 and vf3. */
        register Vec vel asm("vf1") = self->velocity;
        register Vec pos asm("vf2") = self->position;
        register Vec sq asm("vf3") = products(vel, vel);
        /* matching device: separate the velocity input from the normalized result. */
        asm("" : "+j"(vel) : "j"(sq));
        f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, sq, 1));
        Vec dir = __builtin_mips5900_vmulf(15, vel, inv, vel);

        /* matching device: reuse vf1 for the low lane of the radius. */
        register Vec bits asm("vf1");
        /* matching device: bind the scalar to X for the broadcast multiply. */
        asm("" : "=j"(bits) : "0"(self->params->radius));
        Vec r = (Vec)bits;
        /* matching device: form the offset in vf1 and the endpoint in vf2. */
        register Vec extent asm("vf1") = __builtin_mips5900_vmulbc(15, dir, r, 1, dir);
        register Vec end asm("vf2") = add(pos, extent);
        /* matching device: keep the direction live through the endpoint add. */
        asm("" : "+j"(end) : "j"(dir));
        func_0028FFB0(&ray, self->previous, end, 0.0f, 0, 3, 0);

        if (ray.hit) {
            Vec surface = point(ray.point);
            Vec old = self->previous;
            /* matching device: use vf3 for the reverse displacement and vf7 for its length. */
            register Vec rev asm("vf3") = sub(old, self->position);
            register Vec sqBack asm("vf7") = products(rev, rev);
            /* matching device: separate the displacement from the normalized result. */
            asm("" : "+j"(rev) : "j"(sqBack));
            f32 invBack = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, sqBack, 1));
            /* matching device: reuse vf7 for the direction and keep velocity in vf6. */
            register Vec back asm("vf7") = __builtin_mips5900_vmulf(15, rev, invBack, rev);
            Vec normal = ray.normal;
            register Vec velocity asm("vf6") = self->velocity;
            Vec up = unitY();
            f32 bounce = 2.0f - self->params->damping;
            /* matching device: reuse the displacement register for the radius. */
            register Vec rad asm("vf3");
            /* matching device: only X is read by the broadcast multiply. */
            asm("" : "=j"(rad) : "0"(self->params->radius));
            Vec offset = __builtin_mips5900_vmulbc(15, back, rad, 1, back);
            Vec next = add(surface, offset);
            f32 speed = low(products(velocity, normal));
            Vec change = scale(scale(normal, speed), bounce);
            Vec reflected = sub(velocity, change);
            self->position = next;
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
                func_0036252C(&self->params->bounce, old, 64, 64, 0, 0, 0, 1.0f);
            }
        }

        func_0028565C(&path, self->previous, self->position, self, 4, self->params->radius);
        /* matching device: load the endpoints into vf3 and vf4 before subtracting into vf2. */
        register Vec current asm("vf3") = self->position;
        register Vec start asm("vf4") = self->previous;
        register Vec delta asm("vf2") = sub(current, start);
        Vec dist2 = products(delta, delta);
        f32 reciprocal = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, dist2, 1));
        Vec axis = scale(delta, reciprocal);
        /* matching device: copy the full displacement to vf3 before scaling in place. */
        register Vec travel asm("vf3") = __builtin_mips5900_vmove(15, delta, delta);
        /* matching device: finish normalization before transferring the distance arguments. */
        asm("" : "+j"(travel) : "j"(axis));
        f32 distance = __builtin_sqrtf(func_004748AC(travel, travel));
        /* matching device: reserve s2 for the index and leave s3 for the axis. */
        for (register s32 i asm("s2") = 0; i < path.count; ++i) {
            Obj *t = path.items[i].target;
            func_00441F40(&m);
            if (t == self->owner)
                continue;
            t->vt->lookup(t, D_006FA2A0, &m);
            s128 prev = self->previousQ;
            Vec rel = sub(m.pos, (Vec)prev);
            f32 fraction = low(products(axis, rel)) / distance;
            if (fraction < 0.0f)
                self->positionQ = prev;
            else if (fraction < 1.0f)
                self->position = add((Vec)prev, scale(scale(axis, fraction), distance));
            contact = true;
            break;
        }
        func_0044BE94(&path);
    }

    self->previous = self->position;
    if (self->timer < 0.0f || contact) {
        Handle handle;
        Name name;
        List nearby;
        s64 serial = D_006A2F28++;
        name = self->params->effect;
        /* matching device: pack the effect scale with a zero W lane. */
        s128 size = m2c_ee_vec4_bits(3.0f, 3.0f, 3.0f, 0.0f);
        func_00165494(&handle, &name, self->previous, size, unitZ());
        func_0036252C(&self->params->blast, self->previous, 64, 64, 0, 0, 0, 1.0f);
        func_002BD410(self->previous);

        func_0028552C(&nearby, self->previous, self, 4, self->params->range);
        for (s32 i = 0; i < nearby.count; ++i) {
            Obj *t = nearby.items[i].target;
            func_00441F40(&m);
            if (t != self) {
                t->vt->lookup(t, D_006FA2B0, &m);
                Message msg;
                Vec d = sub(m.pos, self->previous);
                s32 part = nearby.items[i].part;
                f32 strength = self->params->strength;
                s128 key = self->params->key;
                Vec dir = normalized(d);
                VTable *vt = t->vt;
                msg.position = (s128)self->previous;
                msg.strength = strength;
                msg.key = key;
                msg.direction = dir;
                msg.serial = serial;
                vt->notify(t, self, part, &msg);
            }
        }
        Vec blast = self->previous;
        if (D_00693E90.priority < 9) {
            D_00693E90.position = blast;
            D_00693E90.priority = 9;
        }
        func_0020AF68(self);
        func_0044BE94(&nearby);
    }
}
