/* matching device: disable strict aliasing for the two stack Name copies. */
#include "common.h"

typedef struct { u128 a, b; } Name;
extern Name D_00718850;
extern const char D_00718870[], D_00718880[], D_00718898[], D_007188A0[];
extern void *D_006B5210[];
void *_Znwj(u32);
void func_0020C0F8(f32, f32, f32, f32);
void func_0028FA34(s32, Name *, f32, f32);
Name func_0035AB88(const char *);
void func_00378100(void *, const Name *);
void func_003781D0(void *, void *);
void func_0037A6DC(void *, f32);
void func_0037A738(void *, f32);
u8 func_0037BBAC(const char *);
void func_0037C384(void *);
void func_0037D93C(void *, const char *);
s32 func_0037E060(void *, const char *);

void func_005DD6C8(u8 *self)
{
    Name name;

    func_0037A738(self + 0x40, 1.0f);
    if (func_0037E060(*(u8 **)(self + 0x14) + 0x1D0, D_00718870)) {
        u8 *owner = *(u8 **)(self + 0x14);
        u8 *object;
        name = D_00718850;
        func_0028FA34(0, &name, 1.0f, 0.3f);
        func_0037C384(owner);
        if (func_0037BBAC(D_00718880) == 1)
            func_0020C0F8(2.1f, 2.2f, 5.0f, 20.0f);
        func_0037D93C(*(u8 **)(self + 0x14) + 0x1D0, D_00718898);
        object = _Znwj(0x50);
        name = func_0035AB88(D_007188A0);
        func_00378100(object, &name);
        *(void ***)object = D_006B5210;
        func_0037A6DC(object + 0x40, 0.0f);
        object[0x44] = 0;
        func_003781D0(self, object);
    }
}
