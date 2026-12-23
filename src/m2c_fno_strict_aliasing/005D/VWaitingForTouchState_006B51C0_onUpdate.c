/* matching device: disable strict aliasing for the two stack Name copies. */
#include "common.h"

typedef struct { u128 a, b; } Name;
extern Name D_00718850;
extern const char D_00718870[], D_00718880[], D_00718898[], D_007188A0[];
extern void *VWaitingForEscape_006B5210_vtable[];
void *_Znwj(u32);
void func_0020C0F8(f32, f32, f32, f32);
void func_0028FA34(s32, Name *, f32, f32);
Name Octaword_fromText(const char *);
void EntityState_construct_base(void *, const Name *);
void func_003781D0(void *, void *);
void Timer_set(void *, f32);
void Timer_advance(void *, f32);
u8 func_0037BBAC(const char *);
void func_0037C384(void *);
void func_0037D93C(void *, const char *);
s32 MessagePipe_takeText(void *, const char *);

void VWaitingForTouchState_006B51C0_onUpdate(u8 *self)
{
    Name name;

    Timer_advance(self + 0x40, 1.0f);
    if (MessagePipe_takeText(*(u8 **)(self + 0x14) + 0x1D0, D_00718870)) {
        u8 *owner = *(u8 **)(self + 0x14);
        u8 *object;
        name = D_00718850;
        func_0028FA34(0, &name, 1.0f, 0.3f);
        func_0037C384(owner);
        if (func_0037BBAC(D_00718880) == 1)
            func_0020C0F8(2.1f, 2.2f, 5.0f, 20.0f);
        func_0037D93C(*(u8 **)(self + 0x14) + 0x1D0, D_00718898);
        object = _Znwj(0x50);
        name = Octaword_fromText(D_007188A0);
        EntityState_construct_base(object, &name);
        *(void ***)object = VWaitingForEscape_006B5210_vtable;
        Timer_set(object + 0x40, 0.0f);
        object[0x44] = 0;
        func_003781D0(self, object);
    }
}
