#include "common.h"
#include "m2c_macros.h"
s32 MGSPlayerBody_reactToHit();
typedef struct { s128 lo, hi; } Name;
f32 MGSPlayerBody_playMotion(void *, const Name *, f32, f32);
extern const f32 game_pictureTime;
extern Name D_006FDAE0;
extern M2C_UNK MGSPlayerBody_stateCrawl;

/* State of the player: lowers the banana gun while lying down and goes back to crawling. */
void MGSPlayerBody_stateLowerGunCrawling(void *arg0)
{
  /* The field update and comparison suggest a progress value and duration. */
  f32 progress;
  Name name;
  f32 duration;
  s32 flags;
  s32 updatedFlags;
  if ((M2C_FIELD(arg0, f32 *, 0x71C)) == 0.0f)
  {
    name = D_006FDAE0;
    duration = MGSPlayerBody_playMotion(arg0, &name, 1.0f, 0.0f);
    /* matching device: constrain scheduling at this use. */
    __asm__ volatile("" : : "r"(arg0));
    M2C_FIELD(arg0, f32 *, 0x72C) = duration;
    /* matching device: keep the intermediate result store. */
    asm("" : "+r"(arg0));
    M2C_FIELD(arg0, f32 *, 0x72C) = (f32) (duration - game_pictureTime);
  }
  flags = M2C_FIELD(arg0, s32 *, 0x6F4);
  M2C_FIELD(arg0, s32 *, 0x700) = 7;
  if (flags & 0x01000000)
  {
    M2C_FIELD(arg0, s32 *, 0x6F4) = (s32) (flags | 0x40000000);
  }
  M2C_FIELD(arg0, s32 *, 0x6F4) = (s32) ((M2C_FIELD(arg0, s32 *, 0x6F4)) | 0x20);
  if (MGSPlayerBody_reactToHit(arg0) != 0)
  {
    M2C_FIELD(arg0, s32 *, 0x6F4) = (s32) ((M2C_FIELD(arg0, s32 *, 0x6F4)) & 0xBFFFFFFF);
  }
  else
  {
    updatedFlags = M2C_FIELD(arg0, s32 *, 0x6F4);
    M2C_FIELD(arg0, f32 *, 0x71C) = (f32) ((M2C_FIELD(arg0, f32 *, 0x71C)) + game_pictureTime);
    if (updatedFlags & 0x01800000)
    {
      M2C_FIELD(arg0, s32 *, 0x6F4) = (s32) (updatedFlags | 0x1008);
    }
    progress = M2C_FIELD(arg0, f32 *, 0x71C);
    if ((M2C_FIELD(arg0, f32 *, 0x72C)) <= progress)
    {
      M2C_FIELD(arg0, s32 *, 0x6F4) = (s32) (((M2C_FIELD(arg0, s32 *, 0x6F4)) | 0x10) & 0xBFFFFFFF);
      M2C_FIELD(arg0, f32 *, 0x71C) = 0.0f;
      *((M2C_UNK **) (((s8 *) arg0) + 0x740)) = &MGSPlayerBody_stateCrawl;
    }
  }
}
