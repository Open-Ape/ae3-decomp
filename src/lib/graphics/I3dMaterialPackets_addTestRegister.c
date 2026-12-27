#include "common.h"

/* Append a GS TEST_1 register write (alpha, destination alpha and depth test)
   for a material when it changes any default. Returns the next free packet slot. */

typedef struct Material {
    u8 pad0[0x10];
    f32 alphaReference;
    u8 pad14[0x18];
    u8 alphaFail;
    u8 alphaTest;
    u8 pad2E;
    u8 depthTest;
    u8 pad30[3];
    u8 alphaNeverFail;
    u8 pad34;
    u8 destinationTest;
} Material;

#define GS_TEST_1 0x47
#define GS_SET_TEST(ate, atst, aref, afail, date, datm, zte, ztst)                      \
    ((u64)(ate) | ((u64)(atst) << 1) | ((u64)(aref) << 4) | ((u64)(afail) << 12) |      \
     ((u64)(date) << 14) | ((u64)(datm) << 15) | ((u64)(zte) << 16) | ((u64)(ztst) << 17))

extern u8 D_0069A4A0[];
s32 gs_getAlphaFailMode(u32 mode);

void *I3dMaterialPackets_addTestRegister(u64 *packet, Material *material)
{
    s32 afail = 0;
    s32 changed = 0;
    s32 aref = 0;
    s32 atst = 1;
    s32 ate = 0;
    s32 ztst = 2;
    s32 datm = 0;
    s32 date = 0;

    if (material->alphaNeverFail) {
        ate = 1;
        afail = gs_getAlphaFailMode(material->alphaNeverFail);
        atst = 0;
        changed = 1;
    } else if (material->alphaTest) {
        ate = 1;
        atst = D_0069A4A0[material->alphaTest];
        aref = (s32)(material->alphaReference * 128.0f);
        if (aref < 0) aref = 0;
        if (aref > 255) aref = 255;
        afail = gs_getAlphaFailMode(material->alphaFail);
        changed = 1;
    }

    switch (material->destinationTest) {
    case 1:
        break;
    case 2:
        date = 0;
        changed = 1;
        break;
    case 9:
        date = 1;
        datm = 1;
        changed = 1;
        break;
    case 10:
        date = 1;
        datm = 0;
        changed = 1;
        break;
    }

    switch (material->depthTest) {
    case 1:
        ztst = 0;
        changed = 1;
        break;
    case 2:
        ztst = 1;
        changed = 1;
        break;
    case 19:
        ztst = 3;
        changed = 1;
        break;
    case 20:
        ztst = 2;
        changed = 1;
        break;
    case 0:
    case 3:
        break;
    }

    if (changed) {
        packet[0] = GS_SET_TEST(ate, atst, aref, afail, date, datm, 1, ztst);
        packet[1] = GS_TEST_1;
        packet += 2;
    }
    return packet;
}
