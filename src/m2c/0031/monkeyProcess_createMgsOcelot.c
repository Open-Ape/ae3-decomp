#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);
void *operator_new();
extern M2C_UNK monkey_MgsOcelotProcess_vtable;

/* HAND */

void *monkeyProcess_createMgsOcelot(void *arg0, s32 arg1)
{
  s32 *p = operator_new(0x14);
  arg1++;
  arg1--;
  p[0] = (s32) (&monkey_MgsOcelotProcess_vtable);
  p[1] = (s32) arg0;
  p[4] = arg1;
  p[3] = 0;
  p[2] = 0;
  return p;
}
