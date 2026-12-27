/* matching device: -fno-optimize-sibling-calls; always_inline */
#include "common.h"
#include "m2c_macros.h"

M2C_UNK vector_free_FogSelectorEntry(s32, s32);
M2C_UNK FogSelectorEntries_deleteAll(s32, s32, M2C_UNK);
extern M2C_UNK Entity_vtable;
extern M2C_UNK FogSelectorEntity_vtable;

extern void _ZdlPv(void *);

static inline __attribute__((always_inline)) void destroy(void *arg0, int release) {
  s32 temp_t7;
  s32 first = *((s32 *) (((s8 *) arg0) + 0x5C));
  s32 last = *((s32 *) (((s8 *) arg0) + 0x60));
  *((M2C_UNK **) (((s8 *) arg0) + 0)) = &FogSelectorEntity_vtable;
  FogSelectorEntries_deleteAll(first, last, 0);
  temp_t7 = *((s32 *) (((s8 *) arg0) + 0x5C));
  vector_free_FogSelectorEntry(temp_t7, ((s32) ((*((s32 *) (((s8 *) arg0) + 0x64))) - temp_t7)) >> 2);
  *((M2C_UNK **) (((s8 *) arg0) + 0)) = &Entity_vtable;
    if (release)
        _ZdlPv(arg0);
}

void FogSelectorEntity_delete(void *arg0) {
    destroy(arg0, 1);
}
