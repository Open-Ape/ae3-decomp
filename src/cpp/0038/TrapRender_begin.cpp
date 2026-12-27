#include "common.h"
#include "placeholder.h"

/* Empties the list at the beginning of a frame; every rope enters itself again. */
extern "C" void TrapRender_begin(void* arg0)
{
    FIELD(FIELD(arg0, void*, 0x4), s32, 0x0) = 0;
}
