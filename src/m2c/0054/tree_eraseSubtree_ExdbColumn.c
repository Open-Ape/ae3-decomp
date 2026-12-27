#include "common.h"
#include "m2c_macros.h"

M2C_UNK string_destruct(void *);
void tree_freeNode_ExdbColumn(void *arg1, M2C_UNK);

/* Frees a branch of the map from column name to column record in the reader for exdb files; called when the map is
 * emptied. */
void tree_eraseSubtree_ExdbColumn(s32 arg0, void *arg1)
{
  void *temp_s0;
  void *temp_a0;
  void *var_s1;
  var_s1 = arg1;
  if (arg1 != 0)
  {
    if (var_s1)
    {
    }
    else
    {
      var_s1 = arg1;
    }
    do
    {
      tree_eraseSubtree_ExdbColumn(arg0, *((void **) (((s8 *) var_s1) + 0xC)));
      temp_s0 = *((void **) (((s8 *) var_s1) + 8));
      string_destruct(var_s1 + 0x10);
      temp_a0 = var_s1;
      var_s1 = temp_s0;
      tree_freeNode_ExdbColumn(temp_a0, 1);
    }
    while (temp_s0 != 0);
  }
}
