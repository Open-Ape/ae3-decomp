#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);
M2C_UNK **operator_new();
extern M2C_UNK monkey_BananaProcess_vtable;

/* HAND */

void *monkeyProcess_createBanana(void *arg0, void *arg1)
{
  s32 *p = (s32 *)operator_new(0xC);
  /* matching device: keep the second argument in s0 across the allocation. */
  arg1++;
  arg1--;
  p[0] = (s32) (&monkey_BananaProcess_vtable);
  p[2] = (s32)arg1;
  p[1] = (s32)arg0;
  return p;
}
