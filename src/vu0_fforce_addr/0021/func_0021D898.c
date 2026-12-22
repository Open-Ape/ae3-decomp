#include "common.h"

/* matching device: use VU0 and -fforce-addr to preserve the indexed entry loads. */
typedef float v4sf __attribute__((vector_size(16)));
/* The table uses a 0x70 stride and a counted list of 16-bit indices. */
typedef struct { u8 pad[0x70]; } Entry;
typedef struct Owner Owner;
typedef struct { Owner *owner; Entry *entries; } Table;

s128 func_0021B468(Entry *);

/* matching device: extract the squared length and issue the EE square root */
static inline f32 Length(v4sf d)
{
    f32 x, r;
    d = __builtin_mips5900_vmul(15, d, d, d);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    __asm__("sll %0,%1,0" : "=r"(x) : "r"(d));
    __asm__("nop\n\tnop\n\tsqrt.s %0,%1" : "=f"(r) : "f"(x));
    return r;
}

/* matching device: extract the squared length and issue the EE square root */
static inline f32 InitialLength(v4sf d)
{
    f32 x;
    /* matching device: preserve the result in f20 across calls */
    register f32 r asm("$f20");
    d = __builtin_mips5900_vmul(15, d, d, d);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    __asm__("sll %0,%1,0" : "=&r"(x) : "r"(d));
    __asm__("nop\n\tnop\n\tsqrt.s %0,%1" : "=&f"(r) : "f"(x));
    return r;
}

typedef struct { u16 count, indices[]; } Selection;
Selection *func_004E3C14();
s32 func_0021B788(Entry *, s128, f32);

Entry *func_0021D898(Table *table, s128 point)
{
    Entry *result = 0;
    f32 best = 3.4028235e38f;
    Selection *selection = func_004E3C14(table->owner, point);
    int i;
    for (i = 0; i < selection->count; i++) {
        if (!(u8)func_0021B788(table->entries + selection->indices[i], point, 0.0f))
            continue;
        if (result) {
            v4sf p = (v4sf)func_0021B468(table->entries + selection->indices[i]);
            f32 len = Length(__builtin_mips5900_vsub(15, p, (v4sf)point, p));
            if (len < best) {
                best = len;
                result = table->entries + selection->indices[i];
            }
        } else {
            v4sf p;
            result = table->entries + selection->indices[i];
            p = (v4sf)func_0021B468(result);
            best = InitialLength(__builtin_mips5900_vsub(15, p, (v4sf)point, p));
        }
    }
    return result;
}
