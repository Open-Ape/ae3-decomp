#include "common.h"
#include "m2c_macros.h"

M2C_UNK (***func_00252E1C())(M2C_UNK, s8 *, M2C_UNK); /* extern */
M2C_UNK (***func_003704E8(s32))(M2C_UNK, s8 *, M2C_UNK); /* extern */
extern M2C_UNK (**D_006EFDD8)(M2C_UNK *, s8 *, M2C_UNK);

typedef struct { s32 a; u8 b; u8 c; u8 pad[10]; s128 q[8]; } S90;
void func_0051CD50(S90 *arg0, S90 *arg1) {
    arg0->q[0] = arg1->q[0];
    arg0->q[1] = arg1->q[1];
    arg0->a = arg1->a;
    arg0->b = arg1->b;
    arg0->q[2] = arg1->q[2];
    arg0->c = arg1->c;
    arg0->q[3] = arg1->q[3];
    arg0->q[4] = arg1->q[4];
    arg0->q[5] = arg1->q[5];
    arg0->q[6] = arg1->q[6];
    arg0->q[7] = arg1->q[7];
}
