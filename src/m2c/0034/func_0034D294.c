#include "common.h"
#include "m2c_macros.h"

/* Pair layout and request fields inferred from the mode dispatch. */
typedef struct { s32 first, second; } Pair;
typedef struct { s32 kind; f32 scale; s32 value; } Request;
extern const Pair D_00712B40, D_00712BA8, D_00712BB0, D_00712BB8;
s32 func_00351218(void *);
s32 func_00343800(void *);
f32 func_00344DEC(void *);
s32 func_0033F41C(void *, Request *);
void func_0034DF0C(u8 *, u8);
void *func_003513D0(void);

s32 func_0034D294(void *self)
{
    void *owner = M2C_FIELD(self, void **, 0x20);
    s32 mode = M2C_FIELD(*(void **)self, s32 (**)(void *), 0x18)(self);
    if (mode == 1) {
        M2C_FIELD(self, Pair *, 0x140) = D_00712B40;
        return func_00351218(self);
    } else if (mode == 2) {
        M2C_FIELD(self, Pair *, 0x140) = D_00712BA8;
        return func_00351218(self);
    } else if (mode == 3) {
        M2C_FIELD(self, Pair *, 0x140) = D_00712BB0;
        return func_00351218(self);
    } else if (mode == 4) {
        M2C_FIELD(self, Pair *, 0x140) = D_00712BB8;
        return func_00351218(self);
    } else if (mode == 5) {
        Request req;
        s32 kind = func_00343800(owner) ? 1 : 29;
        f32 scale = func_00344DEC(owner);
        req.kind = kind;
        req.scale = scale * 0.8f;
        req.value = 6;
        s32 result = func_0033F41C(owner, &req);
        if (result)
            return result;
    } else if (mode == 6) {
        return (s32)func_003513D0();
    }
    func_0034DF0C(self, 0);
    return 0;
}
