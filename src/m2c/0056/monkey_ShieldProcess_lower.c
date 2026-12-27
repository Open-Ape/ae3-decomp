#include "common.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);
s32 MonkeyMotion_isOver(s32);

/* Last step of the shield action: waits until the monkey has taken its shield down. */
s32 monkey_ShieldProcess_lower(s32 arg0) {
    return (MonkeyMotion_isOver(arg0 + 0x14) == 0) ? 0 : 2;
}
