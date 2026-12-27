#include "common.h"

typedef struct { s32 f0; s32 rest[5]; } Entry;
extern Entry D_00746EC0[];

s32 sg2_getMasterVolume(s32 index) { return D_00746EC0[index].f0; }
