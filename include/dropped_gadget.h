#ifndef DROPPED_GADGET_H
#define DROPPED_GADGET_H

/* The two gadgets that can lie on the ground for a monkey to pick up: the player's net and club. droppedGadget_getKind tells
   which one lies there, and the object for the one that a monkey carries (MonkeyGadget_construct) begins with the number.

   The names rest on the texts that go with the numbers: "drop_net_monkey" and the model "gm_b_net", "drop_clb_monkey"
   and the model "gm_b_clb". The Japanese version, which is older, has no number for nothing and counts from zero.

   The functions around it are in src/game/monkeys/carry_gadget.cpp. */

#include "common.h"

#ifdef VERSION_SCPS_15096
enum { DROPPED_CLUB, DROPPED_NET };
#else
enum { DROPPED_NOTHING, DROPPED_CLUB, DROPPED_NET };
#endif

/* What is known about one of the two: D_00696CA0 is for the net, D_00696CD0 for the club. droppedGadget_lookUp brings it up to
   date. */
typedef struct DroppedGadget {
    s32 gadget;    /* another number for the same two, in all versions: 1 the club, 2 the net (GADGET_CLUB, GADGET_NET) */
    u8 waits;      /* set for the first two seconds of a stage: until then nothing lies there */
    u8 known;      /* set while the rest is up to date */
    s32 lies;      /* the triangle of the mesh on which it lies; 0 if it does not lie where monkeys can go */
    s128 position; /* its place on the mesh */
    s128 seenAt;   /* the first point that the player gives for it: monkeys look at this one and run to it */
} DroppedGadget;

#ifdef __cplusplus
extern "C" {
#endif
extern DroppedGadget D_00696CA0, D_00696CD0;
void droppedGadget_lookUp(DroppedGadget *self);
#ifdef __cplusplus
}
#endif

#endif
