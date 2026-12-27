#ifndef GAME_MODELS_ANIM_SIM_H
#define GAME_MODELS_ANIM_SIM_H

#include "game/types.h"

/* Table of virtual functions: AnimSim_vtable.A derived class
 * begins with AnimSim_FIELDS. */
#define AnimSim_FIELDS \
    const void *vtable;                 /* 0x00 */ \
    u8 pad04[0x8 - 0x4]; \
    void *next;                         /* 0x08 */

typedef struct AnimSim {
    AnimSim_FIELDS
} AnimSim;

#endif
