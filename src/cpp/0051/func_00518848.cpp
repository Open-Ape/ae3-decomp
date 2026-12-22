#include "common.h"
#include "m2c_ee_packed.h"

// Sets up the player's status counters for the gadget called `name`. Field names are guesses.

struct Name { s128 lo, hi; };

struct Status {
    u8 unk0[0xC];
    s32 capacity;
    f32 unk10;
    s32 unk14, unk18;
    s32 levels[8];
    u8 unk3C[0x6C - 0x3C];
    s32 unk6C, unk70, unk74, unk78, unk7C;
};

extern "C" {
extern const Name D_006ED600;  // "tg_"
extern const Name D_006ED620;  // "tb_kni"
void func_0026FAE8(Status *self, s32 slot, s32 value);
s32 func_00290B1C(void *item);
s32 func_00290BC0(void *item);
void *func_00290F68(const Name *name);
s32 func_0044BDD8(s128 value, s128 pattern);
void func_00518848(Status *self, const Name *name);
}

static inline s32 Equal(s128 a, s128 b)
{
    s128 mask = m2c_ee_ppach(0, m2c_ee_pceqw(a, b));
    s32 result;
    /* matching device: reduce the packed equality lanes to one flag */
    asm("nor %0,$0,%1\n\tsltiu %0,%0,1" : "=r"(result) : "r"(mask));
    return result;
}

static inline s128 ZeroBytes(s128 value)
{
    s128 mask;
    /* matching device: compare each byte with the zero register */
    asm("pceqb %0,%1,$0" : "=r"(mask) : "r"(value));
    return mask;
}

// Compares only the bytes that are set in the pattern.
static inline s32 MatchesLow(s128 value, s128 pattern)
{
    s128 kept = (s128)__builtin_mips5900_pand((m2c_ee_v2di)value, (m2c_ee_v2di)ZeroBytes(ZeroBytes(pattern)));
    s128 mask;
    s32 result;
    /* matching device: as asm, the comparison leaves room for the two stores of the pattern copy */
    asm("pceqw %0,%1,%2" : "=r"(mask) : "r"(kept), "r"(pattern));
    /* matching device: reduce the packed equality lanes to one flag */
    asm("ppach %0,$0,%1\n\tnot %0,%0\n\tsltiu %0,%0,1" : "=r"(result) : "r"(mask));
    return result;
}
static inline bool Matches(const Name &name, const Name &pattern)
{
    return MatchesLow(name.lo, pattern.lo) && func_0044BDD8(name.hi, pattern.hi);
}

// Copies the key while comparing it; the copy itself is not read again.
static inline bool EqualsCopy(const Name &name, const Name &key, Name &copy)
{
    s128 lo = key.lo, hi = key.hi;
    /* matching device: a volatile store waits for the load of the high half */
    *(volatile s128 *)&copy.lo = lo;
    s32 same = Equal(name.lo, lo);
    /* matching device: store the high half after the low one and the test, in the branch delay slot */
    asm("" : "+r"(hi) : "m"(copy.lo), "r"(same));
    copy.hi = hi;
    return same && Equal(name.hi, hi);
}

void func_00518848(Status *self, const Name *name)
{
    void *item = func_00290F68(name);
    Name gadgets = D_006ED600;
    if (Matches(*name, gadgets)) {
        self->unk78 = 0;
        self->unk70 = func_00290B1C(item);
        self->unk74 = 0;
        self->unk6C = 0;
    } else {
        Name knight;
        if (EqualsCopy(*name, D_006ED620, knight)) {
            s32 i = 0;
        /* matching device: a goto loop keeps the index arithmetic and the constant inside the loop */
        next:
            *(s32 *)((u8 *)self + (i << 2) + 0x1C) = 1;  // self->levels[i]
            i++;
            if (i < 8) goto next;
            self->unk14 = 0;
            self->levels[1] = 2;
            self->unk70 = 2;
            self->unk78 = 0;
            self->unk74 = 0;
            self->unk6C = 0;
        } else {
            self->capacity = func_00290BC0(item);
            self->unk10 = 10.0f;
        }
    }
    self->unk7C = 1;
    func_0026FAE8(self, 1, 9);
    func_0026FAE8(self, 2, 9);
}
