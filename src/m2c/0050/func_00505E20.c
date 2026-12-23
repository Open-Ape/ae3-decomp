#include "common.h"

typedef struct { s128 a, b; } Pair;
typedef struct { s128 pad; Pair key; s128 x, y; } Owner;
extern void *D_00649300;
s128 func_002475AC(s128);
u64 *func_003B2618(void *, void *, s32, s32, s32, Pair *, Pair *, s32);

u64 *func_00505E20(Owner *self, void *arg)
{
  Pair key = self->key;
  Pair copy;
  Pair values;
  values.a = func_002475AC(self->x);
  values.b = func_002475AC(self->y);
  void *g = D_00649300;
  copy.b = values.b;
  copy.a = values.a;
  return func_003B2618(arg, g, 0, 2, 0, &copy, &key, 0);
}
