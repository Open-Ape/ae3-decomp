#include "common.h"
#include "placeholder.h"

/* Turns the use of all zones off or on again; takes effect with the next update. Nobody calls it. */
extern "C" void SceneZones_setAllOff(void* arg0, s32 arg1)
{
    FIELD(FIELD(arg0, void*, 0x0), u8, 0x28) = arg1;
}
