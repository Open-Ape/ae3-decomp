/* matching device: -fno-strict-aliasing preserves the incoming matrix row order. */
#include "common.h"

struct Matrix { s128 row[4]; };

/* Both virtual calls use the third slot of their respective tables. */
struct Target {
    virtual void slot0();
    virtual void slot1();
    virtual void apply(int mode, const Matrix &m);
};
struct Manager {
    virtual void slot0();
    virtual void slot1();
    virtual Target *find(s128 name);
};

extern "C" Manager *func_00221644();
extern "C" void func_00441F40(Matrix *);
extern s128 D_006B9850;
extern s8 D_0072DBE8;
extern Matrix D_0072DBF0;

extern "C" void func_0010611C(Matrix m, u8 repeat)
{
    if (!D_0072DBE8) {
        func_00441F40(&D_0072DBF0);
        D_0072DBE8 = 1;
    }
    D_0072DBF0 = m;
    Manager *manager = func_00221644();
    s128 name = D_006B9850;
    manager->find(name)->apply(0, D_0072DBF0);
    func_00221644()->find(name)->apply(1, D_0072DBF0);
    if (repeat)
        func_00221644()->find(name)->apply(0, D_0072DBF0);
}
