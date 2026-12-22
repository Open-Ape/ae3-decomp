/* Position and scale names are inferred from the vector arguments to the display setters. */
#include "common.h"
#include "m2c_macros.h"

void func_001E744C(s32, s32);
void func_001E7464(s32, s32);
void func_001E7484(s32, s32);
void func_001E7490(s32, s32);
f32 func_001E74AC(s32, f32);
#ifdef VERSION_SCPS_15096
void func_001E7614(s32, s128);
#else
void func_001E7614(s32, s128, u8);
#endif
void func_001E7708(s32, s128);
typedef struct { s128 a, b; } Name;
s32 func_001E8BE8(const char *, const char *, Name);
s32 func_001E8D68(const char *, s32);
s32 func_003704E8(s32);
s32 func_0037052C(s32);
void func_0053395C(void *);
int snprintf(char *, u32, const char *, ...);
extern u32 D_006354CC;
extern const char D_006F27B8[];
extern Name D_006F29C0;
extern Name D_006F29E0;
extern const char D_006F2A00[];
extern const char D_006F2A10[];
extern const char D_006F2A20[];
extern const char D_006F2A30[];
extern const char D_006F2A38[];

typedef int v4si __attribute__((vector_size(16)));
/* matching device: pack two float lanes without an integer conversion. */
#define EE_ppacw(a, b) ({ s128 pair; __asm__("ppacw %0,%1,%2" : "=r"(pair) : "r"(a), "r"(b)); pair; })
static inline s128 MakeVector(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy = EE_ppacw(y, x);
    s128 zw = EE_ppacw(w, z);
    return (s128)__builtin_mips5900_ppacw((v4si)zw, (v4si)xy);
}

