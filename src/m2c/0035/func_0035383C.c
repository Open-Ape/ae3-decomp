#include "common.h"
#include "m2c_macros.h"
void func_00165220(u16 *);
void *func_0016533C(u16 *);
/* matching device: copy the effect handle as one unaligned word. */
typedef struct __attribute__((packed)) { s32 word; } Effect;
void func_00165578(void *, const void *, s128);
void Octaword_fromText(void *, const char *);

void func_0035383C(void *arg0, f32 fparg0) {
    u8 sp[0x30] __attribute__((aligned(16)));
    void *temp_s1;
    void *temp_v0;

    if (M2C_FIELD(arg0, const char **, 0x40) != 0) {
        if ((M2C_FIELD(arg0, u8 *, 0x48) == 0) && (M2C_FIELD(arg0, f32 *, 0x4C) <= fparg0)) {
            temp_s1 = arg0 + 0x44;
            M2C_FIELD(arg0, u8 *, 0x48) = 1U;
            func_00165220(temp_s1);
            Octaword_fromText((sp + 0x10), M2C_FIELD(arg0, const char **, 0x40));
            func_00165578(sp, (sp + 0x10), (s128)0);
            *(Effect *)temp_s1 = *(Effect *)sp;
            temp_v0 = func_0016533C(temp_s1);
            M2C_FIELD(temp_v0, void **, 0xC) = arg0 + 0x20;
            M2C_FIELD(temp_v0, void **, 0x10) = arg0 + 0x30;
            M2C_FIELD(temp_v0, void **, 8) = arg0;
            M2C_FIELD(temp_v0, s32 *, 0) = (s32) M2C_FIELD(arg0, f32 *, 0x50);
            M2C_FIELD(temp_v0, s32 *, 4) = 1;
        }
    }
}
