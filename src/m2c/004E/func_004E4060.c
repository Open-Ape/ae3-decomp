#include "common.h"
#include "m2c_ee_packed.h"

/* Inferred from the 32-byte key stride and the vector arguments passed to each entry. */
typedef struct Table Table;
typedef struct { u128 a, b; } Key;
typedef struct { void *vt; Table **table; s32 context; } Object;
typedef struct {
    s128 name, pad, first, third, second;
    s32 field50, count, field58;
    const Key *keys;
} Entry;

void *_Znwj(u32);
void func_0021F604(void *, s32);
void func_0021F6D4(s32, s128, s128, s128);
void func_0036D610(Table **, const Key *, s32);
s32 func_0036D6F4(Table **, const Key *);
extern s128 D_006E3F10;

static inline s128 zero_bytes(s128 v)
{
    s128 result;
    /* matching device: compare byte lanes with the architectural zero register. */
    asm("pceqb %0,%1,$0" : "=r"(result) : "r"(v));
    return result;
}

static inline int equals(s128 value, s128 mask)
{
    /* matching device: reduce the four comparison lanes in the mask register. */
    register int same asm("t7");
    asm("pceqw %0,%1,%2\n\tppach %0,$0,%0\n\tnot %0,%0\n\tsltiu %0,%0,1"
        : "=r"(same) : "r"(value), "r"(mask));
    return same;
}

void func_004E4060(Object *self, Entry *entry)
{
    /* matching device: retain the key in t7 through both byte comparisons. */
    register s128 key asm("t7") = D_006E3F10;
    s128 input = entry->name;
    s128 mask = zero_bytes(zero_bytes(key));
    /* matching device: keep the input separate from the mask. */
    asm("" : "+r"(input));
    if (equals((s128)__builtin_mips5900_pand((m2c_ee_v2di)input, (m2c_ee_v2di)mask), key)
        && entry->count > 0) {
        s32 i = 0;
        /* matching device: save the entry pointer before initializing the index. */
        while (0) {}
        do {
            s32 index = i++;
            s32 value = func_0036D6F4(self->table, &entry->keys[index]);
            if (!value) {
                void *item = _Znwj(8);
                func_0021F604(item, self->context);
                value = (s32)item;
                func_0036D610(self->table, &entry->keys[index], value);
            }
            s128 third = entry->third;
            s128 second = entry->second;
            s128 first = entry->first;
            func_0021F6D4(value, first, second, third);
        } while (i < entry->count);
    }
}
