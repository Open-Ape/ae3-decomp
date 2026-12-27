#include "common.h"
#include "m2c_macros.h"

M2C_UNK mgsStatus_initTrack();
extern M2C_UNK D_006F9E90;
extern M2C_UNK D_006F9E98;
extern M2C_UNK D_006F9EA0;
extern M2C_UNK D_006F9EB0;
extern M2C_UNK D_006F9EB8;
extern M2C_UNK D_006F9EC0;
extern M2C_UNK D_006F9ED0;
extern M2C_UNK D_006F9EE0;
extern M2C_UNK D_006F9EF0;
extern M2C_UNK D_006F9F00;
extern M2C_UNK D_006F9F10;
extern M2C_UNK D_006F9F20;
extern M2C_UNK D_006F9F30;
extern M2C_UNK D_006F9F40;
extern M2C_UNK D_006F9F50;
extern M2C_UNK D_006F9F60;
extern M2C_UNK D_006F9F70;
extern M2C_UNK D_006F9F80;
extern M2C_UNK D_006F9F90;
extern M2C_UNK D_006F9FA0;
extern M2C_UNK D_006F9FB0;

/* Looks up the pictures, buttons and digits of the four weapons after the layout is loaded. */
void mgsStatus_findWeaponTracks(M2C_UNK **arg0, void *arg1) {
    mgsStatus_initTrack(arg1, arg0, &D_006F9E90, 1);
    mgsStatus_initTrack(arg1 + 0x10, arg0, &D_006F9E98, 1);
    mgsStatus_initTrack(arg1 + 0x20, arg0, &D_006F9EA0, 1);
    mgsStatus_initTrack(arg1 + 0x30, arg0, &D_006F9EB0, 1);
    mgsStatus_initTrack(arg1 + 0x40, arg0, &D_006F9EB8, 1);
    mgsStatus_initTrack(arg1 + 0x50, arg0, &D_006F9EC0, 1);
    mgsStatus_initTrack(arg1 + 0x60, arg0, &D_006F9ED0, 1);
    mgsStatus_initTrack(arg1 + 0x70, arg0, &D_006F9EE0, 1);
    mgsStatus_initTrack(arg1 + 0x80, arg0, &D_006F9EF0, 1);
    mgsStatus_initTrack(arg1 + 0x90, arg0, &D_006F9F00, 1);
    mgsStatus_initTrack(arg1 + 0xA0, arg0, &D_006F9F10, 1);
    mgsStatus_initTrack(arg1 + 0xB0, arg0, &D_006F9F20, 1);
    mgsStatus_initTrack(arg1 + 0xF0, arg0, &D_006F9F30, 0xA);
    mgsStatus_initTrack(arg1 + 0x100, arg0, &D_006F9F40, 0xB);
    mgsStatus_initTrack(arg1 + 0x110, arg0, &D_006F9F50, 0xA);
    mgsStatus_initTrack(arg1 + 0x120, arg0, &D_006F9F60, 0xA);
    mgsStatus_initTrack(arg1 + 0x130, arg0, &D_006F9F70, 0xB);
    mgsStatus_initTrack(arg1 + 0x140, arg0, &D_006F9F80, 0xA);
    mgsStatus_initTrack(arg1 + 0x150, arg0, &D_006F9F90, 0xA);
    mgsStatus_initTrack(arg1 + 0x160, arg0, &D_006F9FA0, 0xB);
    mgsStatus_initTrack(arg1 + 0x170, arg0, &D_006F9FB0, 0xA);
    M2C_FIELD(arg1, s32 *, 0x180) = -1;
}
