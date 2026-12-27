#include "common.h"
#include "m2c_macros.h"

/* Finishes a packet with a common setup packet: notes its last tag and moves the free place in packet memory behind it. */
s32 DrawQueue_endUnalignedPacketWithSetup(void *arg0, s32 arg1) {
    M2C_FIELD(M2C_FIELD(arg0, s32 *, 0x20), s32 *, 0x1C) = arg1;
    arg1 += 0x10;
    M2C_FIELD(M2C_FIELD(arg0, s32 *, 0x10), s32 *, 0x14) = arg1;
    return 0;
}
