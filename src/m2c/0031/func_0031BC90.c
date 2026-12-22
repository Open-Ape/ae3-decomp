#include "common.h"
#include "m2c_macros.h"

void *func_0015BDE0(void);
void *func_0015BA58(void *, s32);
void func_0015BE30(void *, const char *, ...);
s64 fptodp(f32);
extern f32 D_00697008;
#ifdef VERSION_SCPS_15096
extern f32 D_0069700C;
#endif
extern const char D_007092C8[], D_007092D0[], D_007092D8[], D_007092F8[];

void func_0031BC90(void *self)
{
    void *out = func_0015BA58(func_0015BDE0(), 2);
    void *motion = M2C_FIELD(M2C_FIELD(self, void **, 8), void **, 0x148);
    f32 scale = D_00697008;
    s32 blend = M2C_FIELD(motion, s32 *, 0x3C);
    s64 length = fptodp(M2C_FIELD(motion, f32 *, 0x24) * scale);
#ifdef VERSION_SCPS_15096
    s64 time = fptodp(M2C_FIELD(motion, f32 *, 0x30) * scale * D_0069700C);
#else
    s64 time = fptodp(M2C_FIELD(motion, f32 *, 0x30) * scale);
#endif
    func_0015BE30(out, D_007092D8, time, length, blend > 0 ? D_007092C8 : D_007092D0, motion);
    if (blend > 0)
        func_0015BE30(out, D_007092F8, blend);
}
