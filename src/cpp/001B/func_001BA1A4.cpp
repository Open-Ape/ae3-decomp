#include "common.h"

struct Model_001BA1A4;
struct Obj_001BA1A4 {
    Model_001BA1A4 *a;
    Model_001BA1A4 *b;
    bool blink;
    f32 t;
};

extern "C" {
extern f32 D_00635488;
void func_002782E0(Model_001BA1A4 *) throw();
bool func_00276530(Model_001BA1A4 *) throw();
void func_0027651C(Model_001BA1A4 *, bool) throw();
}

extern "C" void func_001BA1A4(Obj_001BA1A4 *p)
{
    if (p->a) {
        func_002782E0(p->a);
    }
    if (p->b) {
        if (p->blink) {
            f32 t = p->t + D_00635488;
            p->t = t;
            if (3.0f < t) {
                func_0027651C(p->b, 0);
            } else if (2.0f < t) {
                func_0027651C(p->b, !func_00276530(p->b));
            }
        }
        func_002782E0(p->b);
    }
}
