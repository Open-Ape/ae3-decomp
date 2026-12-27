#include "common.h"
#include "m2c_macros.h"

void tree_freeNode_EventFlagList(void *arg1, M2C_UNK);

/* Frees a node of the map of event names and all nodes below it. */
void tree_eraseSubtree_EventFlagList(s32 arg0, void *arg1)
{
  void *temp_a0;
  void *temp_s0;
  void *var_s1;
  var_s1 = arg1;
  if (var_s1 != 0)
  {
    var_s1 = arg1;
    do
    {
      tree_eraseSubtree_EventFlagList(arg0, *((void **) (((s8 *) var_s1) + 0xC)));
      temp_s0 = *((void **) (((s8 *) var_s1) + 8));
      pair_destruct_EventFlagList(var_s1 + 0x10);
      temp_a0 = var_s1;
      var_s1 = temp_s0;
      tree_freeNode_EventFlagList(temp_a0, 1);
      if ((!temp_s0) && (!temp_s0))
      {
      }
    }
    while (temp_s0 != 0);
  }
}
