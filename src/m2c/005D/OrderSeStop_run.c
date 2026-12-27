#include "common.h"

typedef struct {
    u128 a, b;
} Name;
void soundFilter_requestSoundStop(Name *);

/* Enters the named sound effect in the list of sounds to be stopped and ends the order. */
int OrderSeStop_run(u8 *p)
{
    Name tmp = *(Name *)(p + 80);
    soundFilter_requestSoundStop(&tmp);
    return 1;
}
