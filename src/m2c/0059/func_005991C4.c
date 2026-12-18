#include "common.h"
#include "m2c_macros.h"

typedef struct { s32 first, second; } State;
typedef struct { s32 id; f32 time; s32 mode; } Request;
void func_0033E2AC(void *, s32);
s32 func_0033F41C(void *, Request *);
void *func_00344D90(void *);
f32 func_0034522C(void *);
void func_00345520(void *, f32);
void func_00348C5C(void *, s32);
s32 func_00351218(void *);
void func_005998A4(void *, f32);
extern const State D_0070E558;

static inline f32 maximum(f32 a, f32 b)
{
    f32 result;
    /* matching device: use the EE floating-point maximum. */
    __asm__("max.s %0,%1,%2" : "=f"(result) : "f"(a), "f"(b));
    return result;
}

s32 func_005991C4(void *self)
{
    u8 *actor = M2C_FIELD(self, u8 **, 0x20);
    s32 level = M2C_FIELD(M2C_FIELD(actor, void **, 0x41C), s32 *, 0xD8);
    if (M2C_FIELD(self, s32 *, 0x38) < level) {
        M2C_FIELD(self, s32 *, 0x38) = level;
        M2C_FIELD(self, s32 *, 0x3C) = 0;
    } else {
        ++M2C_FIELD(self, s32 *, 0x3C);
    }
    if (func_0034522C(actor) == 0.0f || M2C_FIELD(M2C_FIELD(actor, void **, 4), s32 *, 0x10) != 7) {
        Request request;
        request.id = M2C_FIELD(M2C_FIELD(actor, void **, 0x41C), s32 *, 0xD8) ? 52 : 54;
        request.time = -1.0f;
        request.mode = 10;
        s32 result = func_0033F41C(actor, &request);
        if (result) {
            func_00345520(actor, 0.0f);
            return result;
        }
    } else if (M2C_FIELD(M2C_FIELD(actor, void **, 0x41C), s32 *, 0xD8) >= 4) {
        func_0033E2AC(actor, 13);
        func_00348C5C(actor + 0x3D0, 4);
        M2C_FIELD(self, State *, 0x2C) = D_0070E558;
        return func_00351218(self);
    }
    f32 speed = maximum(2.0f - M2C_FIELD(self, s32 *, 0x3C) * 0.3f, 0.4f);
    M2C_FIELD(M2C_FIELD(M2C_FIELD(func_00344D90(actor), void **, 8), void **, 0x148), f32 *, 0x34) = speed;
    func_005998A4(self, 0.3f);
    return 0;
}
