/* matching device: -fno-schedule-insns for instruction scheduling and register allocation. */
#include "common.h"

typedef struct {
    u128 *data;
    u32 count;
} Buf;

char *I3dRoot_getPacketBuffer(void *p);

/* Fills the space for the DMA chains of a model with zeros before the model is converted back into its file form,
 * which never happens in this game. */
s32 I3dModelData_clearPackets(u8 *o) {
    Buf *b = *(Buf **)I3dRoot_getPacketBuffer(o + 0x10);
    u32 n = b->count;
    u128 *p = b->data;
    u32 i;

    for (i = 0; i < n; i++) {
        p[i] = 0;
    }
    return 0;
}
