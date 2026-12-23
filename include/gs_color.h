#ifndef GS_COLOR_H
#define GS_COLOR_H

/* Color: a color as the sprites and texts store it, for C and C++. func_003B11D0 packs it for the RGBAQ register of the
   GS: red, green, blue and alpha with 8 bits each, then the float Q in the upper half. The Japanese version, which is
   older, stores all 64 bits. The later versions store the lower half only. */

#include "common.h"

#ifdef VERSION_SCPS_15096
typedef u64 Color;
#else
typedef u32 Color;
#endif

#endif
