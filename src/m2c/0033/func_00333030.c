typedef int v4si __attribute__((vector_size(16)));
#include "common.h"
#include "m2c_macros.h"
s32 func_001651E4(void *);
void *func_00165578(void *, const void *, v4si);
v4si func_003336D0(void *);
void *func_003496FC(void);
void Octaword_fromText(void *, const void *);
extern f32 D_00635488;
extern M2C_UNK D_0070E010;

void func_00333030(void *arg0) {
    typedef struct { u8 bytes[4]; } Packed;
    u8 sp[0x30];
    M2C_UNK *var_v0;
    f32 temp_f0;

    temp_f0 = M2C_FIELD(arg0, f32 *, 0xB8) + D_00635488;
    M2C_FIELD(arg0, f32 *, 0xB8) = temp_f0;
    if ((0.75f) <= temp_f0) {
        if (func_001651E4(arg0 + 0xE0) == 0) {
            if (M2C_FIELD(arg0, s32 *, 0xB4) == 0) {
                var_v0 = func_003496FC();
            } else {
                var_v0 = &D_0070E010;
            }
            Octaword_fromText((void *)(sp + 0x10), var_v0);
            func_00165578(sp, (void *)(sp + 16), func_003336D0(arg0));
            *(Packed *)((u8 *)arg0 + 0xE0) = *(Packed *)sp;
        }
    }
}
