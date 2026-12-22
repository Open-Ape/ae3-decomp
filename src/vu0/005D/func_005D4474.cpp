/* Moves a wrapping two-axis offset, and for one named owner pauses it at each quarter step.
 * Built with -mvu0-use-vf1-vf31 for the vector addition. */
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));

/* A 32-byte packed name, compared one quadword at a time. */
struct Name { s128 q[2]; };

static inline s32 Same(s128 a, s128 b)
{
    u64 mask = ~(u64)m2c_ee_ppach(0, m2c_ee_pceqw(a, b));
    s32 r;
    /* matching device: reduce the packed comparison to one flag. */
    __asm__("sltiu %0,%1,1" : "=r"(r) : "r"(mask));
    return r;
}

/* Copies the constant to the stack and compares its low half with the key. */
static inline s32 MatchLow(s128 key, Name &copy, s128 low, s128 &high)
{
    s128 equal = m2c_ee_pceqw(key, low);
    s128 packed;
    /* matching device: pack the comparison ahead of the first store. */
    __asm__("ppach %0,$0,%1" : "=r"(packed) : "r"(equal));
    copy.q[0] = low;
    s32 first;
    /* matching device: reduce the comparison to one flag once the low half is stored. */
    __asm__("nor %0,$0,%1\n\tsltiu %0,%0,1" : "=r"(first) : "r"((u64)packed), "m"(copy.q[0]));
    /* matching device: keep the last write in the branch delay slot. */
    __asm__("" : "+r"(high) : "r"(first));
    copy.q[1] = high;
    return first;
}

struct Vec4;
extern "C" u128 func_0044BD80(u128, s32, f32);

/* The pointer never changes, so each lane reference keeps its own stack slot. */
struct ElemRef {
    Vec4 *const p;
    s32 i;
    ElemRef(Vec4 *p_, s32 i_) : p(p_), i(i_) {}
    operator f32() const;
    void operator=(f32 f) const;
};

struct Vec4 {
    u128 q;
    ElemRef operator[](s32 i) { return ElemRef(this, i); }
};

inline ElemRef::operator f32() const
{
    u128 q = p->q;
    u128 t;
    /* matching device: select a lane with the EE shift register. */
    __asm__("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(i * 4), "r"(q));
    f32 f;
    /* matching device: read the low word of the selected lane. */
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(t));
    return f;
}

inline void ElemRef::operator=(f32 f) const { p->q = func_0044BD80(p->q, i, f); }

/* A name copy that lives only during one comparison. */
struct Temp : Name { Temp() {} };
/* Layout inferred from the field accesses. Names are guesses. */
struct Object {
    u8 pad[0xA0];
    Name key;
    Vec4 offset, speed;
    f32 delay;

    bool IsKey(const Name &slot, const Name &k) const
    {
        /* matching device: hold the low half in t5 during the comparison. */
        register s128 low asm("t5") = k.q[0];
        s128 high = k.q[1];
        return MatchLow(key.q[0], const_cast<Name &>(slot), low, high) && Same(key.q[1], high);
    }
};

extern "C" {
extern const Name D_00717DB0;
void func_005D4474(Object *self);
}

void func_005D4474(Object *self)
{
    if (self->delay > 0.0f) {
        self->delay -= 1.0f;
        return;
    }
    self->delay = 0.0f;
    Vec4 &v = self->offset;
    Vec step = (Vec)self->speed.q;
    v.q = (u128)__builtin_mips5900_vadd(15, (Vec)v.q, step, step);
    if (v[0] >= 1.0f)
        v[0] = v[0] - 1.0f;
    if (v[1] >= 1.0f)
        v[1] = v[1] - 1.0f;
    if (v[0] <= -1.0f)
        v[0] = v[0] + 1.0f;
    if (v[1] <= -1.0f)
        v[1] = v[1] + 1.0f;
    if (self->IsKey(Temp(), D_00717DB0)) {
        if (v[1] == 0.0f || v[1] == 0.25f || v[1] == 0.5f || v[1] == 0.75f)
            self->delay = 1800.0f;
    }
}
