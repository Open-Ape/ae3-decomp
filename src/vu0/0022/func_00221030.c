#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef struct { s32 pad, handle; u8 rest[0x30]; } Entry;
typedef struct { u8 pad[0xC]; s32 count; Entry *entries; } Table;

s128 func_0021B468(s32);

static inline f32 Length(v4sf d)
{
    f32 x, r;
    d = __builtin_mips5900_vmul(15, d, d, d);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    /* matching device: extract the low word of the squared length. */
    __asm__("sll %0,%1,0" : "=r"(x) : "r"(d));
    /* matching device: preserve the two delay slots before the EE square root. */
    __asm__("nop\n\tnop\n\tsqrt.s %0,%1" : "=f"(r) : "f"(x));
    return r;
}

static inline f32 Negate(f32 value) { return -value; }

s32 func_00221030(Table *table, s128 point)
{
    int i, index = -1;
    f32 best = Negate(3.4028235e38f);
    for (i = 0; i < table->count; i++) {
        v4sf p = (v4sf)func_0021B468(table->entries[i].handle);
        v4sf d = __builtin_mips5900_vsub(15, (v4sf)point, p, p);
        f32 value = Length(d);
        if (value > best) {
            best = value;
            index = i;
        }
    }
    return index;
}
