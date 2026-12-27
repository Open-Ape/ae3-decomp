#include "common.h"
#include "m2c_macros.h"

void free(u32);
M2C_UNK (***fileReader())(M2C_UNK, s128 *, M2C_UNK);
M2C_UNK (***MemoryManager_allocate(s32, M2C_UNK *, M2C_UNK *))(M2C_UNK);
u32 malloc_alloc_allocate(s32);
M2C_UNK (***Float4Keys_copyNew(M2C_UNK (***)(M2C_UNK), M2C_UNK (***)(M2C_UNK), M2C_UNK (***)(M2C_UNK), M2C_UNK))(M2C_UNK);
M2C_UNK (***PoseKeys_copyNewRange(M2C_UNK (***)(M2C_UNK), M2C_UNK (***)(M2C_UNK), M2C_UNK (***)(M2C_UNK), M2C_UNK))(M2C_UNK);
M2C_UNK (***CamSwitchKeys_copyNew(M2C_UNK (***)(M2C_UNK), M2C_UNK (***)(M2C_UNK), M2C_UNK (***)(M2C_UNK), M2C_UNK))(M2C_UNK);
M2C_UNK (***LightRegionVector_copyRange(M2C_UNK (***)(M2C_UNK), M2C_UNK (***)(M2C_UNK), M2C_UNK (***)(M2C_UNK), M2C_UNK))(M2C_UNK);
M2C_UNK (***AmbientVector_copyRange(M2C_UNK (***)(M2C_UNK), M2C_UNK (***)(M2C_UNK), s32, M2C_UNK))(M2C_UNK);
M2C_UNK (***HemiSphLightVector_allocateCopy(M2C_UNK (***)(M2C_UNK), void *))(M2C_UNK);
M2C_UNK memmove(u32, u32, u32);
extern M2C_UNK (*Scene_Ambient_vtable)(M2C_UNK **);

/* Makes room for a number of models in a list of a new scene. */
void ModelPointers_reserve(void *arg0, u32 arg1)
{
  u32 new_var;
  s32 var_s4;
  s32 var_s5;
  u32 temp_t6;
  u32 var_s1;
  u32 var_s2;
  u32 var_s3;
  void *var_s0;
  var_s0 = arg0;
  var_s2 = *((u32 *) (((s8 *) arg0) + 0));
  var_s3 = arg1;
  if (((u32) (((s32) ((*((s32 *) (((s8 *) arg0) + 8))) - var_s2)) >> 2)) < arg1)
  {
    var_s4 = *((s32 *) (((s8 *) arg0) + 4));
    new_var = var_s2;
    var_s5 = ((s32) (var_s4 - new_var)) >> 2;
    if (arg1 != 0)
    {
      var_s1 = malloc_alloc_allocate(arg1 * 4);
    }
    else
    {
      var_s1 = 0;
    }
    memmove(var_s1, new_var, var_s4 - var_s2);
    temp_t6 = *((u32 *) (((s8 *) var_s0) + 0));
    if ((((s32) ((*((s32 *) (((s8 *) var_s0) + 8))) - temp_t6)) >> 2) != 0)
    {
      free(temp_t6);
    }
    *((u32 *) (((s8 *) var_s0) + 0)) = var_s1;
    *((s32 *) (((s8 *) var_s0) + 4)) = (s32) (var_s1 + (var_s5 * 4));
    *((s32 *) (((s8 *) var_s0) + 8)) = (s32) (var_s1 + (var_s3 * 4));
  }
}
