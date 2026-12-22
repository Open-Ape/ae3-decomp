#include "m2c_ee_packed.h"
#include "m2c_macros.h"
#ifdef VERSION_SCPS_15096
void func_001E7614();
#else
void func_001E7614();
#endif
s32 func_003704E8();
s32 func_0037052C();
void func_0038D9CC();
void func_0038DAC8();
s32 func_0038E4BC();
void func_0038EBB8(void *, f32, f32);
void func_0038EC34(s32, s32, f32, f32);
void func_0038F028(s32, s32, f32);
void func_0038F5D4(s32, s32, f32);
void func_0038F8EC(s32, s32, f32, f32, f32);
extern M2C_UNK D_006CBB60;
extern M2C_UNK D_006CBB70;
extern M2C_UNK D_006CBB88;
extern M2C_UNK D_006CBB90;
extern M2C_UNK D_006CBB98;
extern M2C_UNK D_006CBBA0;
extern M2C_UNK D_006CBBB0;

void func_0049A2FC(void *arg0, f32 progress) {
    f32 offset;
    s128 position;
    s32 i;
    void *entry;

    func_0038D9CC(M2C_FIELD(arg0, s32 *, 0), 8);
    func_0038F8EC(M2C_FIELD(arg0, s32 *, 0), func_0038E4BC(M2C_FIELD(arg0, s32 *, 0), &D_006CBB88), M2C_FIELD(arg0, f32 *, 4), 1.0f, 1.0f);
    func_0038F8EC(M2C_FIELD(arg0, s32 *, 0), func_0038E4BC(M2C_FIELD(arg0, s32 *, 0), &D_006CBB90), M2C_FIELD(arg0, f32 *, 4), 1.0f, 1.0f);
    func_0038F8EC(M2C_FIELD(arg0, s32 *, 0), func_0038E4BC(M2C_FIELD(arg0, s32 *, 0), &D_006CBB98), M2C_FIELD(arg0, f32 *, 4), 1.0f, 1.0f);
    func_0038F028(M2C_FIELD(arg0, s32 *, 0), func_0038E4BC(M2C_FIELD(arg0, s32 *, 0), &D_006CBBA0), 1.0f);
    func_0038F5D4(M2C_FIELD(arg0, s32 *, 0), func_0038E4BC(M2C_FIELD(arg0, s32 *, 0), &D_006CBBB0), (f32) M2C_FIELD(arg0, s32 *, 8));
    if (M2C_FIELD(arg0, s32 *, 8) == 1) {
        func_0038DAC8(M2C_FIELD(arg0, s32 *, 0), func_0038E4BC(M2C_FIELD(arg0, s32 *, 0), &D_006CBB60), 8);
    }
    if (M2C_FIELD(arg0, s32 *, 8) == 3) {
        func_0038DAC8(M2C_FIELD(arg0, s32 *, 0), func_0038E4BC(M2C_FIELD(arg0, s32 *, 0), &D_006CBB70), 8);
    }
    entry = arg0;
    i = 0;
    offset = progress * -0.5f;
    func_0038EBB8(M2C_FIELD(arg0, void **, 0), offset, 0);
    func_0038EC34(M2C_FIELD(arg0, s32 *, 0), func_0038E4BC(M2C_FIELD(arg0, s32 *, 0), &D_006CBBA0), offset, ((f32) M2C_FIELD(arg0, s32 *, 0x10) * 0.062499996f) + -0.12f);
    do {
        if (func_0037052C(M2C_FIELD(entry, s32 *, 0x18)) & 0xFF) {
            f32 x = 48.0f - (progress * 256.0f);
            f32 y = (f32)((i * 28) + 164);
            /* matching device: assemble the screen position in four lanes. */
            position = m2c_ee_vec4_bits(x, y, 1.0f, 1.0f);
#ifdef VERSION_SCPS_15096
            func_001E7614(func_003704E8(M2C_FIELD(entry, s32 *, 0x18)), position);
#else
            func_001E7614(func_003704E8(M2C_FIELD(entry, s32 *, 0x18)), position, 0);
#endif
        }
        i += 1;
        /* matching device: separate the index and pointer increments. */
        while (0) {}
        entry += 4;
    } while (i < 8);
}
