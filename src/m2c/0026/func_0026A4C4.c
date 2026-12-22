#include "common.h"

s16 *func_0041B800();            /* extern */

typedef struct { s8 a; s8 p1[7]; s8 b; s8 p2[7]; s8 c; s8 p3[47]; s32 d,e,f,g,h; s8 p4[12]; } S_func_0026A4C4;

void func_0026A4C4(S_func_0026A4C4 **arg0)
{
  S_func_0026A4C4 *p;
  int new_var;
  p = (S_func_0026A4C4 *) func_0041B800(0x60);
  *arg0 = p;
  p->a = 0;
 new_var = 0; do { p->b = new_var; p->c = new_var; p->d = new_var; p->e = new_var; p->f = new_var; } while (new_var);
  p->g = new_var;
  p->h = new_var;
}
