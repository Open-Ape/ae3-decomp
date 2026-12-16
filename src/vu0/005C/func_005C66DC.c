#include "common.h"
#include "m2c_macros.h"

void func_0020AF68();
void func_0029023C();
void func_0037A7D0();
void func_0037BF20();
void func_0037C0D8();
void func_005C64EC();
void func_005C679C();
typedef struct { s128 lo, hi; } Name;
extern const Name D_00716970;
extern M2C_UNK D_00716990;
extern M2C_UNK D_00716998;

typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));
typedef float v4sf __attribute__((vector_size(16)));
#define EE_qmfc2_ni(a) ((s128)(a))
static inline s128 EE_vadd_xyzw(s128 a, s128 b) { v4sf x = (v4sf)a, y = (v4sf)b; return (s128)__builtin_mips5900_vadd(15, x, y, x); }

void func_005C66DC(void *arg0) {
    u8 sp[0x70] __attribute__((aligned(16)));
    s128 temp_vf1;

    if (M2C_FIELD(arg0, u8 *, 0x3F8) != 0) {
        temp_vf1 = M2C_FIELD(arg0, s128 *, 0x360);
        func_0029023C(sp, EE_qmfc2_ni(temp_vf1), EE_qmfc2_ni(EE_vadd_xyzw(temp_vf1, (s128) M2C_FIELD(arg0, s128 *, 0x410))), 0, 0, 0);
        if (M2C_FIELD(sp, u8 *, 0x2C) != 0) {
            func_005C64EC(arg0);
            func_005C679C(arg0);
            func_0020AF68(arg0);
            func_0037C0D8(&D_00716990);
            *(Name *)(sp + 0x50) = D_00716970;
            func_0037BF20((sp + 0x30), &D_00716998, (sp + 0x50));
            func_0037A7D0((sp + 0x30));
        }
    }
}
