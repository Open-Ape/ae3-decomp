#include "common.h"

struct Body {
    u8 pad0[0xF0];
    f32 fF0;
    f32 fF4;
    u8 padF8[0x100 - 0xF8];
    f32 f100;
    f32 f104;
    f32 f108;
    u8 pad10C[0x24C - 0x10C];
    f32 vy;
    u8 pad250[0x2E8 - 0x250];
    u8 effect[0x890 - 0x2E8];
    f32 f890;

    bool Rising() const { return vy >= 0.0f; }
    bool Falling() const { return !Rising(); }
};

struct Self {
    u8 pad0[0x20];
    Body *body;
};

extern "C" {
void func_00343FB8(Body *);
f32 func_00345160(Body *);
void func_003451C0(Body *, f32);
s32 func_00325E2C(Body *);
s32 func_00326030(Body *);
s32 func_0033E6F4(Body *);
s32 func_0033E9CC(Body *);
s32 func_0033F5BC(Body *);
void func_00332428(void *, s32);
}

/* Fall state: updates the body, keeps or stops its drift, hands over to a follow-up or landing state when one is
 * due, and otherwise checks for a ledge while the body falls. */
extern "C" s32 func_005AB26C(Self *self)
{
    Body *body = self->body;

    func_00343FB8(body);
    if (func_00345160(body) > 0.0f) {
        func_003451C0(body, body->f890);
    } else {
        f32 rest = body->f100;
        body->f108 = rest;
        body->f104 = rest;
        body->fF4 = 0.0f;
        body->fF0 = 0.0f;
    }
    if (func_00325E2C(body)) {
        return func_00326030(body);
    }
    if (func_0033E6F4(body)) {
        return func_0033E9CC(body);
    }
    if (body->Falling()) {
        s32 next = func_0033F5BC(body);
        if (next) {
            return next;
        }
    }
    if (body->Falling()) {
        func_00332428(body->effect, 0);
    }
    return 0;
}
