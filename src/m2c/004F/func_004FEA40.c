#include "common.h"

u32 *func_004FEA40(u32 *arg0, u32 *arg1)
{
  u32 new_var;
  new_var = (u32) (*arg1);
  return (!(((u32) (*arg0)) < new_var)) ? (arg0) : (arg1);
}
