/* matching device: -fno-optimize-sibling-calls; always_inline */
#include "common.h"
#include "m2c_macros.h"

M2C_UNK IReviveEntity_destruct(void ***);
M2C_UNK operator_delete(void ***);
M2C_UNK vector_free_ReviveEntityPoint(s32, s32);
M2C_UNK vector_deleteEach_ReviveEntityPoint(s32, s32, M2C_UNK);
extern void *Entity_vtable;
extern M2C_UNK (*BufferedPosture_vtable)(void *, s128 *);
extern M2C_UNK (*Posture_vtable)(void *, s128 *);
extern void *ReviveEntity_vtable;

extern void _ZdlPv(void *);

static inline __attribute__((always_inline)) void destroy(void *arg0, int release) {
  s32 new_var;
  s32 temp_a0;
  void ***temp_s0;
  new_var = *((s32 *) (((s8 *) arg0) + 0xA4));
  *((void ***) (((s8 *) arg0) + 0)) = &ReviveEntity_vtable;
  vector_deleteEach_ReviveEntityPoint(new_var, *((s32 *) (((s8 *) arg0) + 0xA8)), 0);
  temp_s0 = *((void ****) (((s8 *) arg0) + 0xA0));
  if (temp_s0 != 0)
  {
    IReviveEntity_destruct(temp_s0);
    operator_delete(temp_s0);
  }
  temp_a0 = *((s32 *) (((s8 *) arg0) + 0xA4));
  vector_free_ReviveEntityPoint(temp_a0, ((s32) ((*((s32 *) (((s8 *) arg0) + 0xAC))) - temp_a0)) >> 2);
  *((void ***) (((s8 *) arg0) + 0)) = &Entity_vtable;
    if (release)
        _ZdlPv(arg0);
}

void ReviveEntity_destruct(void *arg0) {
    destroy(arg0, 0);
}

void ReviveEntity_delete(void *arg0) {
    destroy(arg0, 1);
}
