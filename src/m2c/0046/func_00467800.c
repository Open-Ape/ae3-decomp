#include "common.h"
#include "m2c_macros.h"
void func_001043E8(void *, s32, u8);
void func_00104434(void *, s32);
void func_00104470(void *, s32);
void func_00105710(void *, int, const char *);
void func_0010A73C(char *, int);
void func_0010A744(char *, int);
void func_0010AD6C(void *, s32);
void func_0010CD14(void **);
void func_0010D080(void *, s128);
int func_0010F894(char *);
extern const char D_006BD4A8[];

void func_00467800(char *self)
{
    s32 state = -1;
    if (!M2C_FIELD(self, u8 *, 0x78) && !(M2C_FIELD(self, f32 *, 0x6C) > 0.0f))
        state = M2C_FIELD(self, s32 *, 0x60);
    switch (state) {
    case 0:
        self[0x7B] = 0;
        func_0010A744(self + 0x2D64, 0);
        func_0010A73C(self + 0x2D64, 0);
        if (M2C_FIELD(self, f32 *, 0x2A74) == 0.0f) {
            func_00104434(self, 2);
        } else {
            s128 matrix[4];
            func_00105710(matrix, func_0010F894(M2C_FIELD(self, char **, 0xE0)), D_006BD4A8);
            func_0010D080(self + 0xB20, matrix[3]);
            func_0010CD14((void **)(self + 0xB20));
            func_0010CD14((void **)(self + 0x1FC0));
            func_00104470(self, 1);
            M2C_FIELD(self, f32 *, 0x6C) = 0.3f;
        }
        break;
    case 1:
        M2C_FIELD(self, s32 *, 0x2A7C) = 0;
        M2C_FIELD(self, f32 *, 0x2A78) = 0.1f;
        M2C_FIELD(self, f32 *, 0x2A80) = -M2C_FIELD(self, f32 *, 0x2A74) / 0.1f;
        func_0010AD6C(self + 0x150, 0);
        func_00104470(self, 1);
        M2C_FIELD(self, f32 *, 0x6C) = 0.15f;
        break;
    case 2:
        self[0x7B] = 0;
        if (M2C_FIELD(self, f32 *, 0x148) >= 96.0f)
            func_001043E8(self, 15, 1);
        break;
    }
}
