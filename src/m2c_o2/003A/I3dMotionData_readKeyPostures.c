#include "common.h"

typedef struct { u8 pad[0x10]; u16 flags; } Header;

void I3dMotionData_readTwoPostures(void *, u8 *, u8 *, Header *, u32);
void I3dMotionData_readPosture(u8 *, u8 *, Header *);

/* Reads what is needed between two keys of a motion: both postures, and for smooth transitions also two control
 * postures. */
void I3dMotionData_readKeyPostures(void *arg, u8 *out, u8 *input, Header *h, u32 flags)
{
    I3dMotionData_readTwoPostures(arg, out, input, h, flags);
    if (flags & 0x222) {
        s32 mode = (h->flags & 2) != 0;
        I3dMotionData_readPosture(out + 0x30, mode ? input + 8 : input + 12, h);
        I3dMotionData_readPosture(out + 0x60, mode ? input + 4 : input + 6, h);
    }
}
