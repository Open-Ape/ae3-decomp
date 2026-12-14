#include "common.h"

typedef struct {
    u128 a, b;
} Name;

void func_0024B820(void *, u32);
void *func_00281870(void);
s32 func_0028197C(void *, Name *);
void *func_00281994(void *);
void func_00281288(void *);

extern u8 D_00701420[];
extern Name D_00701400;

void func_00553D88(void)
{
    Name name;
    func_0024B820(D_00701420, 0x80000080);
    name = D_00701400;
    if (func_0028197C(func_00281870(), &name)) {
        func_00281288(func_00281994(func_00281870()));
    }
}
