#include "common.h"
#include "m2c_macros.h"

M2C_UNK vector_free_StrDemoLauncher();
M2C_UNK vector_destroyRange_StrDemoLauncher();
extern M2C_UNK EntityVisitor_vtable;
extern M2C_UNK StrDemoLauncherCollector_vtable;

/* Frees the list of launchers but not the collector itself. */
void StrDemoLauncherCollector_destruct(void *arg0)
{
  s32 temp_t6;
  void *var_s0;
  var_s0 = arg0;
 do { } while (0);
  if (var_s0)
  {
    *((void **) (((s8 *) var_s0) + 0)) = &StrDemoLauncherCollector_vtable;
    vector_destroyRange_StrDemoLauncher(*((s32 *) (((s8 *) arg0) + 4)), *((s32 *) (((s8 *) var_s0) + 8)), 0);
    temp_t6 = *((s32 *) (((s8 *) var_s0) + 4));
    vector_free_StrDemoLauncher(temp_t6, ((((s32) ((*((s32 *) (((s8 *) var_s0) + 0xC))) - temp_t6)) >> 1) >> 3) * 0xAAAAAAAB);
    *((M2C_UNK **) (((s8 *) var_s0) + 0)) = &EntityVisitor_vtable;
    return;
  }
  else
  {
    *((void **) (((s8 *) var_s0) + 0)) = &StrDemoLauncherCollector_vtable;
    vector_destroyRange_StrDemoLauncher(*((s32 *) (((s8 *) arg0) + 4)), *((s32 *) (((s8 *) var_s0) + 8)), 0);
    temp_t6 = *((s32 *) (((s8 *) var_s0) + 4));
    vector_free_StrDemoLauncher(temp_t6, ((((s32) ((*((s32 *) (((s8 *) var_s0) + 0xC))) - temp_t6)) >> 1) >> 3) * 0xAAAAAAAB);
    *((M2C_UNK **) (((s8 *) var_s0) + 0)) = &EntityVisitor_vtable;
    return;
  }
}
