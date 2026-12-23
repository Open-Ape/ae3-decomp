#include "common.h"
#include "m2c_macros.h"
typedef struct { u8 bytes[4]; } Packed;
s32 func_001651E4(void *);
void func_00165220(void *);
void *func_0016533C(void *);
void *func_00165578(void *, const void *, s128);
s32 func_0033C3B4(void *);
void Octaword_fromText(void *, const char *);
extern const char D_0070F240[];
extern const char D_0070F258[];

void func_00337F6C(void *arg0) {
    u8 sp[0x30];
    void *temp_s2;
    void *temp_s3;
    void *temp_v0;
    void *temp_v0_2;

    M2C_FIELD(arg0, s32 *, 0x84) = (s32) (M2C_FIELD(arg0, s32 *, 0x84) - 1);
    if ((M2C_FIELD(arg0, s32 *, 0x80) != 0) && (func_0033C3B4(arg0) != 0)) {
        temp_s3 = arg0 + 0x8C;
        if (func_001651E4(temp_s3) == 0) {
            temp_s2 = arg0 + 0x88;
            if (func_001651E4(temp_s2) == 0) {
                Octaword_fromText((sp + 0x10), D_0070F240);
                func_00165578(sp, (sp + 0x10), (s128)0);
                *(Packed *)(arg0 + 0x88) = *(Packed *)sp;
                temp_v0 = func_0016533C(temp_s2);
                M2C_FIELD(temp_v0, s32 *, 4) = 0;
                M2C_FIELD(temp_v0, s32 *, 0) = -1;
                M2C_FIELD(func_0016533C(temp_s2), void **, 8) = (void *) (arg0 + 0x90);
            }
            Octaword_fromText((sp + 0x10), D_0070F258);
            func_00165578(sp, (sp + 0x10), (s128)0);
            *(Packed *)(arg0 + 0x8C) = *(Packed *)sp;
            temp_v0_2 = func_0016533C(temp_s3);
            M2C_FIELD(temp_v0_2, s32 *, 4) = 0;
            M2C_FIELD(temp_v0_2, s32 *, 0) = -1;
            M2C_FIELD(func_0016533C(temp_s3), void **, 8) = (void *) (arg0 + 0x90);
            M2C_FIELD(func_0016533C(temp_s3), void **, 0xC) = (void *) (arg0 + 0xA0);
            M2C_FIELD(func_0016533C(temp_s3), void **, 0x10) = (void *) (arg0 + 0xB0);
        }
    } else {
        func_00165220(arg0 + 0x88);
        func_00165220(arg0 + 0x8C);
    }
}
