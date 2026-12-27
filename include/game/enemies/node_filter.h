#ifndef GAME_ENEMIES_NODE_FILTER_H
#define GAME_ENEMIES_NODE_FILTER_H

#include "game/enemies/puppet.h"

/*
 * Draws only some nodes of a model and lets the others vanish: for an enemy that is destroyed while its key still flies around, or
 * that breaks into parts. At first it is switched off.
 */
struct NodeFilter {
    Puppet *puppet;                     /* 0x00 */
    s32 *nodes;                         /* 0x04: the numbers of the nodes that stay, in ascending order; belongs to the owner */
    s32 count;                          /* 0x08 */
    bool showsAll;                      /* 0x0C: switched off */
};                                      /* 0x10 */

extern "C" {
/* nodes: numbers in any order, also twice, or -1 for a node that the model does not have. The list is put in order in place. */
void NodeFilter_initialize(NodeFilter *self, Puppet *puppet, s32 *nodes, s32 count);
/* After the motion: makes all other nodes as small as a point. */
void NodeFilter_apply(NodeFilter *self);
}

#endif
