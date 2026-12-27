#ifndef GAME_ENEMIES_GENIE_WATCHER_H
#define GAME_ENEMIES_GENIE_WATCHER_H

#include "game/types.h"

/*
 * Looks out for the genie, who helps the player in the costume of the genie dancer. While she dances, everybody within her reach
 * has to dance along: an enemy goes over into the state Dance and comes back when it is over. The watcher tells the enemy both.
 */

struct GeniePart;                       /* what the genie answers when asked for "genie": game/entity/parts.h */
struct GenieWatcher;

struct GenieListener {
    /* The enemy is within reach of the dance. 0: it cannot dance now; it is asked again in the next frame. */
    virtual s32 onDanceStart(GenieWatcher *watcher);
    virtual s32 onDanceEnd(GenieWatcher *watcher);
};

/* What the genie does, as her reach shows it. */
enum GenieDance {
    GENIE_RESTS = 0,                    /* reach below 0. For a watcher also: out of reach */
    GENIE_DANCES = 1,                   /* reach from 0 up to D_0070C5B8: everybody inside dances */
    GENIE_FULL_REACH = 2                /* reach at D_0070C5B8, probably the end of the dance: nobody dances any more */
};

struct GenieWatcher {
    u32 genie[2];                       /* 0x00: an EntityHandle */
    GeniePart *part;                    /* 0x08: 0 if there is no genie */
    s32 state;                          /* 0x0C: GenieDance, as the enemy knows it */
    GenieListener *listener;            /* 0x10: or 0 */
};                                      /* 0x14 */

extern "C" {
/* Once in each frame. position: that of the enemy. */
void GenieWatcher_update(GenieWatcher *self, const u128 *position);
}

#endif
