/* matching device: folder uses -Os -G0 -mvu0-use-vf1-vf31 for the retail instruction sequence. */
#include "common.h"

typedef int Words __attribute__((vector_size(16)));
typedef float Vec __attribute__((vector_size(16)));
typedef long Double __attribute__((mode(V2DI)));

static inline u128 SetY(u128 value, f32 y)
{
    Words low;
    /* matching device: insert the new Y lane while retaining X. */
    __asm__("pextlw %0,%1,%2" : "=r"(low) : "r"(y), "r"(value));
    Double hi = __builtin_mips5900_pcpyud((Double)value, (Double)value);
    return (u128)__builtin_mips5900_pcpyld(hi, (Double)low);
}

static inline Words Pair(f32 x, f32 y)
{
    Words p;
    /* matching device: pack two scalar lanes without a stack conversion. */
    __asm__("ppacw %0,%1,%2" : "=r"(p) : "r"(y), "r"(x));
    return p;
}

static inline u128 Pack(f32 x, f32 y, f32 z, f32 w)
{
    Words zw = Pair(z, w);
    Words xy = Pair(x, y);
    return (u128)__builtin_mips5900_ppacw(zw, xy);
}

static inline Vec Add(Vec a, Vec b)
{
    return __builtin_mips5900_vadd(15, a, b, a);
}

static inline Vec Sub(Vec a, Vec b)
{
    return __builtin_mips5900_vsub(15, a, b, a);
}

static inline Vec Scale(Vec a, f32 b)
{
    return __builtin_mips5900_vmulf(15, a, b, a);
}

static inline Vec Up(void)
{
    /* matching device: vf0 holds the constant vector (0, 0, 0, 1). */
    register Vec z asm("vf0");
    Vec up;
    up = __builtin_mips5900_vsub(13, z, z, up);
    return __builtin_mips5900_vaddbc(2, z, z, 8, up);
}

#define FIELD(type, base, off) (*(type *)((u8 *)(base) + (off)))

typedef struct {
    u128 point;
    u8 pad[16];
    void ***obj;
    u8 pad24[4];
    s32 index;
    u8 hit;
} Trace;

void func_0029023C(Trace *, u128, u128, s32, s32, s32);
void func_00441F40(void *);
extern u128 D_00713110;
void func_003503A0(u8 *, const void *, s32);

void func_0035043C(u8 *self)
{
    Trace trace;
    u128 matrix[4];
    self[0x47F] = 0;
    Vec pos = (Vec)SetY(FIELD(u128, self, 0x20), FIELD(f32, self, 0x5C));
    Vec start = Add(Add(pos, FIELD(Vec, self, 0x770)), Scale(Up(), 5.0f));
    Vec end = Sub(start, Scale(Up(), 10.0f));
    FIELD(u128, self, 0x780) = Pack(0, 0, 0, 0);
    func_0029023C(&trace, (u128)start, (u128)end, 0, 0, 0);
    if (trace.hit && trace.obj) {
        func_00441F40(matrix);
        if (((s32 (*)(void *, u128, u128 *))(*trace.obj)[3])(trace.obj, D_00713110, matrix) & 0xFF)
            func_003503A0(self, matrix, -1);
    }
}
