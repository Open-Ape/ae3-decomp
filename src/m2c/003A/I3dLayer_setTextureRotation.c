#include "common.h"

s32 *I3dTextureTransform_getRotation(s32);
s32 I3dTextureTransform_hasRotation(s32);
s32 I3dLayer_getTextureTransform(s32);
s32 I3dLayer_hasTextureTransform();

/* Makes a layer of a material use another vector to turn its texture; the vector has to stay valid. Returns 1 if the
 * layer has none. */
s32 I3dLayer_setTextureRotation(s32 arg0, s32 arg1)
{
  int new_var;
  s32 new_var2;
  s32 temp_v0;
  s32 var_t7;
  new_var2 = I3dLayer_hasTextureTransform(arg0);
  var_t7 = 1;
  if (new_var2 != 0)
  {
    temp_v0 = I3dLayer_getTextureTransform(arg0);
    var_t7 = I3dTextureTransform_hasRotation(temp_v0) != 0;
    new_var = var_t7;
    var_t7 = 1;
    if (new_var)
    {
      if (1)
      {
        *I3dTextureTransform_getRotation(temp_v0) = arg1;
        var_t7 = 0;
      }
    }
  }
  return var_t7;
}
