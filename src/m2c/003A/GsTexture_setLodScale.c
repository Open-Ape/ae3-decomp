#include "common.h"

/* Sets the GS parameter L, how fast the mipmap level changes with the distance. No caller in the game. */
void GsTexture_setLodScale(u64 *p, u64 x)
{
    p[3] = (p[3] & ~(3ULL << 19)) | (x << 19);
}
