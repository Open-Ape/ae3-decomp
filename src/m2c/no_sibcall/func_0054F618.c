#include "common.h"

typedef struct {
    u128 a, b;
} Name;

void func_002CC6D8(s32);
void *func_00281870(void);
void *func_0028197C(void *, Name *);
void func_0027F7FC(void *, s32);
void func_002C5D6C(s32);

extern u8 D_00635548;
extern Name D_006FD900;

typedef struct {
    s32 state;
    s32 f4;
    s32 f8;
    s32 fC;
} Object;

void func_0054F618(Object *self)
{
    if (D_00635548 == 0) {
        if (self->state == 1) {
            Name name;
            func_002CC6D8(self->fC);
            name = D_006FD900;
            func_0027F7FC(func_0028197C(func_00281870(), &name), 1);
            self->state++;
        }
        func_002C5D6C(self->f8);
    }
}
