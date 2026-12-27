#include "common.h"

s32 Sg2SlotHandle_isValid(s32);
void *Sg2SlotHandle_getSlot();

/* Lets a sounding voice glide from its present note to another one with the given speed. */
void Sg2Slot_startPortamento(s32 arg0, s32 arg1, f32 fparg0)
{
  f32 var_f20;
  s32 temp_t7;
  s32 temp_t7_2;
  void *temp_s1;
  var_f20 = fparg0;
  temp_s1 = Sg2SlotHandle_getSlot(arg0);
  if (Sg2SlotHandle_isValid(arg0) != 0)
  {
    temp_t7 = *((s32 *) (((s8 *) temp_s1) + 0));
    if (!(temp_t7 & 0x200))
    {
      temp_t7_2 = *((s32 *) (((s8 *) temp_s1) + 0x24));
      *((s32 *) (((s8 *) temp_s1) + 0xD4)) = temp_t7_2;
      *((s32 *) (((s8 *) temp_s1) + 0)) = (s32) (temp_t7 | 0x200);
      *((s32 *) (((s8 *) temp_s1) + 0xE4)) = 0;
      *((s32 *) (((s8 *) temp_s1) + 0xD8)) = (unsigned int) temp_t7_2;
    }
    *((s32 *) (((s8 *) temp_s1) + 0xDC)) = arg1;
    if (arg1 < (*((s32 *) (((s8 *) temp_s1) + 0xD8))))
    {
      var_f20 = -var_f20;
    }
    *((f32 *) (((s8 *) temp_s1) + 0xE0)) = var_f20;
  }
}
