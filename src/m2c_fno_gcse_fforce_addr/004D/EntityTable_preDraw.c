#include "common.h"

/* matching device: preserve separate end addresses with forced addressing and no global CSE. */
void EntityTable_preDraw(u8 *arg0)
{
  /* matching device: use a0 for the end pointer in the cleanup pass. */
  register void **temp_a0 asm("a0");
  void **temp_t6;
  u8 *var_s1;
  void **var_s3;
  s32 var_t5;
  /* matching device: the middle loop carries its end in t6. */
  register void **var_t6 asm("t6");
  s32 var_t6_2;
  s32 var_t7;
  void **var_s0;
  void **var_s2;
  u8 *temp_a0_2;
  void *temp_t5;
  void *temp_t6_2;
  temp_t6 = (void **)(arg0 + 0x408);
  var_s0 = (void **)(arg0 + 8);
  var_s1 = arg0;
  if (var_s0 != temp_t6)
  {
    var_s2 = var_s0;
    /* matching device: separate the first cursor and end assignments. */
    while (0)
    {
    }

    var_s3 = temp_t6;
    do
    {
      temp_t6_2 = *var_s2;
      var_t7 = 0;
      var_s2 += 1;
      /* matching device: advance the cursor before testing the object. */
      asm volatile("" : : : "memory");
      if (temp_t6_2 != 0)
      {
        var_t7 = ((u32) (*((u32 *) (((s8 *) temp_t6_2) + 0x4C)))) < 2U;
      }
      if (var_t7 & 0xFF)
      {
        (*((void (**)(void *)) (((s8 *) (*((void **) (((s8 *) temp_t6_2) + 0)))) + 0x1C)))(temp_t6_2);
      }
    }
    while (var_s2 != var_s3);
  }
  var_t6 = (void **)(var_s1 + 0x408);
  do
  {
    var_t5 = 0;
    if (var_s0 != var_t6)
    {
      var_s3 = var_t6;
      var_s2 = var_s0;
      /* matching device: limit scheduling across this point. */
      while (0) {}
      var_t6_2 = 0;
      /* matching device: materialize the pass flag before visiting slots. */
      __asm__ volatile("" : "+r"(var_t6_2));
      do
      {
        temp_t5 = *var_s2;
        var_s2 += 1;
        if (temp_t5 != 0)
        {
          if ((*((s32 *) (((s8 *) temp_t5) + 0x4C))) == 0)
          {
            *((s32 *) (((s8 *) temp_t5) + 0x4C)) = 1;
            (*((void (**)(void *)) (((s8 *) (*((void **) (((s8 *) temp_t5) + 0)))) + 0x1C)))(temp_t5);
            var_t6_2 = 1;
          }
        }
      }
      while (var_s2 != var_s3);
      var_t5 = var_t6_2;
    }
    var_t6 = (void **)(var_s1 + 0x408);
  }
  while (var_t5 != 0);
  /* matching device: end the live range of the middle loop bound. */
  __asm__ volatile("" ::: "t6");
  temp_a0 = (void **)(var_s1 + 0x408);
  /* matching device: keep the new end pointer in a0 through the test. */
  __asm__("" : "+r"(temp_a0));
  var_s1 = (u8 *)temp_a0;
  if (var_s0 != temp_a0)
  {
    do
    {
      temp_a0_2 = *var_s0;
      if (temp_a0_2 != 0)
      {
        if ((*((s32 *) (((s8 *) temp_a0_2) + 0x4C))) == 2)
        {
          if ((*((s32 *) (((s8 *) temp_a0_2) + 0x54))) == 0)
          {
            (*((void (**)(void *)) (((s8 *) (*((void **) (((s8 *) temp_a0_2) + 0)))) + 4)))(temp_a0_2);
            *var_s0 = 0;
          }
        }
      }
      var_s0 += 1;
    }
    while (var_s0 != (void **)var_s1);

  }
}
