#include "common.h"
#include "m2c_macros.h"

void func_001E222C();
void func_001E8380();
void func_001E9F78();
s32 func_00252B8C();
void ** func_00252E1C();
void *** func_00281870();
void func_002819B0();
void Octaword_fromText();
void func_0036E054();
extern M2C_UNK D_006DC8F0;
extern M2C_UNK D_006DC950;
typedef struct { s128 a,b; } Key;
extern Key D_006DC960;
extern M2C_UNK D_006DC980;

s32 func_004D03F4(void *arg0) {
    u8 sp[0x20] __attribute__((aligned(16)));
    void **temp_t7;

    temp_t7 = M2C_FIELD(arg0, void ***, 8);
    if (temp_t7 != NULL) {
        M2C_FIELD(*temp_t7, void (**)(void **), 4)(temp_t7);
    }
    func_0036E054();
    func_001E222C();
    func_001E8380(&D_006DC950);
    Octaword_fromText(sp, &D_006DC8F0);
    func_001E9F78(sp);
    func_00252B8C(func_00252E1C(), &D_006DC980);
    *(Key *)sp = D_006DC960;
    func_002819B0(func_00281870(), sp);
    return 1;
}
