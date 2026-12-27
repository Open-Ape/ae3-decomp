#include "common.h"

extern s32 D_0069A074;

/* Counts the frames down until the marker over free vehicles may be seen again. */
void vehicleMarker_updateDelay(void)
{
  s32 new_var2;
  s32 *new_var;
  if (D_0069A074 > 0)
  {
    new_var = &D_0069A074;
    new_var2 = *new_var;
    D_0069A074 -= 1;
    if (new_var2 >= 0x3D)
    {
      D_0069A074 = 0x3C;
    }
    return;
  }
  D_0069A074 = 0;
}
