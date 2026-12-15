/* Scene: when the selected entry changed, replace the label object with one for the new entry. */
#include "common.h"

struct Name {
    u128 a, b;
};

struct B_00254FF0 {
    ~B_00254FF0() throw();
};

extern "C" {
extern const Name D_00702070;
extern char D_00695470[][0x80];
void *func_00281870(void) throw();
void *func_002818B8(void *, const Name &) throw();
void func_00254E68(B_00254FF0 *o, const char *name) throw();
void func_0026706C(B_00254FF0 *o) throw();
}
void operator delete(void *) throw();

struct Scene {
    u8 pad0[0xD3C];
    s32 sel;
    s32 shown;
    B_00254FF0 *label;
};

extern "C" void func_002F2F78(Scene *self)
{
    if (self->sel != self->shown) {
        delete self->label;
        const Name &n = Name(D_00702070);
        func_002818B8(func_00281870(), n);
        B_00254FF0 *o = (B_00254FF0 *)operator new(0x40);
        func_00254E68(o, D_00695470[self->sel]);
        self->label = o;
        func_0026706C(o);
        self->shown = self->sel;
    }
}
