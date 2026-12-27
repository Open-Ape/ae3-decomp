#include "common.h"
#include "m2c_macros.h"

void *operator_new(s32);
extern s32 monkey_NothingProcess_vtable;


void *monkeyProcess_createNothing(s32 arg0)
{
  unsigned int new_var;
  void *p = operator_new(8);
  new_var = 0;
  *((s32 *) (((s8 *) p) + 4)) = arg0;
 do { *((s32 **) (((s8 *) p) + 0)) = &monkey_NothingProcess_vtable; } while (new_var);
  return p;
}
