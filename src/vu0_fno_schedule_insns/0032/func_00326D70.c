/* matching device: enable VU0 and use -fno-schedule-insns for the parameter stores. */
#include "common.h"
#include "m2c_macros.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));

/* Layout inferred from the four-argument call and the adjacent stores. */
typedef struct {
    Vec point;
    s128 arg;
    s32 kind;
    f32 distance, angle, value;
} Params;

s128 func_0044BD3C(f32, f32, f32, f32);
s32 func_003531A4(void *, Params *, s32, u8);

void func_00326D70(void *self, void *target, s32 kind, s32 in_mode, u8 flag, f32 value, f32 distance)
{
    /* matching device: save the mode in s3 across the vector call. */
    register s32 mode asm("s3") = in_mode;
    Params args;
    f32 h = M2C_FIELD(self, f32 *, 0xD4);
    void *owner = M2C_FIELD(self, void **, 4);
    /* matching device: keep the mode live beside the owner lookup. */
    asm("" : "+r"(mode));
    s128 key = M2C_FIELD(self, s128 *, 0xA0);
    s128 p = M2C_FIELD(owner, s128 *, 0x20);
    s128 hi = m2c_ee_pcpyud(p, p);
    f32 y = M2C_FIELD(owner, f32 *, 0x5C);
    s128 low;
    /* matching device: insert the scalar into Y while preserving X. */
    asm("pextlw %0,%1,%2" : "=r"(low) : "r"(y), "r"(p));
    s128 point = m2c_ee_pcpyld(hi, low);
    s128 delta = func_0044BD3C(0, h, 0, 0);
    args.arg = key;
    args.point = __builtin_mips5900_vadd(15, (Vec)point, (Vec)delta, (Vec)point);
    args.kind = kind;
    args.distance = distance;
    args.angle = 0.3141592145f;
    args.value = value;
    func_003531A4(target, &args, mode, flag);
}
