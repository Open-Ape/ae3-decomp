#include "common.h"
#include "m2c_macros.h"

s32 (***DebugMenuItems_get(s32, s32))(M2C_UNK);
M2C_UNK zak_gnd_Machine_dispatch(s32, M2C_UNK);

/* After the closing dance animation, requests hover or idle according to the enemy's flight flag. */
void GroundContinuation_ResumeAfterDance_run(s32 arg0, s32 arg1, void *arg2)
{
  zak_gnd_Machine_dispatch(arg1, (!((*((u8 *) (((s8 *) (*((void **) (arg2 + 8)))) + 0xB6))) == 0)) ? (0xA) : (0xB));
}
