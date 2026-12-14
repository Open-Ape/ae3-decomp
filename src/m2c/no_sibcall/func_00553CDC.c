#include "common.h"

typedef struct {
    u128 a, b;
} Name;

void func_0024B820(void *, u32);
void func_002906FC(void);
void *func_00281870(void);
s32 func_0028197C(void *, Name *);
void *func_00281994(void *);
void func_002812C8(void *);

extern u8 D_007013F0[];
extern Name D_007013D0;

void func_00553CDC(void)
{
    Name name;
    func_0024B820(D_007013F0, 0x80000080);
    func_002906FC();
    name = D_007013D0;
    if (func_0028197C(func_00281870(), &name)) {
        func_002812C8(func_00281994(func_00281870()));
    }
}
