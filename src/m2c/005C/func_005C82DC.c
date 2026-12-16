#include "common.h"
#include "m2c_macros.h"

s64 fptodp(f32);
void func_0037A598(s128, const char *, ...);
f32 func_0037A6E4(f32 *);
char *func_0037FEF8(char *);
extern const char D_00716C00[];
extern const char D_00716C08[];
extern const char D_00716C98[];

void func_005C82DC(void *arg0)
{
    const char *label;
    s128 position;
    char *text;
    void *self = arg0;
    void *first = arg0 + 0x10;
    void *fourth = self + 0x290;
    void *second;
    void *third;
    s64 value;
    s64 frames;

    __asm__("" : "+r"(self)); /* matching device: separate the two object bases. */
    second = arg0 + 0xA0;
    third = arg0 + 0x270;
    text = M2C_FIELD(arg0, char **, 0x3C4);
    __asm__("" : "+r"(text)); /* matching device: stage the pointer before the null test. */
    if (text != NULL) {
        func_0037FEF8(text);
    }
    position = M2C_FIELD(self, s128 *, 0x30);
    if (M2C_FIELD(self, u8 *, 0x254) == 0) {
        label = D_00716C00;
    } else {
        label = D_00716C98;
    }
    value = fptodp(func_0037A6E4(self + 0x468));
    frames = fptodp(func_0037A6E4(self + 0x464) * 30.0f);
    func_0037A598(position, D_00716C08, first, second, third, fourth, label,
                  fptodp(M2C_FIELD(self, f32 *, 0x2B4)), (s32)M2C_FIELD(self, u8 *, 0x128), value, frames);
}
