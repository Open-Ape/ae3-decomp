#include "common.h"
#include "game/entity/parts.h"

extern "C" {
extern u128 D_007067D0; /* "genie" */
extern f32 D_0070C5B8;
Entity *getGenie(void);
}

/* Returns how many seconds the genie has been dancing, or -1 if she is not there or her ten seconds are over. */
extern "C" f32 monkeyDance_getGenieTime(void)
{
    Entity *genie = getGenie();
    f32 v;

    if (genie == 0)
        return -1.0f;
    v = ((GeniePart *)genie->query(D_007067D0))->radius;
    return v < D_0070C5B8 ? v : -1.0f;
}
