#include "game/entity/MGSPlayerEntity.h"
#include "m2c_ee_packed.h"

/* matching device: the returned matrix is built in its place; an assignment would copy it there. */
inline void *operator new(__SIZE_TYPE__, void *p) throw() { return p; }

/* matching device: -mvu0-use-vf1-vf31 and vf0 for the transformed origin. */
typedef float Vec __attribute__((vector_size(16)));
register Vec unit asm("vf0");

typedef simd::Octaword Name;
struct Matrix { Vec x, y, z, pos; };
struct Ray { u8 pad[0x2C]; u8 hit; };
struct Entry { Entity *target; s32 part; };
struct List { Entry *items; s32 count; u8 active; };

extern "C" {
extern const Name D_00700B00, D_00700B20, D_00700B40;
extern const s128 D_00700B60, D_00700B70;
void MGSPlayerBody_findAimPoint(void *, MGSPlayerBody *);
void MGSPlayerBody_collectItems(MGSPlayerBody *);
Matrix Puppet_markMatrixByName(MGSPlayerBody *, const Name &);
void FoundObjects_constructInSphere(List *, Vec, f32, MGSPlayerEntity *, s32);
void FoundObjects_constructInCapsule(List *, Vec, Vec, f32, MGSPlayerEntity *, s32);
void EntityHitList_destruct(List *);
void Matrix_construct(Matrix *);
void LineHit_constructAnyRadius(Ray *, Vec, Vec, Entity *, f32, s32, s32);
}

static inline Vec origin(const Matrix &m)
{
    Vec a = __builtin_mips5900_vmulbc(15, m.x, unit, 1, m.x);
    a = __builtin_mips5900_vmaddbc(15, a, m.y, unit, 2, m.y);
    a = __builtin_mips5900_vmaddbc(15, a, m.z, unit, 4, m.z);
    return __builtin_mips5900_vmaddbc(15, a, m.pos, unit, 8, m.pos);
}

static inline f32 getW(s128 v)
{
    s128 lane = m2c_ee_prot3w(m2c_ee_pcpyud(v, 0));
    f32 w;
    /* matching device: extract the rotated low word without conversion. */
    asm("sll %0,%1,0" : "=r"(w) : "r"(lane));
    return w;
}

static inline Vec point(s128 v)
{
    /* matching device: set W while preserving the position lanes. */
    s128 t = m2c_ee_ppacw_bits(1.0f, v);
    return (Vec)m2c_ee_pcpyld(m2c_ee_prot3w(t), v);
}

static inline bool findMatrix(Entity *object, u128 point, Matrix *out) { return object->getMatrix(point, out); }

struct Contact {
    Matrix other;
    Ray ray;
    Hit msg;

    void notifyTarget(MGSPlayerEntity *self, MGSPlayerBody *body, List &hits, const Matrix &m,
                      Vec start, f32 strength, const s128 &lookupKey, s32 i)
    {
        Entity *t = hits.items[i].target;
        Matrix_construct(&other);
        if (!findMatrix(t, lookupKey, &other))
            other.pos = t->position;
        LineHit_constructAnyRadius(&ray, m.pos, other.pos, t, 0.0f, 0, 0);
        if (!ray.hit) {
            msg.direction = body->direction;
            msg.position = (s128)start;
            msg.power = strength;
            msg.kind = 0;
            msg.serial = body->attackSerial;
            s32 part = hits.items[i].part;
            t->onHit(self, part, &msg);
        }
    }
};

extern "C" void MGSPlayerEntity_interact(MGSPlayerEntity *self)
{
    MGSPlayerBody *body = &self->body;
    MGSPlayerBody_findAimPoint((u8 *)&body->aim, body);
    Matrix m;
    Name key;
    if (self->body.mode != 15 && !self->body.dead) {
        key = D_00700B00;
        new (&m) Matrix(Puppet_markMatrixByName(body, key));
        Vec temp = origin(m);
        /* matching device: reuse the key address register for the low half. */
        register s128 lo asm("t7") = D_00700B20.lo;
        s128 hi = D_00700B20.hi;
        /* matching device: prepare the model argument between the key loads and stores. */
        MGSPlayerBody *arg;
        asm("move %0,%[model]" : "=r"(arg), "+r"(lo), "+r"(hi) : [model] "r"(body));
        key.lo = lo;
        key.hi = hi;
        /* matching device: keep the first origin in vf2 until both halves are stored. */
        asm("" : "+m"(key) : "j"(temp) : "vf1");
        /* matching device: reuse the previous key pointer register across the lookup. */
        register Vec first asm("s0") = temp;
        new (&m) Matrix(Puppet_markMatrixByName(arg, key));
        Vec second = origin(m);
        Vec sum = __builtin_mips5900_vadd(15, second, first, second);
        Vec mid = __builtin_mips5900_vmulf(15, sum, 0.5f, sum);
        List nearby;
        FoundObjects_constructInSphere(&nearby, mid, 10.0f, self, 1);
        for (s32 i = 0; i < nearby.count; ++i) {
            Entity *t = nearby.items[i].target;
            t->onTouch(self, 0, nearby.items[i].part, *(u128 *)&mid);
        }
        EntityHitList_destruct(&nearby);
    }
    MGSPlayerBody_collectItems(body);
    if (body->flags & 0x400) {
        key = D_00700B40;
        new (&m) Matrix(Puppet_markMatrixByName(body, key));
        List hits;
        Contact contact;
        List swept;
        if (body->flags & 0x20000) {
            Vec start = point(body->attackStart);
            f32 radius = getW(body->attackStart);
            f32 strength = getW(body->attackEnd);
            FoundObjects_constructInSphere(&hits, start, radius, self, 4);
            for (s32 i = 0; i < hits.count; ++i) {
                contact.notifyTarget(self, body, hits, m, start, strength, D_00700B60, i);
            }
            EntityHitList_destruct(&hits);
        } else if (!body->weapon) {
            Vec end = point(body->attackEnd);
            Vec start = point(body->attackStart);
            f32 strength = getW(body->attackEnd);
            f32 radius = getW(body->attackStart);
            FoundObjects_constructInCapsule(&swept, start, end, radius, self, 4);
            for (s32 i = 0; i < swept.count; ++i) {
                contact.notifyTarget(self, body, swept, m, start, strength, D_00700B70, i);
            }
            EntityHitList_destruct(&swept);
        }
    }
}
