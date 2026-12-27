#include "common.h"

s32 I3dModelData_checkHeader(u8 *);
s32 I3dNode_treeOffsetsToPointers(void *, void *);
void I3dNode_treePointersToOffsets(void *, void *);
s32 I3dModelData_buildPackets(char *);
void I3dModelData_clearPackets(void *);

/* Brings a model file into one of two states: 1 real addresses with prepared draw packets, 0 offsets as in the file;
 * returns 0 or an error code. */
s32 I3dModelData_setAddressing(u8 *h, s32 mode)
{
    s32 err;
    if (I3dModelData_checkHeader(h))
        return 3;
    if (*(s32 *)(h + 8) != 0x100001)
        return 4;
    if (*(s32 *)(h + 12) == mode)
        return 0;
    switch (mode) {
    case 0:
        I3dModelData_clearPackets(h);
        I3dNode_treePointersToOffsets(h + 16, h + 16);
        *(s32 *)(h + 12) = 0;
        break;
    case 1:
        err = I3dNode_treeOffsetsToPointers(h + 16, h + 16);
        if (err)
            return err;
        *(s32 *)(h + 12) = mode;
        I3dModelData_buildPackets((char *)h);
        break;
    }
    return 0;
}
