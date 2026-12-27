#include "common.h"
#include "placeholder.h"

/* Switches the debug text of this one model on or off; the huge specter does it for its third model. */
extern "C" void EntityModel_setDebugTextOn(void* arg0, s32 arg1)
{
    FIELD(FIELD(arg0, void*, 0x0), u8, 0x1B0) = arg1;
}
