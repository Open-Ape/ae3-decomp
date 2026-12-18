#include "common.h"
#include "m2c_macros.h"

typedef struct { s32 id; f32 time; s32 mode; } Request;
s32 func_0033F41C(void *, Request *);
extern f32 D_00635484;

s32 func_00580B48(void *self)
{
    void *actor = M2C_FIELD(self, void **, 0x20);
    s32 state = 19;
    s32 time = --M2C_FIELD(self, s32 *, 0x168);
    if (time > 0) {
        s32 near = time < (s32)(D_00635484 * 4.4999986f * 0.016666666f);
        if ((u8)near)
            state = M2C_FIELD(self, u8 *, 0x170) ? 4 : 3;
    }
    s32 result = 0;
    s32 remain = M2C_FIELD(self, s32 *, 0x16C) - 1;
    M2C_FIELD(actor, s32 *, 0x840) = state;
    M2C_FIELD(self, s32 *, 0x16C) = remain;
    if (remain <= 0) {
        Request request;
        s32 id = M2C_FIELD(actor, u8 *, 0x850) ? 17 : 21;
        /* matching device: complete the ID selection before writing the request. */
        __asm__("" : "+r"(id));
        request.id = id;
        request.time = -1.0f;
        request.mode = 12;
        result = func_0033F41C(actor, &request);
    }
    return result;
}
