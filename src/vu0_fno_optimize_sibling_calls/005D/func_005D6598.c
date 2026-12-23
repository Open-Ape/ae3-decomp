#include "m2c_ee_packed.h"
#include "m2c_macros.h"

/* matching device: enable VU registers and keep the final call in this frame. */
typedef float Vec __attribute__((vector_size(16)));
extern const f32 D_00717F90;
void *func_002689F8(char *);
void func_00285C44(void *, void *, s32, s32);
void func_00285774(s32, s128, f32, s32, s32);

void func_005D6598(void *self)
{
    func_00285C44(func_002689F8(M2C_FIELD(self, char **, 0x150)), self, -1, 0);

    /* matching device: vf0 supplies the origin. Keep the point in vf5 and
     * the four transform columns in vf1 through vf4 across the branch. */
    register Vec origin asm("vf0");
    register Vec point asm("vf5") = origin;
    register Vec x asm("vf1");
    register Vec y asm("vf2");
    register Vec z asm("vf3");
    register Vec w asm("vf4");
    f32 radius = 10.0f;

    if (M2C_FIELD(self, u8 *, 0x144)) {
        /* matching device: pack the local offset and its homogeneous lane. */
        s128 bits = m2c_ee_vec4_bits(0.0f, radius, -10.0f, 1.0f);
        point = (Vec)bits;
        x = M2C_FIELD(self, Vec *, 0x1A0);
        y = M2C_FIELD(self, Vec *, 0x1B0);
        z = M2C_FIELD(self, Vec *, 0x1C0);
        w = M2C_FIELD(self, Vec *, 0x1D0);
    } else {
        /* matching device: form the 15.0f radius address in t5 around the
         * first column load. Both address halves refer to the same symbol. */
        register const f32 *large asm("t5");
        __asm__("lui %0,%%hi(%1)" : "=r"(large) : "i"(&D_00717F90));
        x = M2C_FIELD(self, Vec *, 0x1A0);
        __asm__("addiu %0,%0,%%lo(%1)" : "+r"(large) : "i"(&D_00717F90), "j"(x));
        y = M2C_FIELD(self, Vec *, 0x1B0);
        z = M2C_FIELD(self, Vec *, 0x1C0);
        w = M2C_FIELD(self, Vec *, 0x1D0);
        radius = *large;
    }

    Vec acc = __builtin_mips5900_vmulbc(15, x, point, 1, point);
    acc = __builtin_mips5900_vmaddbc(15, acc, y, point, 2, acc);
    acc = __builtin_mips5900_vmaddbc(15, acc, z, point, 4, acc);
    Vec result = __builtin_mips5900_vmaddbc(15, acc, w, point, 8, acc);
    func_00285774(1, (s128)result, radius, (s32)self, 0);
}
