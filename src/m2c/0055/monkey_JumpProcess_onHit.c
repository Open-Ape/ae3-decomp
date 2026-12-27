#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);

/* Answer to a hit during a jump: without effect while the monkey is in the air, otherwise the process above decides. */
s32 monkey_JumpProcess_onHit(void *arg0) {
    return (M2C_FIELD(arg0, u8 *, 0x74) == 0) ? 0 : 3;
}
