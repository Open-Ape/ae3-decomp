#include "common.h"
#include "m2c_macros.h"

M2C_UNK entities_forEach();
extern M2C_UNK StrDemoLauncherCollector_vtable;

/* Copy of the constructor of the collector for derived classes; nothing calls it. */
void StrDemoLauncherCollector_construct_base(void *arg0)
{
  u8 sp[0x10];
  *((s32 *) (((s8 *) arg0) + 0xC)) = 0;
  *((s32 *) (((s8 *) arg0) + 8)) = (*((s32 *) (((s8 *) arg0) + 4)) = 0);
  *((M2C_UNK **) (((s8 *) arg0) + 0)) = &StrDemoLauncherCollector_vtable;
  entities_forEach(arg0);
}
