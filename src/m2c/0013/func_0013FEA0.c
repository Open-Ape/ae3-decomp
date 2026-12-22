#include "common.h"
#include "m2c_macros.h"

void D_0012EAAC();                                  /* extern */
M2C_UNK func_00118674();              /* extern */
M2C_UNK func_00132930();                    /* extern */
M2C_UNK func_0013296C(void ***, void (*)());        /* extern */
M2C_UNK func_00154760();                         /* extern */
M2C_UNK func_00288530();                     /* extern */
M2C_UNK func_0038ADB4();                    /* extern */
M2C_UNK func_0038B048();               /* extern */
void ***func_0041B800();                     /* extern */
extern M2C_UNK (**D_0062E984)();
extern void ***D_006A5A98;
extern void ****D_006A5AA4;
extern void ***D_006A5B08;
extern s32 D_006A5BA0;
extern s32 D_007308AC;

void func_0013FEA0(void) {
    void ***temp_v0;
    void ***temp_v0_2;

    if (D_007308AC != -1) {
        if (D_006A5B08 == NULL) {
            temp_v0 = func_0041B800(0x1000);
            func_0038ADB4(temp_v0);
            D_006A5B08 = temp_v0;
        }
        func_0038B048(D_006A5B08, D_007308AC);
        D_007308AC = -1;
    }
    func_00118674(D_006A5AA4, 0);
    func_00118674(D_006A5AA4, 1);
    func_00118674(D_006A5AA4, 2);
    func_00118674(D_006A5AA4, 3);
    func_001179A8(D_006A5AA4, 0);
    func_001179A8(D_006A5AA4, 1);
    func_001179A8(D_006A5AA4, 2);
    func_001179A8(D_006A5AA4, 3);
    func_00154760(D_006A5BA0);
    func_00288530(0x10);
    if (D_006A5A98 == NULL) {
        temp_v0_2 = func_0041B800(0x14);
        func_00132930(temp_v0_2);
        D_006A5A98 = temp_v0_2;
    }
    func_0013296C(D_006A5A98, D_0012EAAC);
}
