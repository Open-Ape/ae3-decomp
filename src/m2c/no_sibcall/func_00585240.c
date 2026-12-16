#include "common.h"
#include "m2c_macros.h"

void func_002BFC74();
void func_00349CB8();
void func_0034C8D8();
void func_00351358();
void func_00356ECC();
extern void *D_0069712C;
extern M2C_UNK D_006B1BC0;
extern M2C_UNK D_006B1DC8;

/* matching device: retain final destructor call */
void func_00585240(void *arg0) {
    void *temp_t7;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B1DC8;
    func_002BFC74(M2C_FIELD(arg0, s32 *, 0x6C));
    M2C_FIELD(arg0, s32 *, 0x6C) = 0;
    func_00349CB8(M2C_FIELD(arg0, s32 *, 0x20) + 0x3D0, 0);
    if (D_0069712C != NULL) {
        M2C_FIELD(D_0069712C, _Bool *, 0x120) = 0;
        M2C_FIELD(M2C_FIELD(D_0069712C, void **, 0), void (**)(void *, M2C_UNK), 0x30)(D_0069712C, 1);
    }
    if (M2C_FIELD(arg0, u8 *, 0x54) != 0) {
        func_0034C8D8(M2C_FIELD(arg0, void **, 0x2C), 0);
    }
    temp_t7 = M2C_FIELD(arg0, void **, 0x2C);
    M2C_FIELD(temp_t7, s32 *, 0x64) = 0;
    M2C_FIELD(M2C_FIELD(temp_t7, void **, 0x60), void (**)(void *), 4)(temp_t7 + 0x60);
    func_00356ECC(arg0 + 0x38);
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B1BC0;
    func_00351358(arg0);
}
