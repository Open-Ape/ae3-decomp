#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001169DC();         /* extern */
void *func_0012FB3C();                     /* extern */
void (**func_00498AB8(M2C_UNK))();                  /* extern */
extern void *D_006A59F8;
extern M2C_UNK *D_006A5AA4;
extern M2C_UNK *D_006A5AAC;

void func_00133D8C(void) {
s16 *p; s32 v; p = (s16 *)((u8 *)func_0012FB3C(D_006A5AAC) + 0x64); v = M2C_FIELD(D_006A59F8, s32 *, 0x10);
 { s32 i;
for (i = 0; i < 4; i++) {
 s16 t = *p++;
 if (t != -1) {
 func_001169DC(D_006A5AA4, i, v);
 }
 }
}
}
