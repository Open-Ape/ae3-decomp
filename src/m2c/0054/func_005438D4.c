#include "common.h"

typedef struct {
    u8 pad[8];
    void *x8;
    u8 padC[0x34];
    s32 state;
} Obj005438D4;

s32 func_002BD784(Obj005438D4 *);
void func_002C5D6C(void *);
void *func_00281870(void);
void func_002819FC(void *);
void func_00288798(void);
s32 func_002CF258(void);
void func_002CF1FC(void);
s32 func_00543984(Obj005438D4 *);

/* Step the state machine, then run the per-frame updates. */
s32 func_005438D4(Obj005438D4 *self) {
    if (self->state == 0) {
        self->state = 1;
    } else if (self->state == 1) {
        if (func_002BD784(self)) return func_00543984(self);
        self->state++;
    } else if (self->state == 2) {
        if (func_002CF258()) {
            func_002CF1FC();
            return func_00543984(self);
        }
    }
    func_002C5D6C(self->x8);
    func_002819FC(func_00281870());
    func_00288798();
    return 0;
}
