#include "common.h"
#include "m2c_macros.h"

M2C_UNK ClutBlender_blendNames(void *, M2C_UNK *, M2C_UNK *, f32);
M2C_UNK ClutBlender_flip(void *);
struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);
extern M2C_UNK D_006FADD0;
extern M2C_UNK D_006FADE0;

/* Changes the light of the eyes gradually between two color tables, once per frame. */
void MGSMetalBody_updateEyeLight(void *arg0, void *arg1)
{
  f32 temp_f0;
  u8 new_var2;
  f32 temp_f2;
  f32 temp_f2_2;
  s8 *new_var;
  temp_f2_2 = *((f32 *) (((s8 *) arg0) + 0x218));
  temp_f2 = temp_f2_2;
  temp_f0 = *((f32 *) (((s8 *) arg0) + 0x21C));
  new_var = ((s8 *) arg0) + 0x220;
  if (temp_f2 != temp_f0)
  {
    temp_f2_2 = ((temp_f0 - temp_f2) * (*((f32 *) new_var))) + temp_f2;
    new_var2 = *((u8 *) (((s8 *) arg1) + 0x1D));
    *((f32 *) (((s8 *) arg0) + 0x218)) = temp_f2_2;
    if (new_var2 != 0)
    {
      ClutBlender_blendNames(arg1, &D_006FADD0, &D_006FADE0, temp_f2_2);
      ClutBlender_flip(arg1);
    }
  }
}
