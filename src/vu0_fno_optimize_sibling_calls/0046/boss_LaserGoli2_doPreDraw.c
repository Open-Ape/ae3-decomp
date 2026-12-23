#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 enables the VU0 matrix operations. */
typedef float Vec __attribute__((vector_size(16)));
/* The three parts have a 224-byte stride and share a scale. */
typedef struct {
    u8 pad[0xF0];
    Vec position, direction;
    u8 gap[0x14];
    f32 distance, scale;
    u8 rest[0x14], parts[3][0xE0];
} boss_LaserGoli2;

extern Vec D_0072DD10[4];
void func_0010D080(void *, s128);
void func_0010D098(void *, f32);

static inline s128 Transform(Vec v)
{
    Vec acc = __builtin_mips5900_vmulbc(15, D_0072DD10[0], v, 1, v);
    acc = __builtin_mips5900_vmaddbc(15, acc, D_0072DD10[1], v, 2, v);
    acc = __builtin_mips5900_vmaddbc(15, acc, D_0072DD10[2], v, 4, v);
    return (s128)__builtin_mips5900_vmaddbc(15, acc, D_0072DD10[3], v, 8, v);
}

/* matching device: -fno-optimize-sibling-calls retains the last scale call and epilogue. */
void boss_LaserGoli2_doPreDraw(boss_LaserGoli2 *p)
{
    f32 distance = p->distance;
    Vec v = p->position;
    Vec dir = p->direction;
    Vec delta = __builtin_mips5900_vmulf(15, dir, distance, dir);
    Vec end = __builtin_mips5900_vadd(15, v, delta, v);
    s128 start = Transform(v);
    func_0010D080(p->parts[0], Transform(end));
    func_0010D080(p->parts[1], start);
    func_0010D080(p->parts[2], start);
    func_0010D098(p->parts[0], p->scale);
    func_0010D098(p->parts[1], p->scale);
    func_0010D098(p->parts[2], p->scale);
}
