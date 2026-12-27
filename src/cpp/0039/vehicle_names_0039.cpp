#include "common.h"

struct Name { s128 lo, hi; };

extern "C" {
extern const Name D_0071F600, D_0071F620, D_0071F640, D_0071F660, D_0071F680;
extern const Name D_0071F6A0, D_0071F6C0, D_0071F6E0, D_0071F700, D_0071F720;
extern const Name D_0071F740, D_0071F760, D_0071F780, D_0071F7A0, D_0071F7C0;
extern const Name D_0071F7E0, D_0071F800, D_0071F820, D_0071F840;
extern Name D_00699E10[19];

/* Sets up the static objects of this file at the start of the program: the names of the robot's motions. */
void robot_initStatics(s32 init, s32 priority)
{
    if (((priority ^ 0xFFFF) | (init ^ 1)) == 0) {
        Name *names = D_00699E10;
        names[0] = D_0071F600;
        names[1] = D_0071F620;
        names[2] = D_0071F640;
        names[3] = D_0071F660;
        names[4] = D_0071F680;
        names[5] = D_0071F6A0;
        names[6] = D_0071F6C0;
        names[7] = D_0071F6E0;
        names[8] = D_0071F700;
        names[9] = D_0071F720;
        names[10] = D_0071F740;
        names[11] = D_0071F760;
        names[12] = D_0071F780;
        names[13] = D_0071F7A0;
        names[14] = D_0071F7C0;
        names[15] = D_0071F7E0;
        names[16] = D_0071F800;
        names[17] = D_0071F820;
        names[18] = D_0071F840;
    }
}
}
