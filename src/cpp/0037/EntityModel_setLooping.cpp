#include "common.h"
#include "placeholder.h"

/* Switches on or off that the animation of the model starts again when it is over. */
extern "C" void EntityModel_setLooping(void* arg0, s32 arg1)
{
    FIELD(FIELD(arg0, void*, 0x0), u8, 0x1B1) = arg1;
}
