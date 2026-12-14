#include "common.h"

typedef struct {
    u8 pad[0x64];
    s32 a;
    s32 b;
} Obj;

void func_00104448(Obj *self, s32 which) {
    switch (which) {
    case 0:
        self->a = 0;
        break;
    case 1:
        self->b = 0;
        break;
    }
}
