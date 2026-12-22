/* matching device: -fno-optimize-sibling-calls; always_inline */
#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00382194(void ***);                    /* extern */
M2C_UNK func_0041A3B0(void ***);                    /* extern */
M2C_UNK func_006077CC(s32, s32);                    /* extern */
M2C_UNK func_006077EC(s32, s32, M2C_UNK);           /* extern */
extern void *D_006A2E98;
extern M2C_UNK (*D_006B67F8)(void *, s128 *);
extern M2C_UNK (*D_006B6810)(void *, s128 *);
extern void *D_006B6940;

extern void _ZdlPv(void *);

static inline __attribute__((always_inline)) void destroy(void *arg0, int release) {
  s32 new_var;
  s32 temp_a0;
  void ***temp_s0;
  new_var = *((s32 *) (((s8 *) arg0) + 0xA4));
  *((void ***) (((s8 *) arg0) + 0)) = &D_006B6940;
  func_006077EC(new_var, *((s32 *) (((s8 *) arg0) + 0xA8)), 0);
  temp_s0 = *((void ****) (((s8 *) arg0) + 0xA0));
  if (temp_s0 != 0)
  {
    func_00382194(temp_s0);
    func_0041A3B0(temp_s0);
  }
  temp_a0 = *((s32 *) (((s8 *) arg0) + 0xA4));
  func_006077CC(temp_a0, ((s32) ((*((s32 *) (((s8 *) arg0) + 0xAC))) - temp_a0)) >> 2);
  *((void ***) (((s8 *) arg0) + 0)) = &D_006A2E98;
    if (release)
        _ZdlPv(arg0);
}

void func_006076C4(void *arg0) {
    destroy(arg0, 0);
}

void func_00607744(void *arg0) {
    destroy(arg0, 1);
}
