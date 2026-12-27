/* matching device: -mvu0-use-vf1-vf31 provides the architectural unit vector. */
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
struct Matrix {
    s128 x, y, z, w;
};

/* Matrix and array layout inferred from the quadword stores and 16 element reset. */
struct State {
    bool active;
    u8 pad[15];
    Matrix transform;
    s32 values[16];
    s32 index;
    bool flag;
};
extern "C" void Matrix_construct(void *);

/* Empty data of the player's part for hangers and ropes: not holding, no objects, unit matrix. */
extern "C" void PlayerGripData_construct(State *p)
{
    /* matching device: vf0 supplies the constant (0, 0, 0, 1). */
    register Vec unit asm("vf0");
    Matrix copy;
    Matrix m;
    Matrix_construct(&p->transform);
    p->active = false;
    p->flag = false;
    Matrix_construct(&m);

    /* matching device: prepare the zero vector after transferring the unit vector. */
    s128 v = (s128)unit;
    register s128 zero asm("t6");
    __asm__("por %0,$0,$0" : "=r"(zero) : "r"(v));
    __asm__ volatile("" : : "r"(v), "r"(zero));

    /* matching device: set up t3 and clear the index before the rotation. */
    register s32 *values asm("t3") = p->values;
    p->index = 0;
    __asm__ volatile("" : : "r"(values) : "t7");
    s128 spun = m2c_ee_prot3w(v);
    /* matching device: keep the unit vector live in a separate register through prot3w. */
    __asm__("" : "+r"(spun) : "r"(v));
    m.w = m2c_ee_pcpyud(zero, spun);
    m.y = m2c_ee_pcpyud(m.w, zero);
    m.x = m2c_ee_prot3w(m.y);
    m.z = m2c_ee_prot3w(m.x);
    copy = m;
    p->transform = copy;

    for (int i = 0; i < 16; ++i)
        values[i] = 0;
}
