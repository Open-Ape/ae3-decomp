#include "common.h"
#include "m2c_macros.h"

/* Closes a packet opened with DrawQueue_beginUnalignedPlainPacket; 16 bytes for a linking tag stay free at its end. */
s32 DrawQueue_endUnalignedPlainPacket(void *arg0, u8 *arg1) {
    M2C_FIELD(M2C_FIELD(arg0, void **, 0x20), void **, 0xC) = arg1;
    arg1 += 0x10;
    M2C_FIELD(M2C_FIELD(arg0, void **, 0x10), void **, 0x14) = arg1;
    return 0;
}
