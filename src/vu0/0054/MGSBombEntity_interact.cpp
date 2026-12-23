#include "game/entity/MGSBombEntity.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
register Vec unit asm("vf0");

struct Name { f32 v[8]; } __attribute__((aligned(16)));
struct Matrix { Vec x, y, z, pos; };
struct Entry { Entity *target; s32 part; };
struct List { Entry *items; s32 count; u8 active; };
struct Handle { u16 id, generation; };
struct Candidate { Vec position; s32 priority; };

extern "C" {
extern const s128 D_006F9930;
extern s64 D_006A2F28;
extern Candidate D_00693E90;
void func_0028552C(List *, Vec, f32, Entity *, s32);
void func_0044BE94(List *);
void func_00441F40(Matrix *);
/* matching device: the point is a vector and the two flags are full words; the definition reads the same registers as a quadword and bytes. */
s32 func_0036252C(const Name *, Vec, s32, s32, s32, s32, s32, f32);
/* matching device: the two points are passed as vectors; the definition reads the same registers as integer quadwords. */
void *func_00165494(Handle *, Name *, Vec, s128, Vec);
/* matching device: the point is passed as a vector; the definition reads the same register as an integer quadword. */
void func_002BD410(Vec);
void Entity_kill(Entity *);
void MGSBombEntity_interact(MGSBombEntity *self);
}

static inline Vec sub(Vec a, Vec b) { return __builtin_mips5900_vsub(15, a, b, a); }
static inline Vec scale(Vec a, f32 f) { return __builtin_mips5900_vmulf(15, a, f, a); }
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
static inline Vec unitZ()
{
    Vec v;
    v = __builtin_mips5900_vsub(11, unit, unit, v);
    return __builtin_mips5900_vaddbc(4, unit, unit, 8, v);
}

void MGSBombEntity_interact(MGSBombEntity *self)
{
    if (self->timer < 0.0f) {
        Handle handle;
        Name name;
        List nearby;
        Matrix m;
        s64 serial = D_006A2F28++;
        name = *(Name *)&self->record->explosionEffect;
        /* matching device: pack the effect scale with a zero W lane. */
        s128 size = m2c_ee_vec4_bits(3.0f, 3.0f, 3.0f, 0.0f);
        /* matching device: the position is read as an integer quadword for this
         * call, which lets the load move above the copy of the effect name. */
        func_00165494(&handle, &name, (Vec)*(s128 *)&self->place, size, unitZ());
        func_0036252C((Name *)&self->record->explosionSound, self->place, 64, 64, 0, 0, 0, 1.0f);
        func_002BD410(self->place);
        func_0028552C(&nearby, self->place, self->record->explosionRadius, self, 4);
        for (s32 i = 0; i < nearby.count; ++i) {
            Entity *t = nearby.items[i].target;
            func_00441F40(&m);
            if (t != self) {
                t->getMatrix(D_006F9930, &m);
                Hit msg;
                Vec d = sub(m.pos, self->place);
                s32 part = nearby.items[i].part;
                f32 strength = self->record->power;
                s128 key = self->record->damageKind;
                Vec dir = normalized(d);
                *(s128 *)&msg.position = (s128)self->place;
                msg.power = strength;
                msg.kind = key;
                *(s128 *)&msg.direction = (s128)dir;
                msg.serial = serial;
                t->onHit(self, part, &msg);
            }
        }
        Entity_kill(self);
        Vec blast = self->place;
        if (D_00693E90.priority < 9) {
            D_00693E90.position = blast;
            D_00693E90.priority = 9;
        }
        func_0044BE94(&nearby);
    }
}
