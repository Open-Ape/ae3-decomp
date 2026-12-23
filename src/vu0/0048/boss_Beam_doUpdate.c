#include "common.h"

void func_00105710(s128 *, void *, const char *);
void func_0010D080(void *, s128);
void func_0010D0BC(void *, s128);
u128 func_00468E24(s128 *, u128);
void func_00486F0C(void *);

typedef int v4si __attribute__((vector_size(16)));
/* matching device: pack scalar pairs into the low words of a vector. */
static inline s128 MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (s128)__builtin_mips5900_ppacw(zw, xy);
}

typedef float Vec __attribute__((vector_size(16)));
static inline s128 project(u8 *p)
{
    Vec dir = *(Vec *)(p + 0x100);
    Vec pos = *(Vec *)(p + 0xF0);
    Vec delta = __builtin_mips5900_vmulf(15, dir, *(f32 *)(p + 0x124), dir);
    return (s128)__builtin_mips5900_vadd(15, pos, delta, pos);
}

void boss_Beam_doUpdate(u8 *p)
{
    s128 matrix[4];
    if (*(s32 *)(p + 0x58) == 1)
        func_00486F0C(p);
    func_0010D080(p + 0x220, project(p));
    func_0010D080(p + 0x3E0, project(p));
    func_0010D0BC(p + 0x140, *(s128 *)(p + 0x100));
    func_0010D0BC(p + 0x300, *(s128 *)(p + 0x100));
    func_00105710(matrix, *(void **)(p + 0x12C), *(const char **)(p + 0x130));
    s128 axis = MakeVec4(0, 0, 1, 0);

    *(s128 *)(p + 0xF0) = matrix[3];
    *(s128 *)(p + 0x100) = func_00468E24(matrix, axis);
}