void func_005339F0(void *self) {
    char key[32];
    Name name;
    s128 firstPosition;
    s128 secondPosition;
    s128 scale;
    s128 thirdPosition;
    s32 first;
    s32 second;
    s32 third;

    if (M2C_FIELD(self, s32 *, 0xB4) >= 0) {
        func_0053395C(self);
        snprintf(key, 0x20, D_006F2A00, M2C_FIELD(self, s32 *, 0xB4));
        Name *copy = &name;
        *copy = D_006F29C0;
        first = func_001E8BE8(D_006F27B8, key, name);
        M2C_FIELD(self, s32 *, 0xA4) = first;
        if (func_0037052C(first) & 0xFF) {
            func_001E744C(func_003704E8(M2C_FIELD(self, s32 *, 0xA4)), 1);
            func_001E7490(func_003704E8(M2C_FIELD(self, s32 *, 0xA4)), 0);
            func_001E7484(func_003704E8(M2C_FIELD(self, s32 *, 0xA4)), 1);
#ifdef VERSION_SCPS_15096
            func_001E7464(func_003704E8(M2C_FIELD(self, s32 *, 0xA4)), 1);
            firstPosition = MakeVector(264.0f, 28.0f, 1.0f, 1.0f);
            func_001E7614(func_003704E8(M2C_FIELD(self, s32 *, 0xA4)), firstPosition);
#else
            func_001E7464(func_003704E8(M2C_FIELD(self, s32 *, 0xA4)), 0);
            firstPosition = MakeVector(176.0f, 28.0f, 1.0f, 1.0f);
            func_001E7614(func_003704E8(M2C_FIELD(self, s32 *, 0xA4)), firstPosition, 0);
#endif
            func_001E74AC(func_003704E8(M2C_FIELD(self, s32 *, 0xA4)), 0.0f);
        }
        snprintf(key, 0x20, D_006F2A10, M2C_FIELD(self, s32 *, 0xB4));
        name = D_006F29E0;
        second = func_001E8BE8(D_006F27B8, key, name);
        M2C_FIELD(self, s32 *, 0xA8) = second;
        if (func_0037052C(second) & 0xFF) {
            func_001E744C(func_003704E8(M2C_FIELD(self, s32 *, 0xA8)), 1);
            func_001E7490(func_003704E8(M2C_FIELD(self, s32 *, 0xA8)), 0);
            func_001E7484(func_003704E8(M2C_FIELD(self, s32 *, 0xA8)), 1);
            func_001E7464(func_003704E8(M2C_FIELD(self, s32 *, 0xA8)), 1);
            secondPosition = MakeVector(256.0f, 312.0f, 1.0f, 1.0f);
#ifdef VERSION_SCPS_15096
            func_001E7614(func_003704E8(M2C_FIELD(self, s32 *, 0xA8)), secondPosition);
#else
            func_001E7614(func_003704E8(M2C_FIELD(self, s32 *, 0xA8)), secondPosition, 0);
#endif
            func_001E74AC(func_003704E8(M2C_FIELD(self, s32 *, 0xA8)), 0.0f);
        }
#ifdef VERSION_SCPS_15096
        {
            s32 b = M2C_FIELD(M2C_FIELD(self, void **, 0xBC), s32 *, 0x5C);
            s32 a = M2C_FIELD(M2C_FIELD(self, void **, 0xBC), s32 *, 0x58);
            snprintf(key, 32, D_006F2A20, a, b);
        }
#else
        switch (D_006354CC) {
        case 0: case 1:
            {
                s32 b = M2C_FIELD(M2C_FIELD(self, void **, 0xBC), s32 *, 0x5C);
                s32 a = M2C_FIELD(M2C_FIELD(self, void **, 0xBC), s32 *, 0x58);
                snprintf(key, 32, D_006F2A20, a, b);
            }
            break;
        case 2: case 3:
            {
                s32 b = M2C_FIELD(M2C_FIELD(self, void **, 0xBC), s32 *, 0x5C);
                s32 a = M2C_FIELD(M2C_FIELD(self, void **, 0xBC), s32 *, 0x58);
                snprintf(key, 32, D_006F2A30, a, b);
            }
            break;
        case 4: case 5: case 6: case 7: case 8:
        case 9: case 10: case 11: case 12: case 13:
            {
                s32 b = M2C_FIELD(M2C_FIELD(self, void **, 0xBC), s32 *, 0x58);
                s32 a = M2C_FIELD(M2C_FIELD(self, void **, 0xBC), s32 *, 0x5C);
                snprintf(key, 32, D_006F2A30, a, b);
            }
            break;
        case 14:
            {
                s32 b = M2C_FIELD(M2C_FIELD(self, void **, 0xBC), s32 *, 0x5C);
                s32 a = M2C_FIELD(M2C_FIELD(self, void **, 0xBC), s32 *, 0x58);
                snprintf(key, 32, D_006F2A38, a, b);
            }
            break;
        }
#endif
        third = func_001E8D68(D_006F27B8, (s32)key);
        M2C_FIELD(self, s32 *, 0xAC) = third;
        if (func_0037052C(third) & 0xFF) {
            scale = MakeVector(0.45f, 0.5f, 1.0f, 1.0f);
            func_001E7708(func_003704E8(M2C_FIELD(self, s32 *, 0xAC)), scale);
            func_001E744C(func_003704E8(M2C_FIELD(self, s32 *, 0xAC)), 1);
            func_001E7490(func_003704E8(M2C_FIELD(self, s32 *, 0xAC)), 0);
            func_001E7484(func_003704E8(M2C_FIELD(self, s32 *, 0xAC)), 1);
            thirdPosition = MakeVector(380.0f, 112.0f, 1.0f, 1.0f);
#ifdef VERSION_SCPS_15096
            func_001E7614(func_003704E8(M2C_FIELD(self, s32 *, 0xAC)), thirdPosition);
#else
            func_001E7614(func_003704E8(M2C_FIELD(self, s32 *, 0xAC)), thirdPosition, 0);
#endif
            func_001E74AC(func_003704E8(M2C_FIELD(self, s32 *, 0xAC)), 0.0f);
        }
    }
}
