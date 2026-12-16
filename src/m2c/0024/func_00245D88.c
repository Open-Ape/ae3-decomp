#include "common.h"
#include "m2c_macros.h"

void *_Znwj(u32);
void func_00245C20(void *, s32, s32);
void func_004FEBC8(void *, void **, void **);

s32 func_00245D88(void *arg0, s32 arg1, s32 arg2) {
    void *copy;
    void **end;
    void *item;
    s32 first;
    s32 second;
    void *self;

    self = arg0;
    first = arg1;
    second = arg2;
    void *v = self + 4;
    item = _Znwj(0x30);
    func_00245C20(item, first, second);
    copy = item;
    end = M2C_FIELD(self, void ***, 8);
    if (end != M2C_FIELD(self, void ***, 0xC)) {
        if (end != NULL) {
            *end = item;
        }
        M2C_FIELD(self, void ***, 8) = (void **) (end + 1);
    } else {
        func_004FEBC8(v, end, &copy);
    }
    return (M2C_FIELD(self, void ***, 8) - M2C_FIELD(self, void ***, 4)) - 1;
}
