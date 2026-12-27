#include "common.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);
s32 MonkeyMotion_isOver(s32);

/* Last step of the attack in flight: waits until the landing motion has ended, which ends the attack. */
s32 monkey_HoverProcess_land(s32 arg0) {
    return (MonkeyMotion_isOver(arg0 + 0x178) == 0) ? 0 : 2;
}
