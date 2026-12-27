#include "common.h"
#include "m2c_macros.h"

M2C_UNK RangeCameraEntityPart_updateActive(void *);

/* Sorts the 20 place names at the end of the settings into the four parts of a range camera and marks the parts that
 * are used. */
void RangeCameraEntitySettings_copyPartNames(void *arg0) {
    s32 var_s3;

    M2C_FIELD(arg0, s128 *, 0xE0) = M2C_FIELD(arg0, s128 *, 0xC50);
    M2C_FIELD(arg0, s128 *, 0xF0) = M2C_FIELD(arg0, s128 *, 0xC60);
    M2C_FIELD(arg0, s128 *, 0x100) = M2C_FIELD(arg0, s128 *, 0xC70);
    M2C_FIELD(arg0, s128 *, 0x110) = M2C_FIELD(arg0, s128 *, 0xC80);
    M2C_FIELD(arg0, s128 *, 0x120) = M2C_FIELD(arg0, s128 *, 0xC90);
    M2C_FIELD(arg0, s128 *, 0x130) = M2C_FIELD(arg0, s128 *, 0xCA0);
    M2C_FIELD(arg0, s128 *, 0x140) = M2C_FIELD(arg0, s128 *, 0xCB0);
    M2C_FIELD(arg0, s128 *, 0x150) = M2C_FIELD(arg0, s128 *, 0xCC0);
    M2C_FIELD(arg0, s128 *, 0x160) = M2C_FIELD(arg0, s128 *, 0xCD0);
    M2C_FIELD(arg0, s128 *, 0x170) = M2C_FIELD(arg0, s128 *, 0xCE0);
    M2C_FIELD(arg0, s128 *, 0x3C0) = M2C_FIELD(arg0, s128 *, 0xCF0);
    M2C_FIELD(arg0, s128 *, 0x3D0) = M2C_FIELD(arg0, s128 *, 0xD00);
    M2C_FIELD(arg0, s128 *, 0x3E0) = M2C_FIELD(arg0, s128 *, 0xD10);
    M2C_FIELD(arg0, s128 *, 0x3F0) = M2C_FIELD(arg0, s128 *, 0xD20);
    M2C_FIELD(arg0, s128 *, 0x400) = M2C_FIELD(arg0, s128 *, 0xD30);
    M2C_FIELD(arg0, s128 *, 0x410) = M2C_FIELD(arg0, s128 *, 0xD40);
    M2C_FIELD(arg0, s128 *, 0x420) = M2C_FIELD(arg0, s128 *, 0xD50);
    M2C_FIELD(arg0, s128 *, 0x430) = M2C_FIELD(arg0, s128 *, 0xD60);
    M2C_FIELD(arg0, s128 *, 0x440) = M2C_FIELD(arg0, s128 *, 0xD70);
    M2C_FIELD(arg0, s128 *, 0x450) = M2C_FIELD(arg0, s128 *, 0xD80);
    M2C_FIELD(arg0, s128 *, 0x6A0) = M2C_FIELD(arg0, s128 *, 0xD90);
    M2C_FIELD(arg0, s128 *, 0x6B0) = M2C_FIELD(arg0, s128 *, 0xDA0);
    M2C_FIELD(arg0, s128 *, 0x6C0) = M2C_FIELD(arg0, s128 *, 0xDB0);
    M2C_FIELD(arg0, s128 *, 0x6D0) = M2C_FIELD(arg0, s128 *, 0xDC0);
    M2C_FIELD(arg0, s128 *, 0x6E0) = M2C_FIELD(arg0, s128 *, 0xDD0);
    M2C_FIELD(arg0, s128 *, 0x6F0) = M2C_FIELD(arg0, s128 *, 0xDE0);
    M2C_FIELD(arg0, s128 *, 0x700) = M2C_FIELD(arg0, s128 *, 0xDF0);
    M2C_FIELD(arg0, s128 *, 0x710) = M2C_FIELD(arg0, s128 *, 0xE00);
    M2C_FIELD(arg0, s128 *, 0x720) = M2C_FIELD(arg0, s128 *, 0xE10);
    M2C_FIELD(arg0, s128 *, 0x730) = M2C_FIELD(arg0, s128 *, 0xE20);
    M2C_FIELD(arg0, s128 *, 0x980) = M2C_FIELD(arg0, s128 *, 0xE30);
    M2C_FIELD(arg0, s128 *, 0x990) = M2C_FIELD(arg0, s128 *, 0xE40);
    M2C_FIELD(arg0, s128 *, 0x9A0) = M2C_FIELD(arg0, s128 *, 0xE50);
    M2C_FIELD(arg0, s128 *, 0x9B0) = M2C_FIELD(arg0, s128 *, 0xE60);
    M2C_FIELD(arg0, s128 *, 0x9C0) = M2C_FIELD(arg0, s128 *, 0xE70);
    M2C_FIELD(arg0, s128 *, 0x9D0) = M2C_FIELD(arg0, s128 *, 0xE80);
    M2C_FIELD(arg0, s128 *, 0x9E0) = M2C_FIELD(arg0, s128 *, 0xE90);
    M2C_FIELD(arg0, s128 *, 0x9F0) = M2C_FIELD(arg0, s128 *, 0xEA0);
    M2C_FIELD(arg0, s128 *, 0xA00) = M2C_FIELD(arg0, s128 *, 0xEB0);
    M2C_FIELD(arg0, s128 *, 0xA10) = M2C_FIELD(arg0, s128 *, 0xEC0);
    for (var_s3 = 0; var_s3 < 4; var_s3++) {
        RangeCameraEntityPart_updateActive((u8 *)arg0 + var_s3 * 0x2E0 + 0xD0);
    }
}
