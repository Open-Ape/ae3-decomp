/* matching device: -fno-optimize-sibling-calls; always_inline */
#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_005DA094(s32, s32);                    /* extern */
M2C_UNK func_005DA0B4(s32, s32, M2C_UNK);           /* extern */
extern M2C_UNK D_006A2E98;
extern M2C_UNK D_006B4F68;

extern void _ZdlPv(void *);

static inline __attribute__((always_inline)) void destroy(void *arg0, int release) {
  s32 temp_t7;
  if (arg0)
  {
    *((M2C_UNK **) (((s8 *) arg0) + 0)) = &D_006B4F68;
    func_005DA0B4(*((s32 *) (((s8 *) arg0) + 0x5C)), *((s32 *) (((s8 *) arg0) + 0x60)), 0);
    temp_t7 = *((s32 *) (((s8 *) arg0) + 0x5C));
    func_005DA094(temp_t7, ((s32) ((*((s32 *) (((s8 *) arg0) + 0x64))) - temp_t7)) >> 2);
    *((M2C_UNK **) (((s8 *) arg0) + 0)) = &D_006A2E98;
  }
  else
  {
    *((M2C_UNK **) (((s8 *) arg0) + 0)) = &D_006B4F68;
    func_005DA0B4(*((s32 *) (((s8 *) arg0) + 0x5C)), *((s32 *) (((s8 *) arg0) + 0x60)), 0);
    temp_t7 = *((s32 *) (((s8 *) arg0) + 0x5C));
    func_005DA094(temp_t7, ((s32) ((*((s32 *) (((s8 *) arg0) + 0x64))) - temp_t7)) >> 2);
    *((M2C_UNK **) (((s8 *) arg0) + 0)) = &D_006A2E98;
  }
    if (release)
        _ZdlPv(arg0);
}

void func_005DA02C(void *arg0) {
    destroy(arg0, 1);
}
