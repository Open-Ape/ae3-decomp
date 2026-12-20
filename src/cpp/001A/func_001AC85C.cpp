#include "m2c_ee_packed.h"

/* Layout inferred from the 160-byte copy and the handle, count and timer accesses. */
struct Motion { s128 data[10]; };
struct Handle {
    u8 pad[0x30];
    u8 active;
};
struct Object {
    Motion motion;
    s32 id;
    Handle *handle;
    s32 count;
    f32 timer;
};

extern "C" {
extern f32 D_00635488;
void func_0018498C(Motion *, s128);
void func_00184910(Motion *);
void func_00184A34(Motion *);
s32 func_00184BFC(Motion *, Motion *, s32, s32, s32);
void func_00184B8C(Motion *, Motion *);
}

extern "C" void func_001AC85C(Object *obj)
{
    if (!obj->handle || obj->timer == 0.0f)
        return;
    f32 drop = D_00635488 * 196.0f * 0.02f;
    Motion next = obj->motion;
    /* matching device: pack the four scalar lanes with the EE vector helper. */
    func_0018498C(&next, m2c_ee_vec4_bits(0.0f, -drop, 0.0f, 1.0f));
    func_00184910(&next);
    func_00184A34(&next);
    if (func_00184BFC(&next, &obj->motion, 1, 0, 0) && ++obj->count >= 4) {
        obj->handle->active = 0;
        obj->timer = 0.0f;
        return;
    }
    func_00184B8C(&obj->motion, &next);
    obj->timer -= D_00635488;
    if (obj->timer < 0.0f) {
        obj->handle->active = 0;
        obj->timer = 0.0f;
    }
}
