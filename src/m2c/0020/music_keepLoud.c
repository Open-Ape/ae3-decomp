#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK **D_006477E8;

/* Prevents for this frame that the music becomes softer for a sneaking player; called for every monkey that is alarmed. */
void music_keepLoud(void) {
    M2C_FIELD(D_006477E8, s8 *, 0x59) = 0;
}
