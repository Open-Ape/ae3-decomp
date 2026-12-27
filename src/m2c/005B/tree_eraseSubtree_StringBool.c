#include "common.h"
#include "m2c_macros.h"

void tree_freeNode_StringBool(void *arg1, M2C_UNK);

/* Frees a node of the map and everything below it, without balancing. */
void tree_eraseSubtree_StringBool(s32 arg0, void *arg1)
{
  void *temp_a0;
  void *temp_s0;
  if (arg1 != 0)
  {
    arg1 = arg1;
    do
    {
      tree_eraseSubtree_StringBool(arg0, *((void **) (((s8 *) arg1) + 0xC)));
      temp_s0 = *((void **) (((s8 *) arg1) + 8));
      pair_destruct_StringBool(arg1 + 0x10);
      temp_a0 = arg1;
      arg1 = temp_s0;
      tree_freeNode_StringBool(temp_a0, 1);
    }
    while (temp_s0 != 0);
  }
}
