#include "common.h"

typedef union {
    u64 half[2];
    u32 word[4];
} Tag;

typedef struct {
    u32 addr;
    u32 qwc;
    u32 reserved;
    u32 kind;
} VifSource;

/* Raw V4-32 data needs a VIF UNPACK, while a command stream supplies its own. */
Tag *I3dVertexStream_addToPacket(const VifSource *src, Tag *tag, u32 offset, u8 relative)
{
    if (src->addr != 0) {
        switch (src->kind) {
        case 0: {
            u32 addr = src->addr << 4 >> 4;
            u16 qwc = src->qwc;
            u32 unpack;
            if (relative)
                unpack = (offset | (src->qwc << 16)) | 0x6c008000;
            else
                unpack = (offset | (src->qwc << 16)) | 0x6c000000;
            u64 vif = (u64)unpack << 32;
            vif |= 0x01000101;
            tag->half[1] = vif;
            u64 dma = (u64)addr << 32;
            dma |= 0x30000000;
            dma |= qwc;
            tag->half[0] = dma;
            tag++;
            break;
        }
        case 1: {
            u64 dma = (u64)(src->addr << 4 >> 4) << 32;
            dma |= 0x30000000;
            dma |= (u16)src->qwc;
            tag->half[0] = dma;
            tag->half[1] = 0x01000101;
            tag++;
            break;
        }
        }
    }
    return tag;
}
