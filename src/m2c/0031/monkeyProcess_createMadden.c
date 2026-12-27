#include "common.h"
#include "m2c_macros.h"

void *_Znwj(u32);
void Hit_construct(void *, u128, u128, u128, f32, s64);
extern s64 D_006A2F28;
extern u8 monkey_MaddenProcess_vtable[];

/* Creates the process in which a monkey flies into a rage; the flag says that it goes mad now and does not only show
 * its anger. */
void *monkeyProcess_createMadden(void *owner, u8 flag)
{
    void *obj = _Znwj(0x70);
    M2C_FIELD(obj, void **, 4) = owner;
    M2C_FIELD(obj, void **, 0) = monkey_MaddenProcess_vtable;
    Hit_construct(obj + 0x10, 0, 0, 0, 0.0f, D_006A2F28++);
    M2C_FIELD(obj, u8 *, 0x68) = flag & 255;
    M2C_FIELD(obj, f32 *, 0x60) = -1.0f;
    return obj;
}
