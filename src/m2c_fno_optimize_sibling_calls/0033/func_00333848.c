/* matching device: -fno-optimize-sibling-calls keeps the final call before the epilogue. */
#include "m2c_ee_packed.h"
#include "m2c_macros.h"

/* The matrix index advances by four quadwords. */
typedef struct { u128 row[4]; } Matrix;
Matrix *func_0023CDB4(char *);
void func_0023CF80(char *);
void func_00344644(u8 *, void *, s32);
void func_0033390C(void *);

void func_00333848(u8 *self)
{
    u8 **owner = M2C_FIELD(self, u8 ***, 0x4);
    char *model = M2C_FIELD(*owner, char **, 0xFC);
    Matrix *m = func_0023CDB4(model);
    f32 one = 1.0f;
    s32 index = M2C_FIELD(self, s32 *, 0xD0);
    Matrix *dst = m + index;
    f32 amount = M2C_FIELD(self, f32 *, 0xD8);
    f32 scale = amount * 1.3f + one;
    dst->row[0] = m2c_ee_vec4_bits(scale, 0, 0, 0);
    dst->row[1] = m2c_ee_vec4_bits(0, scale, 0, 0);
    dst->row[2] = m2c_ee_vec4_bits(0, 0, amount + one, 0);
    func_0023CF80(model);
    func_00344644(M2C_FIELD(self, void **, 0x6C), M2C_FIELD(self, void **, 0x4), 8);
    func_0033390C(self);
}
