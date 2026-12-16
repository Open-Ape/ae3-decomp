#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
struct S;
extern S *D_0064943C;
extern "C" f32 func_0025450C(S *, v4sf);
extern "C" f32 func_00271DB8(f32);

extern "C" f32 func_00271E84(s128 arg0) {
    return func_00271DB8(func_0025450C(D_0064943C, (v4sf)arg0));
}
