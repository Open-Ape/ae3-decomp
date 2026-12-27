#include "common.h"

/* Deletes a node of the font map and all nodes below it. */
void FontMap_eraseSubtree(s32 arg0, void *arg1)
{
  void *temp_a0;
  void *temp_s0;
  void *var_s1;
  var_s1 = arg1;
  if (arg1 != 0)
  {
    do
    {
      FontMap_eraseSubtree(arg0, *((void **) (((s8 *) var_s1) + 0xC)));
      temp_s0 = *((void **) (((s8 *) var_s1) + 8));
#ifdef VERSION_SCPS_15096
      string_destruct(var_s1 + 0x10);
#else
      FontMapEntry_destruct(var_s1 + 0x10);
#endif
      temp_a0 = var_s1;
      var_s1 = temp_s0;
      FontMap_freeNode(temp_a0, 1);
    }
    while (((0, temp_s0)) != 0);
  }
}
