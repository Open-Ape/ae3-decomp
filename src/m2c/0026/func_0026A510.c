#include "common.h"

s16 *func_0041B800();            /* extern */

typedef struct { s8 a; s8 p1[7]; s8 b; s8 p2[7]; s8 c; s8 p3[47]; s32 d,e,f,g,h; s8 p4[12]; } S_func_0026A510;

void func_0026A510(S_func_0026A510 **arg0)
{
  int new_var2;
  S_func_0026A510 *p;
  int new_var;
  p = (S_func_0026A510 *) func_0041B800(0x60);
  *arg0 = p;
  p->a = 0;
 new_var2 = 0; do { p->b = 0; p->c = new_var2; p->d = (double) new_var2; p->e = 0; new_var = 0; p->f = new_var; p->g = new_var; } while (new_var2);
  p->h = new_var2;
}
