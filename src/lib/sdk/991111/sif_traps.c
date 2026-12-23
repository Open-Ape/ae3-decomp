/* matching device: syscall asm with argument register pins */
#include "ee_kernel_traps.h"

struct SifDmaTransfer;

CALL1(sceSifDmaStat, 0x76, int, transferId)
CALL1(isceSifDmaStat, -0x76, int, transferId)
CALL2(sceSifSetDma, 0x77, struct SifDmaTransfer *, transfers, int, count)
CALL2(isceSifSetDma, -0x77, struct SifDmaTransfer *, transfers, int, count)
CALL2(sceSifSetReg, 0x79, unsigned, reg, int, value)
CALL1(sceSifGetReg, 0x7a, unsigned, reg)

void sceSifStopDma(void)
{
    VOID_TRAP(0x6b);
}

void sceSifSetDChain(void)
{
    VOID_TRAP(0x78);
}

void isceSifSetDChain(void)
{
    VOID_TRAP(-0x78);
}
