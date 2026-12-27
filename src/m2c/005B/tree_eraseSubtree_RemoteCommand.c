#include "common.h"
#include "m2c_macros.h"

M2C_UNK pair_destruct_RemoteCommand(void *);
void tree_freeNode_RemoteCommand(void *, M2C_UNK);

/* Frees a node of the command map and everything below it, without balancing. */
void tree_eraseSubtree_RemoteCommand(s32 arg0, void *arg1)
{
  void *temp_a0;
  void *temp_s0;
  if (arg1 != 0)
  {
    arg1 = arg1;
    do
    {
      tree_eraseSubtree_RemoteCommand(arg0, *((void **) (((s8 *) arg1) + 0xC)));
      temp_s0 = *((void **) (((s8 *) arg1) + 8));
      pair_destruct_RemoteCommand(arg1 + 0x10);
      temp_a0 = arg1;
      arg1 = temp_s0;
      tree_freeNode_RemoteCommand(temp_a0, 1);
    }
    while (temp_s0 != 0);
  }
}
