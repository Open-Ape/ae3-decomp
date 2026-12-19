#include "common.h"

/* Next state: a function and an adjustment, as stored at D_00710130. */
typedef struct {
    void *fn;
    s32 delta;
} Handler;

typedef struct Body Body;

typedef struct {
    u8 pad0[0x20];
    Body *body;
    u8 pad24[0x2C - 0x24];
    Handler next;
    u8 pad34[0x3C - 0x34];
    f32 time;
} Self;

void func_00345570(Body *, f32);
s32 func_00350988(void);
s32 func_003439A0(Body *, s32);
void func_00344728(Body *);
void func_003466E4(Body *, s32, s32);
void *func_00351218(Self *);
s32 func_00325E2C(Body *);
void *func_00326030(Body *);
extern f32 D_00635488;
extern const Handler D_00710130;

/* Waits until motion 12 ends (in mode 3 also for half a second), then stops the body and switches to the next
 * state; otherwise spawns the follow-up effect when the body allows it. */
s32 func_005A7AF8(Self *self)
{
    Body *body;
    s32 mode3;

    self->time += D_00635488;
    body = self->body;
    func_00345570(body, 0.0f);
    mode3 = func_00350988() == 3;
    if (!func_003439A0(body, 12) && (!mode3 || self->time >= 0.5f)) {
        func_00344728(body);
        func_003466E4(body, 0, 0);
        self->next = D_00710130;
        return (s32)func_00351218(self);
    }
    {
        Body *b = self->body;
        return func_00325E2C(b) ? (s32)func_00326030(b) : 0;
    }
}
