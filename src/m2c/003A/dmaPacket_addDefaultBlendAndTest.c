#include "common.h"

void *dmaPacket_addBlendMode();

/* Appends the settings that each frame begins with: mixing by alpha, transparent points are skipped, depth test
 * greater or equal. */
void * dmaPacket_addDefaultBlendAndTest(void *arg0) {
    return dmaPacket_addGsRegister(dmaPacket_addBlendMode(arg0, 0x10), 0x47, 0x5000D);
}
