#include "game/entity/CarEntity.h"
#include "m2c_ee_packed.h"

/* matching device: -mvu0-use-vf1-vf31 enables vector arithmetic. */
typedef float Vec __attribute__((vector_size(16)));
/* matching device: use the VU0 homogeneous origin to form the basis rows. */
register Vec unit asm("vf0");

/* matching device: reuse vf3 for the normalized direction. The scale consumes it before the next call. */
register Vec norm asm("vf3");

static inline s32 equal(s128 a, s128 b)
{
    u64 mask = ~(u64)m2c_ee_ppach(0, m2c_ee_pceqw(a, b));
    s32 result;
    /* matching device: reduce four comparison lanes to one flag. */
    asm("sltiu %0,%1,1" : "=r"(result) : "r"(mask));
    return result;
}

struct Name {
    s128 lo, hi;
    bool matches(const Name &n) const { return equal(lo, n.lo) && equal(hi, n.hi); }
};
struct Matrix { s128 x, y, z, w; };
/* matching device: a hit that is filled in with integer fields; vector fields change the order of the stores. */
struct HitWords {
    s128 direction;
    s128 position;
    f32 power;
    s128 kind;
    s64 serial;
};
struct Slot { void (**vt)(Slot *, s32); };
static inline bool isEmpty(const CarEntity *self)
{
    return equal(self->settings.touchMeaning.lo, 0) && equal(self->settings.touchMeaning.hi, 0);
}
static inline bool matches(const CarEntity *self, const Name &n)
{
    return equal(self->settings.touchMeaning.lo, n.lo) && equal(self->settings.touchMeaning.hi, n.hi);
}
struct Part { virtual void apply(Matrix *, s32); };

#ifdef VERSION_SCPS_15096
enum { NAMES = 9 };
#else
enum { NAMES = 10 };
#endif

struct Work {
    Name names[NAMES];
    Matrix copy, temp;
    HitWords hit;
};

extern "C" {
extern s64 D_006A2F28;
extern s128 D_007170E0;
extern const char D_007170F0[], D_00717100[], D_00717110[], D_00717128[];
extern const char D_00717138[], D_00717148[], D_00717158[], D_00717168[], D_00717178[];
void Octaword_fromText(Name *, const char *);
s32 func_0037A8AC(Entity *);
Vec func_0037A948();
void func_00441F40(Matrix *);
}

static inline Vec normal(Vec d)
{
    /* matching device: keep the squared length in vf3. */
    register Vec m asm("vf3") = __builtin_mips5900_vmul(15, d, d, d);
    m = __builtin_mips5900_vaddbc(11, m, m, 2, m);
    m = __builtin_mips5900_vaddbc(15, m, m, 4, m);
    return __builtin_mips5900_vmulf(15, d,
        __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, m, 1)), d);
}

extern "C" void CarEntity_onTouch(CarEntity *self, Entity *actor)
{
    Work work;
    if (!self->settings.monkeyCar) {
        if (func_0037A8AC(actor)) {
            Slot *trigger = (Slot *)&self->trigger;
            trigger->vt[0](trigger, 1);
            Name *key = (Name *)&self->settings.touchMeaning;
            /* matching device: retain both cleared halves of the temporary name. */
            work.names[0].lo = 0;
            *(volatile s128 *)&work.names[0].hi = 0;
            /* Each miss builds the next name. The last two constructions share a slot. */
#ifdef VERSION_SCPS_15096
            /* This version does not have the name "damage2player.fire". */
            if (!isEmpty(self) &&
                !(Octaword_fromText(&work.names[1], D_00717100), matches(self, work.names[1])) &&
                !(Octaword_fromText(&work.names[2], D_00717128), matches(self, work.names[2])) &&
                !(Octaword_fromText(&work.names[3], D_007170F0), matches(self, work.names[3])) &&
                !(Octaword_fromText(&work.names[4], D_00717138), matches(self, work.names[4])) &&
                !(Octaword_fromText(&work.names[5], D_00717148), matches(self, work.names[5])) &&
                !(Octaword_fromText(&work.names[6], D_00717158), matches(self, work.names[6])) &&
                !(Octaword_fromText(&work.names[7], D_00717168), matches(self, work.names[7])))
                Octaword_fromText(&work.names[NAMES - 1], D_00717178);
#else
            if (!isEmpty(self) &&
                !(Octaword_fromText(&work.names[1], D_00717100), matches(self, work.names[1])) &&
                !(Octaword_fromText(&work.names[2], D_00717110), matches(self, work.names[2])) &&
                !(Octaword_fromText(&work.names[3], D_00717128), matches(self, work.names[3])) &&
                !(Octaword_fromText(&work.names[4], D_007170F0), matches(self, work.names[4])) &&
                !(Octaword_fromText(&work.names[5], D_00717138), matches(self, work.names[5])) &&
                !(Octaword_fromText(&work.names[6], D_00717148), matches(self, work.names[6])) &&
                !(Octaword_fromText(&work.names[7], D_00717158), matches(self, work.names[7])) &&
                !(Octaword_fromText(&work.names[8], D_00717168), key->matches(work.names[8])))
                Octaword_fromText(&work.names[NAMES - 1], D_00717178);
#endif
            Octaword_fromText(&work.names[NAMES - 1], D_007170F0);
            if (key->matches(work.names[NAMES - 1])) {
                ((Part *)actor->query(D_007170E0))->apply((Matrix *)self->drag, 2);
                func_00441F40(&work.temp);
                s128 w = m2c_ee_pcpyud(0, m2c_ee_prot3w((s128)unit));
                s128 y = m2c_ee_pcpyud(w, 0);
                ((Matrix *)self->drag)->y = y;
                s128 x = m2c_ee_prot3w(y);
                s128 z = m2c_ee_prot3w(x);
                /* matching device: issue the Y store before the two row copies. */
                asm("" : "+r"(z) : : "memory");
                work.temp.y = y;
                ((Matrix *)self->drag)->z = z;
                /* matching device: keep W live until both preceding stores. */
                asm volatile("" : : "r"(w));
                ((Matrix *)self->drag)->x = x;
                ((Matrix *)self->drag)->w = w;
                work.temp.w = w;
                work.temp.x = x;
                work.temp.z = z;
                /* matching device: write the temporary matrix before the copy. */
                asm volatile("" : : "r"(w));
                work.copy.x = x;
                work.copy.y = y;
                work.copy.z = z;
                work.copy.w = w;
            }
        } else if (actor->kind == ENTITY_MONKEY) {
            s64 serial = D_006A2F28++;
            HitWords *msg = &work.hit;
            work.hit.direction = 0;
            work.hit.power = 0;
            work.hit.position = 0;
            work.hit.kind = 0;
            msg->serial = serial;
            actor->onHit(self, 0, (const Hit *)msg);
        }
    } else if (func_0037A8AC(actor)) {
        Vec pos = func_0037A948();
        Vec d = __builtin_mips5900_vsub(15, pos, self->position, pos);
        norm = normal(d);
        Vec direction = __builtin_mips5900_vmulf(15, norm, 2.0f, d);
        s64 serial = D_006A2F28++;
        HitWords *msg = &work.hit;
        work.hit.position = 0;
        work.hit.direction = (s128)direction;
        work.hit.power = 10.0f;
        work.hit.kind = 0;
        msg->serial = serial;
        actor->onHit(self, 0, (const Hit *)msg);
    }
}
