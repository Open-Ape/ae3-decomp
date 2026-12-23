/* matching device: --param max-pending-list-length=3 keeps the cap load after ppach. */
#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef short v8hi __attribute__((vector_size(16)));

/* matching device: reduce the packed lane comparison in place. */
static inline s32 Eq128(v4si a, v4si b)
{
    v4si t = __builtin_mips5900_pceqw(a, b);
    v8hi p = __builtin_mips5900_ppach((v8hi)(__int128_t)0, (v8hi)t);
    __int128_t w = (__int128_t)p;
    u64 lo = w;
    s32 r;
    u64 inv = ~lo;
    /* matching device: test the inverted lane mask with sltiu. */
    asm("sltiu %0,%1,1" : "=r"(r) : "r"(inv));
    return r;
}

struct Name {
    v4si a, b;
    /* matching device: preserve the two quadwords in the name return slot. */
    Name(const Name &o) : a(o.a), b(o.b) {}
};

/* Layout inferred from the two name loads and the state and value offsets. */
struct Obj {
    u8 pad[0x10];
    v4si lo, hi;
    /* matching device: short-circuit the high half of the packed comparison. */
    bool IsNamed(const Name &n) const { return Eq128(lo, n.a) && Eq128(hi, n.b); }
};

struct boss_Rock {
    u8 pad[0x4C];
    u32 state;
    u8 gap[0x2E4];
    f32 value;
    /* matching device: use an unsigned comparison for the two active states. */
    bool enabled() const { return state < 2; }
};
extern "C" {
extern const char D_006C2CE8[];
Name Octaword_fromText(const char *) throw();

s32 boss_Rock_onHit(boss_Rock *self, Obj *o)
{
    if (!self->enabled())
        return 0;
    Name n = Octaword_fromText(D_006C2CE8);
    f32 zero = 0.0f;
    f32 cap = 60.0f;
    s32 different = o->IsNamed(n) ^ 1;
    /* matching device: keep the inverted name test separate from the branch. */
    asm("" : "+r"(different));
    if (different)
        return 0;
    f32 sum = self->value + 10.0f;
    f32 value = (sum >? zero) <? cap;
    /* matching device: retain the sum separately through both clamps. */
    asm("" : "+f"(value) : "f"(sum));
    self->value = value;
    return 1;
}
}
