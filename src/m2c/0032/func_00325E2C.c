#include "common.h"

s32 func_003439A0(void *, s32);
s32 func_00350988(void);

s32 func_00325E2C(u8 *self)
{
    u8 *obj;
    s32 ok;
    s32 flags;

    if (!func_003439A0(self, 7))
        goto fail;
    obj = *(u8 **)(self + 4);
    ok = 0;
    if (*(f32 *)(obj + 0x18) == 0.0f && *(f32 *)(obj + 0x20) == 0.0f) {
        u8 *body = *(u8 **)(obj + 4);
        if (!body[0x478]) {
            s32 mask = *(s32 *)(body + 0x48C) & 0x8000;
            ok = mask == 0;
        }
    }
    if (!(u8)ok)
        goto fail;
    if (func_00350988())
        goto fail;
    flags = *(s32 *)(self + 0x470);
    if (!(flags & 2))
        goto fail;
    if (!(flags & 1))
        goto fail;
    if (self[0x851])
        goto fail;
    if (*(f32 *)(self + 0x838) < 0.2f)
        goto fail;
    if (self[0x47E])
        goto fail;
    return 1;
fail:
    return 0;
}
