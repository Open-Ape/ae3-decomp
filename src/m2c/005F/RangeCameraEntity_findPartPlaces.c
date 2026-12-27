#include "common.h"
#include "m2c_macros.h"
s32 EntityTransform_constructFromName();

/* Looks up the places of all used parts by name in the stage: the box to enter, camera, target and two more boxes. */
void RangeCameraEntity_findPartPlaces(s32 arg0)
{
    u8 sp[0x370];
    s32 var_s1;
    void *temp_s0;

    var_s1 = 0;
    do {
        temp_s0 = (void *)(arg0 + (var_s1 * 0x2E0));
        if (M2C_FIELD(temp_s0, u8 *, 0x130) != 0) {
            (*(s128 *)(sp + 144)) = M2C_FIELD(temp_s0, s128 *, 0x140);
            (*(s128 *)(sp + 160)) = M2C_FIELD(temp_s0, s128 *, 0x150);
            EntityTransform_constructFromName(sp, &(*(s128 *)(sp + 144)), 0);
            M2C_FIELD(temp_s0, s128 *, 0x1E0) = (*(s128 *)(sp + 0));
            (*(s128 *)(sp + 320)) = M2C_FIELD(temp_s0, s128 *, 0x160);
            M2C_FIELD(temp_s0, s128 *, 0x1F0) = (*(s128 *)(sp + 16));
            (*(s128 *)(sp + 336)) = M2C_FIELD(temp_s0, s128 *, 0x170);
            M2C_FIELD(temp_s0, s128 *, 0x200) = (*(s128 *)(sp + 32));
            M2C_FIELD(temp_s0, s128 *, 0x210) = (*(s128 *)(sp + 48));
            M2C_FIELD(temp_s0, s128 *, 0x220) = (*(s128 *)(sp + 64));
            M2C_FIELD(temp_s0, s128 *, 0x230) = (*(s128 *)(sp + 80));
            M2C_FIELD(temp_s0, s128 *, 0x240) = (*(s128 *)(sp + 96));
            EntityTransform_constructFromName(&(*(s128 *)(sp + 176)), &(*(s128 *)(sp + 320)), 1);
            M2C_FIELD(temp_s0, s128 *, 0x250) = (*(s128 *)(sp + 176));
            (*(s128 *)(sp + 496)) = M2C_FIELD(temp_s0, s128 *, 0x180);
            M2C_FIELD(temp_s0, s128 *, 0x260) = (*(s128 *)(sp + 192));
            (*(s128 *)(sp + 512)) = M2C_FIELD(temp_s0, s128 *, 0x190);
            M2C_FIELD(temp_s0, s128 *, 0x270) = (*(s128 *)(sp + 208));
            M2C_FIELD(temp_s0, s128 *, 0x280) = (*(s128 *)(sp + 224));
            M2C_FIELD(temp_s0, s128 *, 0x290) = (*(s128 *)(sp + 240));
            M2C_FIELD(temp_s0, s128 *, 0x2A0) = (*(s128 *)(sp + 256));
            M2C_FIELD(temp_s0, s128 *, 0x2B0) = (*(s128 *)(sp + 272));
            EntityTransform_constructFromName(&(*(s128 *)(sp + 352)), &(*(s128 *)(sp + 496)), 1);
            M2C_FIELD(temp_s0, s128 *, 0x2C0) = (*(s128 *)(sp + 352));
            (*(s128 *)(sp + 672)) = M2C_FIELD(temp_s0, s128 *, 0x1A0);
            M2C_FIELD(temp_s0, s128 *, 0x2D0) = (*(s128 *)(sp + 368));
            (*(s128 *)(sp + 688)) = M2C_FIELD(temp_s0, s128 *, 0x1B0);
            M2C_FIELD(temp_s0, s128 *, 0x2E0) = (*(s128 *)(sp + 384));
            M2C_FIELD(temp_s0, s128 *, 0x2F0) = (*(s128 *)(sp + 400));
            M2C_FIELD(temp_s0, s128 *, 0x300) = (*(s128 *)(sp + 416));
            M2C_FIELD(temp_s0, s128 *, 0x310) = (*(s128 *)(sp + 432));
            M2C_FIELD(temp_s0, s128 *, 0x320) = (*(s128 *)(sp + 448));
            EntityTransform_constructFromName(&(*(s128 *)(sp + 528)), &(*(s128 *)(sp + 672)), 0);
            M2C_FIELD(temp_s0, s128 *, 0x330) = (*(s128 *)(sp + 528));
            (*(s128 *)(sp + 848)) = M2C_FIELD(temp_s0, s128 *, 0x1C0);
            M2C_FIELD(temp_s0, s128 *, 0x340) = (*(s128 *)(sp + 544));
            (*(s128 *)(sp + 864)) = M2C_FIELD(temp_s0, s128 *, 0x1D0);
            M2C_FIELD(temp_s0, s128 *, 0x350) = (*(s128 *)(sp + 560));
            M2C_FIELD(temp_s0, s128 *, 0x360) = (*(s128 *)(sp + 576));
            M2C_FIELD(temp_s0, s128 *, 0x370) = (*(s128 *)(sp + 592));
            M2C_FIELD(temp_s0, s128 *, 0x380) = (*(s128 *)(sp + 608));
            M2C_FIELD(temp_s0, s128 *, 0x390) = (*(s128 *)(sp + 624));
            EntityTransform_constructFromName(&(*(s128 *)(sp + 704)), &(*(s128 *)(sp + 848)), 0);
            M2C_FIELD(temp_s0, s128 *, 0x3A0) = (*(s128 *)(sp + 704));
            M2C_FIELD(temp_s0, s128 *, 0x3B0) = (*(s128 *)(sp + 720));
            M2C_FIELD(temp_s0, s128 *, 0x3C0) = (*(s128 *)(sp + 736));
            M2C_FIELD(temp_s0, s128 *, 0x3D0) = (*(s128 *)(sp + 752));
            M2C_FIELD(temp_s0, s128 *, 0x3E0) = (*(s128 *)(sp + 768));
            M2C_FIELD(temp_s0, s128 *, 0x3F0) = (*(s128 *)(sp + 784));
            M2C_FIELD(temp_s0, s128 *, 0x400) = (*(s128 *)(sp + 800));
        }
        var_s1 += 1;
    } while (var_s1 < 4);
}
