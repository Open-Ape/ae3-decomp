#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));

typedef struct {
    f32 time;
    f32 value;
    u8 pad[8];
    v4sf row[3];
} Key;

void func_0025FC98(Key *out, const Key *a, const Key *b, f32 t)
{
    f32 at = a->time;
    f32 d = b->time - at;
    v4sf a0 = a->row[0];
    v4sf b0 = b->row[0];
    f32 av = a->value;
    f32 bv = b->value;
    f32 elapsed = t - at;
    f32 k, ik;
    v4sf kv, ikv;

    out->time = t;
    k = elapsed / d;
    kv = __builtin_mips5900_vmulf(15, b0, k, b0);
    ik = 1.0f - k;
    out->value = av * ik + bv * k;
    ikv = __builtin_mips5900_vmulf(15, a0, ik, a0);
    out->row[0] = __builtin_mips5900_vadd(15, ikv, kv, ikv);
    out->row[1] = __builtin_mips5900_vadd(15, __builtin_mips5900_vmulf(15, a->row[1], ik, a->row[1]),
                                          __builtin_mips5900_vmulf(15, b->row[1], k, b->row[1]), a->row[1]);
    out->row[2] = __builtin_mips5900_vadd(15, __builtin_mips5900_vmulf(15, a->row[2], ik, a->row[2]),
                                          __builtin_mips5900_vmulf(15, b->row[2], k, b->row[2]), a->row[2]);
}
