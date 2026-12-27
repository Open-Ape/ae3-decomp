#ifndef GAME_PLAYER_GADGET_H
#define GAME_PLAYER_GADGET_H

/*
 * What the player's own files need of a gadget. The whole class is in include/game/gadgets/gadget.h; a file that includes that one does
 * not need this one.
 */

#include "game/player/model.h"

struct Gadget {
    void **methods;
    ModelNode *node;        /* 0x04 */
    u8 pad08[0x76 - 0x08];
    bool lost;              /* 0x76: it lies on the ground, or a monkey has it */
};

#endif
