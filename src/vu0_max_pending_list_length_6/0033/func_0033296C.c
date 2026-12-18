/* matching device: -mvu0-use-vf1-vf31 enables the masked scale operations.
 * --param max-pending-list-length=6 keeps the two sets of row stores interleaved. */
#include "common.h"
#include "m2c_macros.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
typedef struct { Vec row[4]; } Matrix;
typedef union { f32 value; s32 bits; } Lane;
/* matching device: the EE constant vector supplies the last matrix row. */
register Vec vf0 asm("vf0");

void func_0033A404(void *, Matrix *);
Matrix *func_0033A430(void *);
void func_0033A980(void *, s32);
void func_0033C35C(void *, s32);
void func_00441F40(Matrix *);
Matrix *func_00441F70(Matrix *, Matrix *, Matrix *);

void func_0033296C(void *self) {
    Matrix out, scale, tmp;
    Matrix *source;
    void *actor;
    s32 id;
    Lane factor;
    f32 base;
    /* matching device: preserve the common scale vector in vf1 for all three masks. */
    register Vec v asm("vf1");
    Vec x, y, z;

    if (M2C_FIELD(self, u8 *, 0x76) == 0) {
        if (M2C_FIELD(M2C_FIELD(self, void **, 0x6C), u8 *, 0x477) == 0) {
            func_0033C35C(self, 0);
        }
        actor = M2C_FIELD(self, void **, 4);
        void *owner = M2C_FIELD(self, void **, 0x6C);
        void *group = M2C_FIELD(owner, void **, 0x2E4);
        id = M2C_FIELD(M2C_FIELD(group, void **, 4), s32 *, 0x24);
        if (M2C_FIELD(actor, s32 *, 0x24) != id) {
            func_0033A980(actor, id);
        }
        M2C_FIELD(M2C_FIELD(self, void **, 0), void (**)(void *), 0x24)(self);
        base = 1.0f;
        if (M2C_FIELD(self, u8 *, 0x75) == 0) {
            base = 0.0f;
        }
        factor.value = base + M2C_FIELD(self, f32 *, 0x78);
        source = func_0033A430(M2C_FIELD(self, void **, 4));
        func_00441F40(&tmp);

        /* matching device: pack the zero fourth lane from t7. */
        register s32 zero asm("t7") = 0;
        scale.row[3] = vf0;
        s32 bits = factor.bits;
        /* matching device: duplicate the float bits in the low pair. */
        s128 low = m2c_ee_ppacw_bits(bits, bits);
        /* matching device: fill the high pair with the scale and zero. */
        s128 high = m2c_ee_ppacw_bits(zero, bits);
        v = (Vec)m2c_ee_ppacw(high, low);
        tmp.row[3] = vf0;
        x = __builtin_mips5900_vsub(14, v, v, v);
        y = __builtin_mips5900_vsub(13, v, v, v);
        z = __builtin_mips5900_vsub(11, v, v, v);
        tmp.row[0] = x;
        scale.row[0] = x;
        scale.row[1] = y;
        tmp.row[2] = z;
        scale.row[2] = z;
        tmp.row[1] = y;
        func_00441F40(&out);
        /* matching device: pass the source matrix through a1. */
        register Matrix *arg asm("a1") = source;
        /* matching device: keep the source address live after setting up the output. */
        __asm__("" : "+r"(arg));
        func_00441F70(&out, arg, &scale);
        func_0033A404(M2C_FIELD(self, void **, 4), &out);
    }
}
