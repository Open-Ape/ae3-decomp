#include "common.h"
#include "m2c_macros.h"
void func_00103DD8();
void func_00104470();
f32 func_001044B8();
struct R *func_00105998(void *, const char *, u128, u128, s64);
void func_00108C44(void *, s128, void *, void *, f32);
void func_0010CD14();
void func_0010CD9C();
void func_0010DF0C();
void Entity_kill();
void func_002801EC();
void ***func_00281870();
s32 func_0028197C();
typedef struct { s128 a,b; } Name;
Name Octaword_fromText(const char *);
extern M2C_UNK D_006C1480;
extern M2C_UNK D_006C1960;

typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));
typedef float v4sf __attribute__((vector_size(16)));
void func_00486894(void *arg0) {
    u8 sp[0x90] __attribute__((aligned(16)));
    void ***temp_s1;
    void ***temp_s1_2;
    s32 var_t6;

    var_t6 = -1;
    if ((M2C_FIELD(arg0, u8 *, 0x78) == 0) && !(M2C_FIELD(arg0, f32 *, 0x6C) > 0.0f)) {
        var_t6 = M2C_FIELD(arg0, s32 *, 0x60);
    }
    switch (var_t6) {                               /* irregular */
    case 0:
        func_0010CD9C(arg0 + 0x260);
        func_0010CD14(arg0 + 0x340);
block_10:
        func_00104470(arg0, 1);
        break;
    case 2:
        func_0010DF0C(arg0 + 0x94);
        func_00103DD8(arg0);
        temp_s1 = func_00281870();
        *(Name *)(&M2C_FIELD(sp, M2C_UNK *, 0x50)) = Octaword_fromText((const char *)&D_006C1480);
        func_002801EC(func_0028197C(temp_s1, &M2C_FIELD(sp, M2C_UNK *, 0x50)), M2C_FIELD(arg0, s32 *, 0x158));
        temp_s1_2 = func_00281870();
        *(Name *)(&M2C_FIELD(sp, M2C_UNK *, 0x70)) = Octaword_fromText((const char *)&D_006C1480);
        func_002801EC(func_0028197C(temp_s1_2, &M2C_FIELD(sp, M2C_UNK *, 0x70)), M2C_FIELD(arg0, s32 *, 0x15C));
        M2C_FIELD(arg0, s32 *, 0x158) = 0;
        M2C_FIELD(arg0, s32 *, 0x15C) = 0;
        Entity_kill(arg0);
        break;
    case 1:
        func_00105998(sp, (const char *)&D_006C1960, (s128)0, M2C_FIELD(arg0, s128 *, 0xF0), M2C_FIELD(arg0, s64 *, 0x150));
        func_00108C44(arg0 + 0x4A0, M2C_FIELD(arg0, s128 *, 0xF0), arg0, sp, 40.0f);
        if (func_001044B8(arg0, 1) > 0.3f) {
            /* matching device: keep the surrounding instructions in order. */
            __asm__ volatile("" ::: "memory");
            goto block_10;
        }
        break;
    }
}
