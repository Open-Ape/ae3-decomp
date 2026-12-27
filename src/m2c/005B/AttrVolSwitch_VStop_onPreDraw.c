#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK (*ShotLauncher_vtable)(M2C_UNK **, M2C_UNK);

/* Does nothing before drawing while the volume stands still. */
void AttrVolSwitch_VStop_onPreDraw(void) {

}
