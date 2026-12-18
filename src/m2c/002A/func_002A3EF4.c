#include "common.h"

typedef struct { u128 lo, hi; } Name;
typedef struct { u8 pad[392]; u32 state; u8 gap[4]; u128 data; } Item;
s32 *func_002716BC(void);
void func_003714F4(s32 *, const Name *, const Name *);
s32 func_00362178(const Name *);
void func_002A36FC(Item *, s32);
extern Name D_006F5050, D_006F5070, D_006F5090, D_006F50B0;

s32 func_002A3EF4(Item *self)
{
    Name key, value;
    u32 state = self->state;
    if (state < 4) {
        func_002A36FC(self, 1);
        key = D_006F5050;
        func_00362178(&key);
        return 1;
    }
    if (state == 5) {
        s32 *table = func_002716BC();
        key = D_006F5070;
        value.lo = self->data;
        value.hi = 0;
        func_003714F4(table, &key, &value);
        self->state = 6;
        value = D_006F5090;
        func_00362178(&value);
    } else if (state == 7) {
        self->state = 8;
        value = D_006F50B0;
        func_00362178(&value);
    }
    func_002A36FC(self, 1);
    return 0;
}
