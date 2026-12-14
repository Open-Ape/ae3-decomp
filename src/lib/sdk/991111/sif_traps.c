/* matching device: syscall asm with argument register pins */
#include "ee_kernel_traps.h"

struct SifDmaTransfer;

CALL1(sceSifDmaStat, func_00435E80, 0x76, int, transferId)
CALL1(isceSifDmaStat, func_00435E90, -0x76, int, transferId)
CALL2(sceSifSetDma, func_00435EA0, 0x77, struct SifDmaTransfer *, transfers, int, count)
CALL2(isceSifSetDma, func_00435EB0, -0x77, struct SifDmaTransfer *, transfers, int, count)
CALL2(sceSifSetReg, func_00435EE0, 0x79, unsigned, reg, int, value)
CALL1(sceSifGetReg, func_00435EF0, 0x7a, unsigned, reg)

void sceSifStopDma(void) __asm__("func_00435DB0");
void sceSifStopDma(void)
{
    VOID_TRAP(0x6b);
}

void sceSifSetDChain(void) __asm__("func_00435EC0");
void sceSifSetDChain(void)
{
    VOID_TRAP(0x78);
}

void isceSifSetDChain(void) __asm__("func_00435ED0");
void isceSifSetDChain(void)
{
    VOID_TRAP(-0x78);
}
