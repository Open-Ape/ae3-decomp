#include "common.h"
#include "m2c_macros.h"

typedef struct {
    f32 f;
    u32 *data;
    u32 n, a, b, c;
} Key;

void func_003AFC08(Key *);
void *func_003B7A00(void *, Key *);
s32 func_003B76D0(void *, void *);
u32 func_003B7740(void *, f32);

s32 *func_0028A31C(void);
s32 func_0028A508(s32 *, const char *);

s32 func_00254D28(s32);
s32 func_002740E4(u32, s64, s32, u64, s32, s32 *);
s64 func_00283F24(void);
void func_003B7798();
extern const char D_006ED740[];

void func_00274328(void *arg0, s32 arg1, u64 arg2, s32 arg3, s32 *arg4)
{
    Key key __attribute__((aligned(16)));
    u32 value;
    u32 packet;

    func_003AFC08(&key);
    value = func_0028A508(func_0028A31C(), D_006ED740);
    key.f = 100000.0f;
    key.data = &value;
    key.n = 1;
    func_003B76D0(arg0, func_003B7A00(arg0, &key));
    if (arg4 == NULL) {
        s32 *p;
        s32 i = 0;
        s32 *palette = (s32 *)func_00254D28(0x400);
        p = palette;
        do {
            *p++ = i | ((i << 16) | (i << 8)) | 0x80000000;
            i++;
        } while (i < 256);
        arg4 = palette;
    }
    packet = func_003B7740(arg0, 0.0f);
    func_003B7798(arg0, func_002740E4(packet, func_00283F24(), arg1, arg2, arg3, arg4));
}
