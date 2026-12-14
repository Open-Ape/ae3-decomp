/* matching device: syscall asm with argument register pins */
#include "common.h"
#include "ee_kernel_traps.h"

CALL1(createEventFlag, func_00435BE0, 0x50, const void *, parameters)
CALL1(deleteEventFlag, func_00435BF0, 0x51, int, id)
CALL2(setEventFlag, func_00435C00, 0x52, int, id, u32, bits)
/* The interrupt entry uses the negative service number in this binary. */
CALL2(iSetEventFlag, func_00435C10, -0x53, int, id, u32, bits)
