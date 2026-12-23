/* matching device: -fno-optimize-sibling-calls; always_inline */
#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_005DFCE0(s32, s32, M2C_UNK);
M2C_UNK func_005DFD50(s32, s32);
M2C_UNK func_005EF8E0(void *);
extern void *Entity_vtable;
extern void *PersonalPhoneEntity_vtable;

extern void _ZdlPv(void *);

static inline __attribute__((always_inline)) void destroy(void *arg0, int release) {
  s32 temp_t7;
  s32 first;
  s32 last;
  first = *((s32 *) (((s8 *) arg0) + 0xE0));
  last = *((s32 *) (((s8 *) arg0) + 0xE4));
  *((void ***) (((s8 *) arg0) + 0)) = &PersonalPhoneEntity_vtable;
  func_005DFCE0(first, last, 0);
  func_005EF8E0(arg0 + 0x400);
  temp_t7 = *((s32 *) (((s8 *) arg0) + 0xE0));
  func_005DFD50(temp_t7, ((s32) (*((s32 *) (((s8 *) arg0) + 0xE8)) - temp_t7)) >> 2);
  *((void ***) (((s8 *) arg0) + 0)) = &Entity_vtable;
    if (release)
        _ZdlPv(arg0);
}

void PersonalPhoneEntity_destruct(void *arg0) {
    destroy(arg0, 0);
}

void PersonalPhoneEntity_delete(void *arg0) {
    destroy(arg0, 1);
}
