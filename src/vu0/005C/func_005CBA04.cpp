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
struct Hit {
    s128 direction;
    s128 zero;
    f32 strength;
    s128 kind;
    s64 serial;
};
struct Slot { void (**vt)(Slot *, s32); };
struct Controller {
    u8 pad0[0x30];
    Vec position;
    u8 pad40[0x1C];
    Slot slot;
    u8 pad60[0x148 - 0x60];
    bool active;
    u8 pad149[0x1A0 - 0x149];
    Name key;
    u8 pad1C0[0x250 - 0x1C0];
    Matrix result;

    bool empty() const { return equal(key.lo, 0) && equal(key.hi, 0); }
    bool matches(const Name &n) const { return equal(key.lo, n.lo) && equal(key.hi, n.hi); }
};
struct Part { virtual void apply(Matrix *, s32); };
struct Actor {
    virtual void slot0();
    virtual void slot1();
    virtual Part *find(s128);
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual s32 hit(Controller *, s32, Hit *);
    u8 pad4[0x44];
    s32 type;
};

#ifdef VERSION_SCPS_15096
enum { NAMES = 9 };
#else
enum { NAMES = 10 };
#endif

struct Work {
    Name names[NAMES];
    Matrix copy, temp;
    Hit hit;
};

extern "C" {
extern s64 D_006A2F28;
extern s128 D_007170E0;
extern const char D_007170F0[], D_00717100[], D_00717110[], D_00717128[];
extern const char D_00717138[], D_00717148[], D_00717158[], D_00717168[], D_00717178[];
void func_0035AB88(Name *, const char *);
s32 func_0037A8AC(Actor *);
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

extern "C" void func_005CBA04(Controller *self, Actor *actor)
{
    Work work;
    if (!self->active) {
        if (func_0037A8AC(actor)) {
            self->slot.vt[0](&self->slot, 1);
            Name *key = &self->key;
            /* matching device: retain both cleared halves of the temporary name. */
            work.names[0].lo = 0;
            *(volatile s128 *)&work.names[0].hi = 0;
            /* Each miss builds the next name. The last two constructions share a slot. */
#ifdef VERSION_SCPS_15096
            /* This version does not have the name "damage2player.fire". */
            if (!self->empty() &&
                !(func_0035AB88(&work.names[1], D_00717100), self->matches(work.names[1])) &&
                !(func_0035AB88(&work.names[2], D_00717128), self->matches(work.names[2])) &&
                !(func_0035AB88(&work.names[3], D_007170F0), self->matches(work.names[3])) &&
                !(func_0035AB88(&work.names[4], D_00717138), self->matches(work.names[4])) &&
                !(func_0035AB88(&work.names[5], D_00717148), self->matches(work.names[5])) &&
                !(func_0035AB88(&work.names[6], D_00717158), self->matches(work.names[6])) &&
                !(func_0035AB88(&work.names[7], D_00717168), self->matches(work.names[7])))
                func_0035AB88(&work.names[NAMES - 1], D_00717178);
#else
            if (!self->empty() &&
                !(func_0035AB88(&work.names[1], D_00717100), self->matches(work.names[1])) &&
                !(func_0035AB88(&work.names[2], D_00717110), self->matches(work.names[2])) &&
                !(func_0035AB88(&work.names[3], D_00717128), self->matches(work.names[3])) &&
                !(func_0035AB88(&work.names[4], D_007170F0), self->matches(work.names[4])) &&
                !(func_0035AB88(&work.names[5], D_00717138), self->matches(work.names[5])) &&
                !(func_0035AB88(&work.names[6], D_00717148), self->matches(work.names[6])) &&
                !(func_0035AB88(&work.names[7], D_00717158), self->matches(work.names[7])) &&
                !(func_0035AB88(&work.names[8], D_00717168), key->matches(work.names[8])))
                func_0035AB88(&work.names[NAMES - 1], D_00717178);
#endif
            func_0035AB88(&work.names[NAMES - 1], D_007170F0);
            if (key->matches(work.names[NAMES - 1])) {
                actor->find(D_007170E0)->apply(&self->result, 2);
                func_00441F40(&work.temp);
                s128 w = m2c_ee_pcpyud(0, m2c_ee_prot3w((s128)unit));
                s128 y = m2c_ee_pcpyud(w, 0);
                self->result.y = y;
                s128 x = m2c_ee_prot3w(y);
                s128 z = m2c_ee_prot3w(x);
                /* matching device: issue the Y store before the two row copies. */
                asm("" : "+r"(z) : : "memory");
                work.temp.y = y;
                self->result.z = z;
                /* matching device: keep W live until both preceding stores. */
                asm volatile("" : : "r"(w));
                self->result.x = x;
                self->result.w = w;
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
        } else if (actor->type == 3) {
            s64 serial = D_006A2F28++;
            Hit *msg = &work.hit;
            work.hit.direction = 0;
            work.hit.strength = 0;
            work.hit.zero = 0;
            work.hit.kind = 0;
            msg->serial = serial;
            actor->hit(self, 0, msg);
        }
    } else if (func_0037A8AC(actor)) {
        Vec pos = func_0037A948();
        Vec d = __builtin_mips5900_vsub(15, pos, self->position, pos);
        norm = normal(d);
        Vec direction = __builtin_mips5900_vmulf(15, norm, 2.0f, d);
        s64 serial = D_006A2F28++;
        Hit *msg = &work.hit;
        work.hit.zero = 0;
        work.hit.direction = (s128)direction;
        work.hit.strength = 10.0f;
        work.hit.kind = 0;
        msg->serial = serial;
        actor->hit(self, 0, msg);
    }
}
