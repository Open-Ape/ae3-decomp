/* matching device: -mvu0-use-vf1-vf31 keeps the scaled direction in VU0. */
#include "common.h"
#include "m2c_ee_packed.h"

/* Inferred body and effect fields. */
typedef float v4sf __attribute__((vector_size(16)));
struct Matrix { s128 r[4]; };
struct Body { u8 pad[0x50]; s128 direction; };
struct Object {
    Body *body;
    s32 index, axis;
    u8 pad[0x90 - 12];
    void *effect;
    bool flag;
};
extern "C" {
void func_00441F40(Matrix *);
Matrix *func_00441F70(Matrix *, const Matrix *, const Matrix *);
Matrix *func_002764E4(Body *);
Matrix *func_00275FF8(Body *);
void func_0020D1B0(void *, s32, s32, s128, s128, s128);
extern s128 D_00732200[];
extern s8 D_007321F0;
}

extern "C" void func_0017DA18(Object *self)
{
    if (!self->effect)
        return;
    Matrix *bones = func_002764E4(self->body);
    if (!D_007321F0) {
        /* matching device: pack only the low word pairs into the three axes. */
        s128 x = m2c_ee_ppacw_bits(0.0f, -1.0f);
        s128 zero = m2c_ee_ppacw_bits(0.0f, 0.0f);
        s128 y = m2c_ee_ppacw_bits(-1.0f, 0.0f);
        /* matching device: keep the first axis store ahead of the other two. */
        *(volatile s128 *)&D_00732200[0] = m2c_ee_ppacw(zero, x);
        D_00732200[1] = m2c_ee_ppacw(zero, y);
        D_00732200[2] = m2c_ee_ppacw(x, zero);
        D_007321F0 = 1;
    }
    Body *body = self->body;
    /* matching device: carry the direction through both matrix calls in s2. */
    register s128 dir asm("s2") = body->direction;
    v4sf axis = (v4sf)D_00732200[self->axis];
    s128 offset = (s128)__builtin_mips5900_vmulf(15, axis, 1.75f, axis);
    /* matching device: reserve s3 for the base matrix across initialization. */
    register Matrix *base asm("s3") = func_00275FF8(body);
    Matrix out;
    s32 i = self->index;
    func_00441F40(&out);
    /* matching device: compute the bone address before passing the saved base. */
    asm("" : "+r"(base) : "r"(&bones[i]));
    func_00441F70(&out, base, &bones[i]);
    func_0020D1B0(self->effect, 1, 2, out.r[3], dir, offset);
    self->flag = false;
}
