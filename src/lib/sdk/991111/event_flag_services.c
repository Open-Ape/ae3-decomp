/* matching device: syscall asm with argument register pins */
#include "common.h"
#include "ee_kernel_traps.h"

CALL1(RFU080_CreateEventFlag, 0x50, const void *, parameters)
CALL1(RFU081_DeleteEventFlag, 0x51, int, id)
CALL2(RFU082_SetEventFlag, 0x52, int, id, u32, bits)
/* The interrupt entry uses the negative service number in this binary. */
CALL2(RFU083_iSetEventFlag, -0x53, int, id, u32, bits)
