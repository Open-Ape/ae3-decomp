#include "common.h"
#include "m2c_macros.h"

M2C_UNK LetterOffsetMap_freeNode(void *, M2C_UNK);

/* Deletes a node of the map of letter corrections and all nodes below it. */
void LetterOffsetMap_eraseSubtree(s32 arg0, void *arg1)
{
  int new_var2;
  void *temp_s0;
  s8 *new_var;
  void *var_s1;
  var_s1 = arg1;
  if (arg1 != 0)
  {
    var_s1 = arg1;
    do
    {
      new_var = ((s8 *) var_s1) + 0xC;
      LetterOffsetMap_eraseSubtree(arg0, *((void **) new_var));
      temp_s0 = *((void **) (((s8 *) var_s1) + 8));
      LetterOffsetMap_freeNode(var_s1, 1);
      var_s1 = temp_s0;
    }
    while (new_var2 = temp_s0 != 0);
  }
}
