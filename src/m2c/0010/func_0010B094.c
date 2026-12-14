#include "common.h"

typedef struct {
    u8 pad[4];
    u8 mode;
    s32 count;
    u8 pad0C[4];
    u8 list[4];
} Obj;

void func_0010CD14(void *);

void func_0010B094(Obj *self, u8 mode) {
    self->mode = mode;
    if (mode == 1) {
        func_0010CD14(self->list);
        self->count = 0;
    }
}
