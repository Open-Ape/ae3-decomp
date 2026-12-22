#include "common.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_377E50;
typedef struct { V_377E50 a; V_377E50 b; } S32_377E50;
typedef struct { u8 f0; u8 f1; s8 f2; u8 pad[13]; S32_377E50 v; } T_377E50;

void func_00377E50(T_377E50 *arg0, S32_377E50 *arg1, s32 arg2)
{
  S32_377E50 tmp = *arg1;
  arg0->f1 = 1;
  arg0->v = tmp;
  arg0->f2 = arg2;
}
