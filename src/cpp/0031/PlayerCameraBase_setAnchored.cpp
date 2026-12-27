#include "common.h"

struct Src { virtual void f0(); virtual void f1(); virtual u128 get(); };
struct S { u8 pad[0x8C]; Src *f8C; u8 pad90[0x380]; u128 f410; bool f420; };

/* Sets or releases the anchor that suspends automatic turning until explicitly cleared or the player moves more than
 * 15 horizontal units away. */
extern "C" void PlayerCameraBase_setAnchored(S *p, bool on)
{
    if (on) {
        p->f410 = p->f8C->get();
        p->f420 = true;
    } else {
        p->f420 = false;
    }
}
