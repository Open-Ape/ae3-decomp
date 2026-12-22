/* matching device: -fno-optimize-sibling-calls; always_inline */
#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_005DFCE0(s32, s32, M2C_UNK);           /* extern */
M2C_UNK func_005DFD50(s32, s32);                    /* extern */
M2C_UNK func_005EF8E0(void *);                      /* extern */
extern void *D_006A2E98;
extern void *D_006B5CF0;

extern void _ZdlPv(void *);

static inline __attribute__((always_inline)) void destroy(void *arg0, int release) {
  s32 temp_t7;
  s32 new_var;
  if (1)
  {
    if (temp_t7)
    {
      *((void ***) (((s8 *) arg0) + 0)) = &D_006B5CF0;
      func_005DFCE0(*((s32 *) (((s8 *) arg0) + 0xE0)), *((s32 *) (((s8 *) arg0) + 0xE4)), 0);
      func_005EF8E0(arg0 + 0x400);
    }
    else
    {
      *((void ***) (((s8 *) arg0) + 0)) = &D_006B5CF0;
      func_005DFCE0(*((s32 *) (((s8 *) arg0) + 0xE0)), *((s32 *) (((s8 *) arg0) + 0xE4)), 0);
      func_005EF8E0(arg0 + 0x400);
    }
  }
  temp_t7 = *((s32 *) (((s8 *) arg0) + 0xE0));
  new_var = *((s32 *) (((s8 *) arg0) + 0xE8));
  func_005DFD50(temp_t7, ((s32) (new_var - temp_t7)) >> 2);
  *((void ***) (((s8 *) arg0) + 0)) = &D_006A2E98;
    if (release)
        _ZdlPv(arg0);
}

void func_005EFFEC(void *arg0) {
    destroy(arg0, 0);
}

void func_005F0054(void *arg0) {
    destroy(arg0, 1);
}
