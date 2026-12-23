#include "common.h"
#include "m2c_macros.h"

typedef struct { s32 first, second; } State;
typedef struct { s32 id; f32 time; s32 mode; } Request;
extern const State D_0070E8E8;
s32 func_0033F41C(void *, Request *);
f32 func_00345160(void *);
void func_00345570(void *, f32);
s32 func_00351218(void *);

s32 func_0059B044(void *self)
{
    void *actor = M2C_FIELD(self, void **, 0x20);
    s32 valid = 1;
    if (M2C_FIELD(actor, f32 *, 0x7C0) == 0.0f)
        valid = 0;
    if (!(u8)valid)
        func_00345570(actor, 0.0f);
    if (func_00345160(actor) >= 0.5f) {
        M2C_FIELD(self, State *, 0x2C) = D_0070E8E8;
        return func_00351218(self);
    } else {
        Request request;
        request.id = 48;
        request.time = -1.0f;
        request.mode = 6;
        if (M2C_FIELD(M2C_FIELD(actor, void **, 4), s32 *, 0x10) != 4)
            request.id = 50;
        return func_0033F41C(actor, &request);
    }
}
