#include "common.h"

typedef struct { s128 lo, hi; } Name;
typedef struct {
    s32 state, request;
    f32 timer;
} State;

s32 func_002A1988(void);
void func_002C38D8(s32);
s32 func_00362178(const Name *);
void func_005534A0(void *, s32);
extern f32 D_00635488;
extern Name D_00701200, D_00701220;

void func_005532A0(State *self)
{
    Name sound;
    if (self->state == 0) {
        func_005534A0(self, 0);
        if (self->request != 0) {
            sound = D_00701200;
            func_00362178(&sound);
            self->state = 1;
            self->timer = 1.0f;
            func_005532A0(self);
        }
    } else if (self->state == 1) {
        func_005534A0(self, 1);
        if (self->request == 2) {
            self->state = 2;
            self->timer = 10.0f;
            func_005532A0(self);
        } else if (self->request == 1) {
            self->timer = 1.0f;
        } else if (!func_002A1988()) {
            self->timer -= D_00635488;
            if (self->timer <= 0.0f) {
                self->timer = 0.0f;
                self->state = 0;
                func_005532A0(self);
            }
        }
    } else if (self->state == 2) {
        func_005534A0(self, 2);
        if (self->request != 0) {
            self->timer = 10.0f;
        } else if (!func_002A1988()) {
            self->timer -= D_00635488;
            if (self->timer <= 0.0f) {
                self->state = 3;
                self->timer = 20.0f;
                func_005532A0(self);
            }
        }
    } else if (self->state == 3) {
        if (self->request != 0) {
            self->state = 2;
            self->timer = 10.0f;
            func_005532A0(self);
        } else if (!func_002A1988()) {
            self->timer -= D_00635488;
            if (self->timer <= 0.0f) {
                self->timer = 0.0f;
                self->state = 0;
                func_005532A0(self);
                sound = D_00701220;
                func_00362178(&sound);
                func_002C38D8(3);
            }
        }
    }
}
