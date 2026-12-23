#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

static inline u128 MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy;
    u128 zw;
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (u128)__builtin_mips5900_ppacw((v4si)zw, xy);
}

typedef struct { u8 b[0x40]; } Out_00280544;
typedef struct {
    u8 pad0[0x20];
    u128 v20;
    u8 pad30[0x330 - 0x30];
    Out_00280544 out; /* filled by func_0027C4E0 */
} Buf_00280544;
typedef struct { u8 pad0[0x28]; s32 m28; } Obj_00280544;

extern s32 D_0064942C;
extern void func_0051C9B0(Buf_00280544 *b);
extern void func_0027C4E0(s32 a, Buf_00280544 *b);
extern s32 func_003AF8F0(s32 a, Out_00280544 *o);
extern void func_003B76E8(void *a, s32 b);

void func_00280544(Obj_00280544 *o, void *dst)
{
    Buf_00280544 buf;
    func_0051C9B0(&buf);
    buf.v20 = MakeVec4(0.0f, 0.0f, 1.0f, 0.0f);
    func_0027C4E0(o->m28, &buf);
    func_003B76E8(dst, func_003AF8F0(D_0064942C, &buf.out));
}
