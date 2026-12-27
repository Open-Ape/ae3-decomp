#include "common.h"
#include "m2c_macros.h"

M2C_UNK operator_delete();
M2C_UNK vector_free_StrDemoLauncher();
M2C_UNK vector_destroyRange_StrDemoLauncher();
extern M2C_UNK EntityVisitor_vtable;
extern M2C_UNK StrDemoLauncherCollector_vtable;

typedef struct { u8 x[48]; } E;
typedef struct { void *vt; E *b; E *e; E *c; } V;

/* Frees the list of launchers and the collector itself when the debug menu closes. */
void StrDemoLauncherCollector_delete(V *arg0)
{
  E *new_var;
  E *new_var3;
  E *new_var2;
  V *var_s0 = arg0;
  var_s0->vt = &StrDemoLauncherCollector_vtable;
  new_var = arg0->b;
  new_var2 = new_var;
  new_var3 = var_s0->e;
  vector_destroyRange_StrDemoLauncher(new_var2, new_var3, 0);
  vector_free_StrDemoLauncher(var_s0->b, var_s0->c - var_s0->b);
  var_s0->vt = &EntityVisitor_vtable;
  operator_delete(var_s0);
}
