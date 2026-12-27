#include "common.h"
#include "cinema_clock.h"


/* 1 if the film has no sound effect yet; decides whether the sound screen asks about existing sounds. */
s32 studioKeeper_hasNoSounds(s8 **self)
{
    s32 i = 0;
    s32 result;
    for (;;) {
        if (i >= D_006A59F8->frames) {
            result = 1;
            /* matching device: keep the success value before the shared return. */
            asm("" : "+r"(result));
done:
            return result;
        }
        if (self[3][i++]) {
            result = 0;
            goto done;
        }
        /* matching device: preserve the separate back edge on an empty slot. */
        asm("");
    }
}
