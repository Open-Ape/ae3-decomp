#include "common.h"
#include "m2c_macros.h"
typedef int v4si __attribute__((vector_size(16)));
/* matching device: accept scalar low lanes without widening to TI. */
#define EE_ppacw(x, y) __extension__ ({ s128 _out; __asm__("ppacw %0,%1,%2" : "=r"(_out) : "r"(x), "r"(y)); _out; })

typedef struct { s128 first, second; } Name;
void **EnemyEntity_create();
s128 func_001825E8();
u128 func_00182624();
s32 func_00194F8C(void *, s32);
extern M2C_UNK D_0063F320;
extern Name D_006D1DB0;
extern s128 D_006D1DD0;
extern s128 D_006D1DE0;
extern M2C_UNK D_006D1E08;

void func_001955C0(void *arg0, void **arg1) {
    Name label;
    u8 *member = (u8 *)arg1 + 0x1E0;
    s128 temp_s0;
    s128 temp_s0_2;
    s128 temp_s1;
    void **temp_a0;
    void **temp_v0;
    void **temp_v0_2;

    func_00194F8C(M2C_FIELD(arg0, void **, 4) + 0x10, (s32)arg1);
    s128 a = D_006D1DB0.first, b = D_006D1DB0.second;
    f32 one = 1.0f;
    temp_s0 = EE_ppacw(one, one);
    /* matching device: interleave the label stores with the two vector packs. */
    asm("" : "+r"(temp_s0));
    asm("sq %1,%0" : "=m"(label.first) : "r"(a), "r"(temp_s0));
    temp_s0_2 = (s128)__builtin_mips5900_ppacw((v4si)temp_s0, (v4si)temp_s0);
    asm("sq %1,%0" : "=m"(label.second) : "r"(b), "r"(temp_s0_2));
    temp_s1 = func_001825E8(arg1);
    temp_v0 = EnemyEntity_create(&label, member, &D_006D1E08, temp_s1, func_00182624(arg1), temp_s0_2);
    temp_v0_2 = M2C_FIELD(*temp_v0, void **(**)(void **, s128), 8)(temp_v0, D_006D1DD0);
    if (temp_v0_2 != NULL) {
        temp_a0 = M2C_FIELD(M2C_FIELD(arg0, void **, 4), void ***, 0x14);
        M2C_FIELD(*temp_v0_2, void (**)(void **, s32), 0xC)(temp_v0_2, M2C_FIELD(*temp_a0, s32 (**)(void **, s128), 8)(temp_a0, D_006D1DE0));
        M2C_FIELD(*temp_v0_2, void (**)(void **, M2C_UNK, M2C_UNK *), 8)(temp_v0_2, 2, &D_0063F320);
        M2C_FIELD(*temp_v0_2, void (**)(void **), 0x1C)(temp_v0_2);
    }
    if (arg1 != NULL) {
        M2C_FIELD(*arg1, void (**)(void **), 4)(arg1);
    }
}
