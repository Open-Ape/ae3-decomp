#include "common.h"

extern void *D_00693C88;

/* Gives the next security camera of the walk that the radar has begun, or null after the last one. */
void *MGSMonicaEntity_nextCamera(void)
{
  void *new_var;
  void *new_var3;
  int new_var2;
  new_var3 = (new_var = D_00693C88);
  if (new_var2 = D_00693C88 != 0)
  {
    D_00693C88 = *((void **) (((s8 *) D_00693C88) + 0xE0));
  }
  return new_var3;
}
