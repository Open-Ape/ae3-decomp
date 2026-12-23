#ifndef DROPPED_GADGET_H
#define DROPPED_GADGET_H

/* The two gadgets that can lie on the ground for a monkey to pick up: the player's net and club. func_00317140 tells
   which one lies there, and the object for the one that a monkey carries (func_00315464) begins with the number.

   The names rest on the texts that go with the numbers: "drop_net_monkey" and the model "gm_b_net", "drop_clb_monkey"
   and the model "gm_b_clb". The Japanese version, which is older, has no number for nothing and counts from zero. */

#include "common.h"

#ifdef VERSION_SCPS_15096
enum { DROPPED_CLUB, DROPPED_NET };
#else
enum { DROPPED_NOTHING, DROPPED_CLUB, DROPPED_NET };
#endif

/* What is known about one of the two: D_00696CA0 is for the net, D_00696CD0 for the club. The names of the members are
   inferred from func_0057BA00, which brings them up to date, and from its callers. */
typedef struct DroppedGadget {
    s32 gadget;    /* another number for the same two, in all versions: 1 the club, 2 the net */
    u8 waits;      /* set for the first two seconds of a stage: until then nothing lies there */
    u8 known;      /* set while the rest is up to date */
    s32 lies;      /* what func_0021D898 finds near its place; 0 if the gadget does not lie there */
    s128 position;
    s128 unk20;    /* a second vector from the object of the gadget */
} DroppedGadget;

#ifdef __cplusplus
extern "C" {
#endif
extern DroppedGadget D_00696CA0, D_00696CD0;
void func_0057BA00(DroppedGadget *);
#ifdef __cplusplus
}
#endif

#endif
