#include "common.h"
#include "m2c_macros.h"

M2C_UNK EntityStateMachine_interact(s32);
s32 MessagePipe_takeText(void *, M2C_UNK *);
extern M2C_UNK D_0071AEF0;
extern M2C_UNK D_0071AEF8;

void RangeCameraEntity_interact(void *arg0)
{
  void *temp_s1;
  temp_s1 = arg0 + 0x10D4;
  if ((*((u8 *) (((s8 *) arg0) + 0x10A0))) == 1)
  {
    EntityStateMachine_interact(*((s32 *) (((s8 *) arg0) + 0x10A8)));
  }
  if (MessagePipe_takeText(temp_s1, &D_0071AEF0) != 0)
  {
    *((u8 *) (((s8 *) arg0) + 0x10DD)) = (*((u8 *) (((s8 *) arg0) + 0x10DE)) = 1U);
  }
  else
    if (MessagePipe_takeText(temp_s1, &D_0071AEF8) != 0)
  {
    *((u8 *) (((s8 *) arg0) + 0x10DE)) = 1U;
    *((u8 *) (((s8 *) arg0) + 0x10DD)) = 0U;
  }
  if ((*((u8 *) (((s8 *) arg0) + 0x10DE))) != 0)
  {
    *((u8 *) (((s8 *) arg0) + 0xF70)) = (u8) (*((u8 *) (((s8 *) arg0) + 0x10DD)));
  }
}
