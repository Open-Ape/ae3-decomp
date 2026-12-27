#include "common.h"

/* 32-byte text key. */
struct Name { s128 a, b; };

extern "C" {
extern const Name D_006C7F80, D_006C7FA0, D_006C7FC0, D_006C7FE0;
extern const Name D_006C8000, D_006C8020, D_006C8040, D_006C8060;
extern const Name D_006C8080, D_006C80A0, D_006C80C0, D_006C80E0;
extern const Name D_006C8100, D_006C8120, D_006C8140, D_006C8160;
extern const Name D_006C8180, D_006C81A0, D_006C81C0, D_006C81E0;
extern const Name D_006C8200, D_006C8220, D_006C8240, D_006C8260;
extern const Name D_006C8280, D_006C82A0, D_006C82C0, D_006C82E0;
extern const Name D_006C8300, D_006C8320, D_006C8340, D_006C8360;
extern const Name D_006C8380, D_006C83A0, D_006C83C0, D_006C83E0;
extern const Name D_006C8400, D_006C8420, D_006C8440, D_006C8460;
extern const Name D_006C8480, D_006C84A0, D_006C84C0, D_006C84E0;
extern const Name D_006C8500, D_006C8520, D_006C8540, D_006C8560;
extern const Name D_006C8580, D_006C85A0, D_006C85C0, D_006C85E0;
extern const Name D_006C8600, D_006C8620, D_006C8640, D_006C8660;
extern const Name D_006C8680, D_006C86A0, D_006C86C0, D_006C86E0;
extern const Name D_006C8700, D_006C8720, D_006C8740, D_006C8760;
extern const Name D_006C8780, D_006C87A0, D_006C87C0, D_006C87E0;
extern const Name D_006C8800, D_006C8820, D_006C8840;
extern s8 D_0072FA80;
extern Name D_0072FA90[71];
}

/* Returns one entry of a 71-entry key table that the first call fills. */
extern "C" Name studioKeeper_getSoundName(void *, s32 index)
{
    if (!D_0072FA80) {
        Name *entries = D_0072FA90;
        s8 *ready = &D_0072FA80;
        entries[0] = D_006C7F80;
        entries[1] = D_006C7FA0;
        entries[2] = D_006C7FC0;
        entries[3] = D_006C7FE0;
        entries[4] = D_006C8000;
        entries[5] = D_006C8020;
        entries[6] = D_006C8040;
        entries[7] = D_006C8060;
        entries[8] = D_006C8080;
        entries[9] = D_006C80A0;
        entries[10] = D_006C80C0;
        entries[11] = D_006C80E0;
        entries[12] = D_006C8100;
        entries[13] = D_006C8120;
        entries[14] = D_006C8140;
        entries[15] = D_006C8160;
        entries[16] = D_006C8180;
        entries[17] = D_006C81A0;
        entries[18] = D_006C81C0;
        entries[19] = D_006C81E0;
        entries[20] = D_006C8200;
        entries[21] = D_006C8220;
        entries[22] = D_006C8240;
        entries[23] = D_006C8260;
        entries[24] = D_006C8280;
        entries[25] = D_006C82A0;
        entries[26] = D_006C82C0;
        entries[27] = D_006C82E0;
        entries[28] = D_006C8300;
        entries[29] = D_006C8320;
        entries[30] = D_006C8340;
        entries[31] = D_006C8360;
        entries[32] = D_006C8380;
        entries[33] = D_006C83A0;
        entries[34] = D_006C83C0;
        entries[35] = D_006C83E0;
        entries[36] = D_006C8400;
        entries[37] = D_006C8420;
        entries[38] = D_006C8440;
        entries[39] = D_006C8460;
        entries[40] = D_006C8480;
        entries[41] = D_006C84A0;
        entries[42] = D_006C84C0;
        entries[43] = D_006C84E0;
        entries[44] = D_006C8500;
        entries[45] = D_006C8520;
        entries[46] = D_006C8540;
        entries[47] = D_006C8560;
        entries[48] = D_006C8580;
        entries[49] = D_006C85A0;
        entries[50] = D_006C85C0;
        entries[51] = D_006C85E0;
        entries[52] = D_006C8600;
        entries[53] = D_006C8620;
        entries[54] = D_006C8640;
        entries[55] = D_006C8660;
        entries[56] = D_006C8680;
        entries[57] = D_006C86A0;
        entries[58] = D_006C86C0;
        entries[59] = D_006C86E0;
        entries[60] = D_006C8700;
        entries[61] = D_006C8720;
        entries[62] = D_006C8740;
        entries[63] = D_006C8760;
        entries[64] = D_006C8780;
        entries[65] = D_006C87A0;
        entries[66] = D_006C87C0;
        entries[67] = D_006C87E0;
        entries[68] = D_006C8800;
        entries[69] = D_006C8820;
        entries[70] = D_006C8840;
        *ready = 1;
    }
    return D_0072FA90[index];
}
