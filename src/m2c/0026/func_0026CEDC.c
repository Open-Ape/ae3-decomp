#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_003910C0(void *);                      /* extern */
extern void *D_006496F4;

void func_0026CEDC(void) {
    func_003910C0(D_006496F4 + 0x2C);
    M2C_FIELD(D_006496F4, s32 *, 0) = 2;
    M2C_FIELD(D_006496F4, s8 *, 4) = 0;
}
