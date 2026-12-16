#include "common.h"
#include "m2c_macros.h"

void *_Znwj(u32);
void func_00239844();
void func_00239960();
s32 func_0036EDAC(s32, void *, void *);
void func_0036EDE8();
u32 *func_004FEA40(u32 *, u32 *);
extern M2C_UNK D_006EA6A0;
extern M2C_UNK D_006EA6D8;

void func_00243ED4(void **arg0, s32 arg1) {
    u32 values[4];
    u32 *firstMax;
    u32 *secondMax;
    void *list;
    s32 buffer;
    void *object;

    object = _Znwj(0x10);
    list = object + 0xC;
    M2C_FIELD(object, s32 *, 0) = 0;
    M2C_FIELD(object, s32 *, 4) = 0;
    func_00239844(list);
    func_0036EDE8(M2C_FIELD(object, s32 *, 0));
    values[0] = 0x30;
    values[1] = 0x70;
    firstMax = func_004FEA40(&values[0], &values[1]);
    values[2] = 0x80;
    secondMax = func_004FEA40(firstMax, &values[2]);
    values[3] = 0x40;
    u32 *last = &values[3];
    if (*secondMax >= *last)
        last = secondMax;
    buffer = func_0036EDAC(*last * arg1,
                           &D_006EA6D8, &D_006EA6A0);
    M2C_FIELD(object, s32 *, 0) = buffer;
    M2C_FIELD(object, s32 *, 4) = buffer;
    M2C_FIELD(object, s32 *, 8) = arg1;
    func_00239960(list, arg1 * 2);
    *arg0 = object;
}
