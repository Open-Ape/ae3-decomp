#include "common.h"
#include "m2c_macros.h"

typedef struct { s128 a, b; } Name;
s32 func_0036252C(const Name *, s128, s32, s32, u8, s32, u8, f32);
f32 func_0037E4EC(f32, f32);
f32 func_005ED1E4(void *, f32);
extern f32 D_00635488;
extern const Name D_00719D30;

static inline float magnitude(float value)
{
    float result;
    /* matching device: preserve the EE absolute-value operation. */
    __asm__("abs.s %0,%1" : "=f"(result) : "f"(value));
    return result;
}

void func_005EC224(void *self)
{
    Name name;
    f32 offset;
    f32 step;
    s32 state;
    s32 index;
    void *entry;

    if (M2C_FIELD(self, u8 *, 0xC04) != 0) {
        state = M2C_FIELD(self, s32 *, 0x2E4);
        switch (state) {
        case 0:
            step = (M2C_FIELD(self, f32 *, 0x2EC) +
                       (func_0037E4EC(M2C_FIELD(self, f32 *, 0x2E8), 0.0f) * 0.021f)) * 0.96f;
            M2C_FIELD(self, f32 *, 0x2EC) = step;
            M2C_FIELD(self, f32 *, 0x2E8) = (f32) (M2C_FIELD(self, f32 *, 0x2E8) + step);
            if ((magnitude(func_005ED1E4(self, M2C_FIELD(self, f32 *, 0x1AC))) > 0.01f) &&
                (M2C_FIELD(self, f32 *, 0xB50) > 6.0f)) {
                M2C_FIELD(self, f32 *, 0xB60) = 0.0f;
                M2C_FIELD(self, s32 *, 0x2E4) = 1;
            }
            break;
        case 1:
            M2C_FIELD(self, f32 *, 0xB60) = (f32) (M2C_FIELD(self, f32 *, 0xB60) + D_00635488);
            offset = func_005ED1E4(self, M2C_FIELD(self, f32 *, 0x1AC));
            M2C_FIELD(self, f32 *, 0x2E8) = (f32) (M2C_FIELD(self, f32 *, 0x2E8) +
                       (func_0037E4EC(M2C_FIELD(self, f32 *, 0x2E8), offset * -5.0f) * 0.02f));
            if (M2C_FIELD(self, f32 *, 0xB60) > 0.67f) {
                index = 2;
                do {
                    entry = (u8 *)self + (index * 0x210);
                    index += 1;
                    M2C_FIELD(entry, s32 *, 0x318) = 0;
                } while (index < 4);
                if (!(M2C_FIELD(self, s32 *, 0xBA8) & 0xF)) {
                    name = D_00719D30;
                    func_0036252C(&name, M2C_FIELD(self, s128 *, 0x30), 0x40, 0x40, 0, 0, 0, 1.0f);
                }
            }
            if (magnitude(offset) < 0.002f) {
                M2C_FIELD(self, s32 *, 0x2E4) = 0;
            } else if (M2C_FIELD(self, f32 *, 0xB50) < 2.0f) {
                M2C_FIELD(self, s32 *, 0x2E4) = 0;
            }
            break;
        }
    }
}
