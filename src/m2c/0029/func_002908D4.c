#include "common.h"
#include "m2c_macros.h"

void *func_002907FC();

void func_00290A9C();                               /* extern */
M2C_UNK func_00370718();        /* extern */
M2C_UNK func_00370810();              /* extern */
M2C_UNK func_00428B80(void (*)());                  /* extern */
extern M2C_UNK D_006EF4A8;
extern s8 D_0073FCE8;
extern M2C_UNK D_0073FCF0;

struct S50 { u8 pad[0x40]; s32 x; u8 pad2[0xC]; };
static inline void *getObj(void) {
    if (D_0073FCE8 == 0) {
        func_00370718(&D_0073FCF0, &D_006EF4A8);
        D_0073FCE8 = 1;
        func_00428B80(func_00290A9C);
    }
    return &D_0073FCF0;
}

void func_002908D4(struct S50 **arg0, s32 arg1)
{
  int new_var;
  void *o = getObj();
  arg1 = ((((&(*arg0)[arg1])->x & 0xFFFFFFFFFFFFFFFFu) & 0xFFFFFFFFFFFFFFFFu) & 0xFFFFFFFFFFFFFFFFu) & 0xFFFFFFFFFFFFFFFFu;
  new_var = -0x20;
  func_00370810(o, func_002907FC((arg1 & 0xFFFFFFFFFFFFFFFFu) & 0xFFFFFFFFFFFFFFFFu) - new_var);
}
