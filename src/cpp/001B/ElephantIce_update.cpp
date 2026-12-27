#include "common.h"

struct Model_001BA1A4;
struct Obj_001BA1A4 {
    Model_001BA1A4 *a;
    Model_001BA1A4 *b;
    bool blink;
    f32 t;
};

extern "C" {
extern f32 game_pictureTime;
void Puppet_update(Model_001BA1A4 *) throw();
bool Puppet_isShown(Model_001BA1A4 *) throw();
void Puppet_show(Model_001BA1A4 *, bool) throw();
}

/* Updates the ice in every frame: the broken pieces blink from two seconds after the break and are gone after three. */
extern "C" void ElephantIce_update(Obj_001BA1A4 *p)
{
    if (p->a) {
        Puppet_update(p->a);
    }
    if (p->b) {
        if (p->blink) {
            f32 t = p->t + game_pictureTime;
            p->t = t;
            if (3.0f < t) {
                Puppet_show(p->b, 0);
            } else if (2.0f < t) {
                Puppet_show(p->b, !Puppet_isShown(p->b));
            }
        }
        Puppet_update(p->b);
    }
}
