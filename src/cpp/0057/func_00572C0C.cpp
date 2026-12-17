#include "common.h"
#include "m2c_macros.h"

struct Name { s128 lo, hi; };
struct Matrix_00277E6C {
    s128 r[4];
    Matrix_00277E6C(void *, const void *);
};
extern "C" {
s32 *func_0016563C(s32 *, Name *, Matrix_00277E6C *);
Matrix_00277E6C func_00277E6C(void *, const Name &);

void func_00572C0C(void *arg0, f32 fparg0, f32 fparg1) {
    u8 *list = M2C_FIELD(arg0, u8 **, 4);
    s32 i = M2C_FIELD(arg0, s32 *, 0x14);
    if (i < M2C_FIELD(list, s32 *, 0xC)) {
        u8 *entry = M2C_FIELD(list, u8 **, 8) + i * 0x50;
        f32 time = M2C_FIELD(entry, f32 *, 0x40);
        if (fparg0 <= time && time < fparg1) {
            s32 result[4];
            Name key = *(Name *)entry;
            Matrix_00277E6C m = func_00277E6C(M2C_FIELD(arg0, void **, 8), M2C_FIELD(entry, Name *, 0x20));
            Name *arg = &key;
            /* matching device: form the key argument before moving the matrix. */
            __asm__("" : "+r"(arg));
            func_0016563C(result, arg, &m);
            ++M2C_FIELD(arg0, s32 *, 0x14);
            func_00572C0C(arg0, fparg0, fparg1);
        }
    }
}
}
