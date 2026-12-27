#include "common.h"
#include "game/enemies/Elephant_MonkeyRider.h"

/* Begins the state Unused of a riding monkey: sets its timer to 0.1 seconds. */
s32 Elephant_MonkeyRider_enterUnused(Elephant_MonkeyRider *self) {
    self->unknown_10 = 0.1f;
    return 0;
}
