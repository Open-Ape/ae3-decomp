/* matching device: folder uses -Os -G0 -mvu0-use-vf1-vf31 -fno-optimize-sibling-calls for the retail instruction sequence. */
#include "common.h"
#include "name_compare.h"

typedef float Vec __attribute__((vector_size(16)));

static inline Vec Sub(Vec a, Vec b)
{
    return __builtin_mips5900_vsub(15, a, b, a);
}

static inline Vec Scale(Vec a, f32 b)
{
    return __builtin_mips5900_vmulf(15, a, b, a);
}

static inline Vec Normalize(Vec v)
{
    /* matching device: vf0 holds the constant vector (0, 0, 0, 1). */
    register Vec z asm("vf0");
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(z, 8, d, 1));
    return __builtin_mips5900_vmulf(15, v, inv, v);
}

#define FIELD(type, base, off) (*(type *)((u8 *)(base) + (off)))

int senses_getAlarm(void *);
u8 senses_isSuspicious(void *);
void senses_suspect(void *, s128);

void monkeyBody_noticeHit(u8 *self, const u128 *input)
{
    void *obj = FIELD(void *, self, 0x20);
    if (!senses_getAlarm(obj) && !senses_isSuspicious(obj)) {
        void *body = FIELD(void *, self, 0x14);
        u128 value = *input;
        Vec dir = emptyName(value) ? FIELD(Vec, body, 0x50) : Normalize((Vec)value);
        Vec point = Sub(FIELD(Vec, body, 0x40), Scale(dir, 50.0f));
        senses_suspect(obj, (s128)point);
    }
}
