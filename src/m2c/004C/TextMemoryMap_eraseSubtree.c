#include "common.h"

/* Destroys the allocation names and nodes in a subtree when the tracking map is cleared or erased. */
void TextMemoryMap_eraseSubtree(s32 arg0, void *arg1)
{
  void *temp_a0;
  void *temp_s0;
  void *var_s1;
  var_s1 = arg1;
  if (arg1 != 0)
  {
    do
    {
      TextMemoryMap_eraseSubtree(arg0, *((void **) (((s8 *) var_s1) + 0xC)));
      temp_s0 = *((void **) (((s8 *) var_s1) + 8));
      string_destruct(var_s1 + 0x14);
      temp_a0 = var_s1;
      var_s1 = temp_s0;
      TextMemoryMap_freeNode(temp_a0, 1);
    }
    while (((0, temp_s0)) != 0);
  }
}
