#include "common.h"
#include "mmi.h"

/* A 32-byte name precedes the handle returned by the lookup. */
typedef struct {
    u8 pad[0x10];
    s128 name[2];
    s32 handle;
} Object;

s32 func_0035E404(const char *);
s32 func_0035E4AC(u32);
s32 func_0035E5FC(u32, s32);
s32 func_0035E678(u32, s32);
f32 func_00367E20(s32, f32);
extern s32 D_006981A8;

void func_00552F0C(Object *self)
{
    s32 empty = 0;
    s32 first = EQ128_ZERO(self->name[0]);
    const char *name = (const char *)self->name;
    if (first)
        empty = EQ128_ZERO(self->name[1]) != 0;

    if (!(empty & 0xFF)) {
        s32 handle = func_0035E404(name);
        self->handle = handle;
        if (handle != -1) {
            func_0035E4AC(handle);
            func_0035E678(self->handle, (s32)(func_00367E20(D_006981A8, 1.0f) * 100.0f));
            func_0035E5FC(self->handle, 1);
        }
    }
}
