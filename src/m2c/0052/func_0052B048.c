#include "m2c_ee_packed.h"
#include "m2c_macros.h"
typedef struct {
    s128 lo, hi;
} Name;
Name Octaword_fromText(const char *);
void func_00441F40(void *);
extern M2C_UNK D_006AFF38;
extern M2C_UNK D_006F0DB8;
extern M2C_UNK D_006F12F8;
extern M2C_UNK D_006F1580;

void func_0052B048(void *arg0) {
    s32 i;
    void *entry;
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006AFF38;
    M2C_FIELD(arg0, s32 *, 0xB0) = 0;
    M2C_FIELD(arg0, s32 *, 0xB4) = -1;
    func_00441F40(arg0 + 0xC0);
    M2C_FIELD(arg0, s8 *, 0x110) = 0;
    M2C_FIELD(arg0, s8 *, 0x111) = 0;
    M2C_FIELD(arg0, s8 *, 0x112) = 0;
    M2C_FIELD(arg0, s32 *, 0x114) = 0;
    M2C_FIELD(arg0, s32 *, 0x118) = 0;
    M2C_FIELD(arg0, s32 *, 0x140) = 0;
    M2C_FIELD(arg0, s32 *, 0x144) = 0;
    *(Name *)(arg0 + 0x150) = Octaword_fromText((const char *)&D_006F12F8);
    *(Name *)(arg0 + 0x170) = Octaword_fromText((const char *)&D_006F1580);
    *(Name *)(arg0 + 0x190) = Octaword_fromText((const char *)&D_006F0DB8);
    i = 0;
    do {
        entry = (void *)(i + (u32)arg0);
        i++;
        *((u8 *)entry + 0x100) = 1;

    } while (i < 16);
    M2C_FIELD(arg0, s128 *, 0x120) = m2c_ee_vec4_bits(256.0f, 90.0f, 1.0f, 1.0f);
    M2C_FIELD(arg0, s128 *, 0x130) = m2c_ee_vec4_bits(1.2f, 1.2f, 1.0f, 1.0f);
}
