#include "common.h"

extern u8 D_006980FC;

/* Keeps all new sounds from starting, for example while an area is taken down and its objects are deleted. */
extern "C" void soundFilter_setAllMuted(s32 arg0)
{
    D_006980FC = arg0;
}
