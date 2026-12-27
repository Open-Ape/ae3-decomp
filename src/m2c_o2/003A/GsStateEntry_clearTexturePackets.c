#include "common.h"

s32 gsPacket_clearTexture(s32);

typedef struct {
    u8 pad0[0x10];
    s32 *unk10;
    s32 *unk14;
    u8 pad18[0x10];
    u32 unk28;
} Obj003AFB90;

/* Writes empty texture settings for all used textures of a drawing state; called when they do not fit into video
 * memory together. */
s32 GsStateEntry_clearTexturePackets(Obj003AFB90 *arg0) {
    u32 i = 0;
    u32 n = arg0->unk28;

    for (; i < n; i++) {
        if (arg0->unk14[i] != 0) {
            gsPacket_clearTexture(arg0->unk10[i]);
        }
    }
    return 0;
}
