#include "cinema_state.h"
#include "m2c_macros.h"

typedef float Vec __attribute__((vector_size(16)));
typedef struct { u128 *vec; s32 index; } Component;

void func_00115884(void *, s128);
void func_001158B8(void *, s128);
void func_0013296C(CinemaState *, void (*)(void));
void func_0014ACC4(void);
void func_0014B840(void);
void func_0038D280(void *);
void func_0038D2DC(void *, s32);
void func_0038D610(void *, s32);
void func_0038D9CC(void *, s32);
void func_0038DA5C(void *, s32);
void func_0038DAC8(void *, s32, u32);
void func_0038DBF8(void *, f32, u8);
s32 func_0038E4BC(void **, const char *);
s32 func_0038FCC4(void *, const char *, const char *, const char *);
u128 func_0044BD80(u128, s32, f32);
extern void *D_006A3320;
extern void *D_006A5AA0;
extern Vec D_00730DC0, D_00730DD0;
extern s32 D_00730DF8[2], D_00730E00[2];
extern void **D_00730DE0;
extern char D_006CAF68[];
extern char D_006CAF80[];
extern char D_006CAF88[];
extern char D_006CAF98[];
extern char D_006CAFA8[];
extern char D_006CAFB8[];
extern char D_006CAFC8[];
extern char D_006CAFD8[];
extern char D_006CAFE8[];
extern f32 D_00730DE4;
extern f32 D_00730DE8;
extern s32 D_00730DEC;
extern s32 D_00730DF0;
extern u8 D_00730E08;
extern f32 D_00730E1C;
extern f32 D_00730E20;

void func_0014A7E0(void)
{
    /* The lane reference occupies the first stack slot beside the vector copy. */
    Component ref;
    u128 pos;
    Vec v;
    if (start(cinema())) {
        void **group = _Znwj(0x1C);
        M2C_FIELD(group, M2C_UNK **, 0) = NULL;
        M2C_FIELD(group, s32 *, 8) = 0;
        M2C_FIELD(group, s32 *, 4) = 0;
        M2C_FIELD(group, s32 *, 0xC) = 0;
        M2C_FIELD(group, s32 *, 0x10) = 0;
        M2C_FIELD(group, s32 *, 0x14) = 0;
        D_00730DE0 = group;
        if (D_006A3320 == NULL) {
            D_006A3320 = _Znwj(1);
        }
        func_0038D2DC(group, func_0038FCC4(D_006A3320, D_006CAF88, D_006CAF68, D_006CAF80));
        func_0038D610(group, 0x10);
        func_0038DA5C(D_00730DE0, 0xC);
        func_0038D280(D_00730DE0);
        D_00730DEC = func_0038E4BC(D_00730DE0, D_006CAF98);
        D_00730DF0 = func_0038E4BC(D_00730DE0, D_006CAFA8);
        D_00730DF8[0] = func_0038E4BC(D_00730DE0, D_006CAFB8);
        D_00730DF8[1] = func_0038E4BC(D_00730DE0, D_006CAFC8);
        D_00730E00[0] = func_0038E4BC(D_00730DE0, D_006CAFD8);
        D_00730E00[1] = func_0038E4BC(D_00730DE0, D_006CAFE8);
        D_00730DE4 = M2C_FIELD(*D_00730DE0, f32 *, 8) - 1.0f;
        D_00730DE8 = 0.0f;
        func_0038DBF8(D_00730DE0, D_00730DE8, 0);
        D_00730E1C = 0.0f;
        D_00730E20 = 0.08f;
    }
    if (in_phase(cinema(), 0)) {
        void *owner;
        Vec from = D_00730DC0;
        Vec to = D_00730DD0;
        Vec diff = __builtin_mips5900_vsub(15, to, from, to);
        Vec scaled = __builtin_mips5900_vmulf(15, diff, D_00730E1C, diff);
        v = __builtin_mips5900_vadd(15, from, scaled, from);
        func_00115884(D_006A5AA0, (s128)v);
        pos = (u128)v;
        ref.vec = &pos;
        ref.index = 2;
        pos = func_0044BD80(pos, 2, 0.0f);
        owner = D_006A5AA0;
        func_001158B8(owner, pos);
        if (D_00730E1C >= 1.0f) {
            D_00730E1C = 1.0f;
        } else {
            D_00730E1C += D_00730E20;
            D_00730E20 *= 0.93f;
        }
    }
    if (in_phase(cinema(), 2)) {
        func_0038D9CC(D_00730DE0, 8);
        func_0038DBF8(D_00730DE0, D_00730DE8, 0);
        func_0038DAC8(D_00730DE0, D_00730DEC, 8);
        func_0038DAC8(D_00730DE0, D_00730DF0, 8);
        func_0038DAC8(D_00730DE0, D_00730DF8[0], 8);
        func_0038DAC8(D_00730DE0, D_00730DF8[1], 8);
        func_0038DAC8(D_00730DE0, D_00730E00[0], 8);
        func_0038DAC8(D_00730DE0, D_00730E00[1], 8);
        if (D_00730E1C >= 0.8f) {
            if (D_00730DE8 >= 0.91999996f) {
                D_00730DE8 = 1.0f;
            } else {
                D_00730DE8 += 0.08f;
            }
        }
    }
    if (in_phase(cinema(), 3)) {
        if (D_00730E1C >= 1.0f) {
            if (D_00730E08) {
                func_0013296C(cinema(), func_0014ACC4);
            } else {
                func_0013296C(cinema(), func_0014B840);
            }
        }
    }
}
