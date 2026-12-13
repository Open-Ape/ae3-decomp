#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0049C148(void *);
M2C_UNK func_004A0410(void *);
M2C_UNK func_00626C70(void *);
M2C_UNK func_00626D48(void *, void *);
M2C_UNK func_006271F8(void *);
extern M2C_UNK D_006AD860;
void _ZdlPv(void *);

static inline __attribute__((always_inline)) void release_object(void *object) {
    u8 scratch[0x10];
    void *self;
    void *member;

    self = object;
    M2C_FIELD(self, M2C_UNK **, 0) = &D_006AD860;
    member = self + 4;
    func_006271F8(object + 0x18);
    func_006271F8(self + 0x14);
    func_004A0410(self + 8);
    func_00626D48(M2C_FIELD(self, u8 **, 4) - 0xC, scratch);
    func_00626C70(scratch);
    func_0049C148(member);
    _ZdlPv(object);
}

void func_004CF2F4(void *object)
{
    release_object(object);
}

void func_005B43B8(void *object)
{
    release_object(object);
}

void func_005B44A0(void *object)
{
    release_object(object);
}

void func_005B4588(void *object)
{
    release_object(object);
}

void func_005B4670(void *object)
{
    release_object(object);
}

void func_005B4758(void *object)
{
    release_object(object);
}
