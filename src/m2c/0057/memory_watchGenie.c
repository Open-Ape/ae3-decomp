#include "common.h"
#include "game/entity/parts.h"

s128 entity_getNearestTargetPoint(Entity *, s128);
void LineHit_construct(void *, s128, s128, s32, s32, s32);
int getGenie(void);
void memory_watch(void *, s128, s128, Entity *, s128, s32);
extern s128 D_007082D0; /* "genie" */

void memory_watchGenie(void *arg0, s128 arg1, s128 arg2)
{
  u8 sp[0x30] __attribute__((aligned(16)));
  s128 temp_s3;
  Entity *entity;
  GeniePart *genie;
  entity = (Entity *)getGenie();
  *((_Bool *) (((s8 *) arg0) + 0x44)) = 0;
  if (entity != 0)
  {
    genie = entity->vtable->query(entity, D_007082D0);
    temp_s3 = entity_getNearestTargetPoint(entity, arg1);

    if (genie->radius > 0.0f)
    {
      if (genie->vtable->contains(genie, arg1) & 0xFF)
      {
        LineHit_construct(sp, arg1, temp_s3, 0, 3, 0);
        u8 hit = sp[0x2C];
        int miss = hit ^ 1;
        if (miss)
        {
          *((_Bool *) (((s8 *) arg0) + 0x44)) = 1;
        }
        else
        {
          goto block_6;
        }
      }
      else
      {
        goto block_6;
      }
    }
    else
    {
      block_6:
      memory_watch(arg0, arg1, arg2, entity, temp_s3, 5);

    }
  }
}
