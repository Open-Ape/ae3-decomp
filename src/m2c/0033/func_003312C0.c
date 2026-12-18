#include "common.h"

typedef struct { u128 lo, hi; } Name;
typedef struct {
    u8 pad[0x38];
    s32 *slots;
} Obj;

s32 *func_00271710(void);
s32 func_00323908(s32, s32);
/* matching device: the caller loads the slot table into a0 for this getter. */
int func_0032392C(s32 *);
s32 func_00330C60(void *, u8);
void func_00331540(void *, u32);
s32 func_0033159C(void *, s32);
void *func_00333760(void *, s32);
void func_00343DD8(void *);
s32 func_003447D4(s32);
_Bool func_00350A30(s32, u8);
Name *func_003714A0(Name *, s32 *, void *);

static inline s32 nonzero(u128 value)
{
    s32 result;
    /* matching device: reduce the packed word comparison to a nonzero flag. */
    typedef int Words __attribute__((vector_size(16)));
    Words equal = __builtin_mips5900_pceqw((Words)value, (Words)(u128)0);
    __asm__("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltu %0,$0,%0"
            : "=r"(result) : "r"(equal));
    return result;
}

void func_003312C0(Obj *self)
{
    Name key, value;
    s32 i;

    for (i = 0; i < 2; ++i) {
        s32 *table = func_00271710();
        s32 slot = func_003447D4(i);
        /* matching device: save the slot before preparing the key argument. */
        __asm__("" : "+r"(table) : "r"(slot));
        /* matching device: preserve the second scheduling boundary before the key call. */
        __asm__("" : "+r"(table) : "r"(slot));
        func_00333760(&key, i);
        func_003714A0(&value, table, &key);
        if (nonzero(value.lo))
            func_0033159C(self->slots, slot);
    }
    func_00343DD8((void *)self->slots[1]);
    func_00330C60(self->slots, 0);
    func_00331540(self->slots, func_00323908((s32)self->slots, func_0032392C(self->slots)));
    func_00350A30(-1, 0);
}
