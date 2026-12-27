#include "common.h"
#include "m2c_macros.h"

M2C_UNK entities_forEach();
extern M2C_UNK StrDemoLauncherCollector_vtable;

/* Makes an empty list and leads it through all objects, so that it holds every StrDemoLauncher of the stage. */
void StrDemoLauncherCollector_construct(void *arg0)
{
  M2C_UNK *new_var;
  u8 sp[0x10];
  *((s32 *) (((s8 *) arg0) + 0xC)) = 0;
  *((s32 *) (((s8 *) arg0) + 4)) = 0;
  new_var = &StrDemoLauncherCollector_vtable;
  *((s32 *) (((s8 *) arg0) + 8)) = 0;
  *((M2C_UNK **) (((s8 *) arg0) + 0)) = new_var;
  entities_forEach(arg0);
}
