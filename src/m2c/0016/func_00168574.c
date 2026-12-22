#include "common.h"
#include "m2c_macros.h"

s32 (***func_0015DCDC(void *, s32))(M2C_UNK);       /* extern */
void **func_0015FE7C();                    /* extern */
void **func_0015FE84();                    /* extern */
M2C_UNK func_0016EF40();          /* extern */
void func_0016EFA4();                    /* static */
void func_0016F034();         /* static */
extern void **(***D_0063D564)(M2C_UNK);
extern M2C_UNK *D_0063D56C;
extern M2C_UNK D_006CDD48;
extern M2C_UNK D_006CDD58;
extern M2C_UNK D_006CDD70;
extern M2C_UNK D_006CDD88;
extern M2C_UNK D_006CDDA8;

void func_00168574(M2C_UNK *arg0) {
    void **temp_v0;
    void **temp_v0_2;

    temp_v0 = func_0015FE7C(D_0063D56C);
    func_0016EFA4(temp_v0);
    func_0016F034(temp_v0, arg0);
    temp_v0_2 = func_0015FE84(D_0063D56C);
    func_0016EFA4(temp_v0_2);
    func_0016EF40(temp_v0_2, arg0);
    func_0016F034(temp_v0_2, &D_006CDD48);
    func_0016F034(temp_v0_2, &D_006CDD58);
    func_0016F034(temp_v0_2, &D_006CDD70);
    func_0016F034(temp_v0_2, &D_006CDD88);
    func_0016F034(temp_v0_2, &D_006CDDA8);
}
