#include "common.h"

typedef int Words __attribute__((vector_size(16)));

/* Inferred from the two quadword tests and the lookup argument. */
struct Name { Words lo, hi; };
struct Object {
    u8 pad[0x120];
    Name name;
    u8 pad140[0x7EC - 0x140];
    u8 slot[4];
};

/* matching device: reduce a packed word comparison to a single flag. */
static inline s32 IsZero(Words value)
{
    Words mask = __builtin_mips5900_pceqw(value, (Words)(s128)0);
    s32 result;
    asm("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1"
        : "=r"(result) : "r"(mask));
    return result;
}

extern "C" {
void *entities_find_0020B130(Name *);
void *EntityHandle_assign(void *, void *);

void func_0016FBFC(Object *self)
{
    Object *base = self;
    /* matching device: keep the original base for the conditional high load. */
    asm("" : "+r"(base));
    void *slot = self->slot;
    Words low = self->name.lo;
    Words zero = (Words)(s128)0;
    Words mask = __builtin_mips5900_pceqw(low, zero);
    s32 lowEmpty;
    /* matching device: pack the four word comparisons and form the key address
     * only after the reduction. The pointer operand passes through unchanged. */
    asm("ppach %0,$0,%2\n\tnor %0,$0,%0\n\tsltiu %0,%0,1"
        : "=r"(lowEmpty), "+r"(self) : "r"(mask));
    Name *key = &self->name;
    s32 empty = lowEmpty && IsZero(base->name.hi);
    if (!(u8)empty) {
        EntityHandle_assign(slot, entities_find_0020B130(key));
    }
}
}
