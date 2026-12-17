#include "common.h"

s32 func_003439A0();
extern f32 D_00635488;

/* matching device: disable interblock scheduling for the threshold check. */
s32 func_00595304(void *arg0)
{
  /* matching device: separate the initial condition from the prologue. */
  while (0) {}
  f32 temp_f0;
  /* matching device: hold both possible thresholds in f2. */
  register f32 var_f2 asm("$f2");
  s32 temp_s1;
  s32 temp_t7;
  /* matching device: reuse the comparison register for the result. */
  register s32 var_t6 asm("t6");
  void *temp_a0;
  s32 var_s2 = 0;
  temp_a0 = *((void **) (((s8 *) arg0) + 4));
  /* matching device: limit scheduling across this point. */
  while (0) {}
  {
    /* matching device: keep the mode in t7 for both tests. */
    register s32 staged asm("t7") = *((s32 *) (((s8 *) temp_a0) + 0x84C));
    /* matching device: consume the pinned mode before branching. */
    asm("" : "+r"(staged));
    temp_t7 = staged;
  }
  temp_s1 = temp_t7 == 2;
  var_t6 = temp_t7 == 3;
  if (temp_s1 || var_t6)
  {
    s32 active = func_003439A0(temp_a0, 9);
    var_t6 = 1;
    var_f2 = 0.4f;

    if (!active) goto block_6;
    var_s2 = 1;
    if (temp_s1 == 0)
    {
      var_f2 = 0.55f;
      /* matching device: retain the alternate threshold in f2. */
      asm("" : "+f"(var_f2));
    }
    temp_f0 = (*((f32 *) (((s8 *) arg0) + 0x60))) + D_00635488;
    *((f32 *) (((s8 *) arg0) + 0x60)) = temp_f0;
    if (!(var_f2 <= temp_f0))
    {
      goto block_6;
    }
  }
  else
  {
    block_6:
    if (var_s2 == 0)
    {
      *((f32 *) (((s8 *) arg0) + 0x60)) = 0.0f;
    }

    var_t6 = 0;
    /* matching device: keep the zero result in t6 until the shared exit. */
    asm("" : "+r"(var_t6));
  }
  return var_t6;
}
