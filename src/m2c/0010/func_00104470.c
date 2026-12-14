#include "common.h"

typedef struct {
    u8 pad[0x58];
    s32 cur;
    s32 prev;
    s32 sub;
} Obj;

void func_00104434(Obj *, s32);
void func_001043E8(Obj *, s32, u8);

void func_00104470(Obj *self, s32 which) {
    switch (which) {
    case 0:
        func_001043E8(self, self->cur + 1, 1);
        break;
    case 1:
        func_00104434(self, self->sub + 1);
        break;
    }
}
