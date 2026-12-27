#include "common.h"
#include "m2c_macros.h"

typedef struct { s128 lo, hi; } Name;
s32 *_Znwj(M2C_UNK);
void CinemaState_construct();
void ProcessList_begin();
void ProcessList_end();
void ProcessList_update();
void ProcessList_draw();
void ProcessList_interact();
void ProcessList_step();
void *LoadScreen_create(s32);
void *createStageSceneAt(Name *, Name *);
extern s32 *D_006A5A98;
extern Name D_006C5140;
extern Name D_006C5160;

/* Runs one frame of the film mode; when no step is left it returns the next scene, the travel station at the place
 * player_cinema2, otherwise 0. */
s32 CinemaScene_update(u8 *arg0)
{
  Name first, second;

  s32 *temp_v0;
  s32 *var_s0;
  s32 var_v0;
  var_s0 = (s32 *)(arg0 + 8);
  ProcessList_begin(var_s0);

  ProcessList_update(var_s0);
  ProcessList_draw(var_s0);
  ProcessList_interact(var_s0);
  ProcessList_step(var_s0);
  ProcessList_end(var_s0);

  if (D_006A5A98 == 0)
  {
    temp_v0 = _Znwj(0x14);
    var_s0 = temp_v0;
    CinemaState_construct(temp_v0);
    D_006A5A98 = var_s0;
    /* matching device: end the allocation block before reloading the singleton. */
    do { } while (0);
  }
  var_v0 = 0;
  if ((*D_006A5A98) == 0)
  {
    first.lo = D_006C5140.lo;
    first.hi = D_006C5140.hi;
    second.lo = D_006C5160.lo;
    second.hi = D_006C5160.hi;
#ifdef VERSION_SCPS_15096
    var_v0 = (s32)createStageSceneAt(&second, &first);
#else
    var_v0 = (s32)LoadScreen_create((s32)createStageSceneAt(&first, &second));
#endif
  }
  return var_v0;
}
