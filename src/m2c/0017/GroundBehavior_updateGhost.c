#include "common.h"
#include "m2c_macros.h"

M2C_UNK Puppet_show(void *, M2C_UNK);
struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);
M2C_UNK Puppet_update(void *);
extern f32 game_pictureTime;

/* Updates the ghost puppet until the key is gone or the timer runs out, then hides it and requests removal. */
s32 GroundBehavior_updateGhost(void *arg0)
{
  f32 temp_f1;
  s8 *new_var;
  void **temp_a0;
  void *temp_t6;
  M2C_UNK (*new_var2)(void **, M2C_UNK);
  temp_t6 = *((void **) (((s8 *) arg0) + 8));
  temp_f1 = (*((f32 *) (((s8 *) temp_t6) + 0xC0))) - game_pictureTime;
  *((f32 *) (((s8 *) temp_t6) + 0xC0)) = temp_f1;
  new_var = ((s8 *) temp_t6) + 0x14;
  if (((*((u8 *) (((s8 *) temp_t6) + 0x6A4))) != 0) || (temp_f1 < 0.0f))
  {
    if (temp_f1)
    {
      Puppet_show(*((void **) new_var), 0);
      temp_a0 = *((void ***) (((s8 *) (*((void **) (((s8 *) arg0) + 8)))) + 8));
      new_var2 = *((M2C_UNK (**)(void **, M2C_UNK)) (((s8 *) (*temp_a0)) + 0x20));
      new_var2(temp_a0, 1);
    }
    else
    {
      Puppet_show(*((void **) new_var), 0);
      temp_a0 = *((void ***) (((s8 *) (*((void **) (((s8 *) arg0) + 8)))) + 8));
      new_var2 = *((M2C_UNK (**)(void **, M2C_UNK)) (((s8 *) (*temp_a0)) + 0x20));
      new_var2(temp_a0, 1);
    }
  }
  else
  {
    Puppet_update(*((void **) new_var));
  }
  return 0;
}
