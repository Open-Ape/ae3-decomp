#include "common.h"
#include "game/enemies/PowerLoader.h"

struct O {
    virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4();
    virtual void f5(); virtual void f6(); virtual void f7(); virtual void f8(); virtual void f9();
    virtual void f10(); virtual void f11(); virtual void f12(); virtual void f13();
    virtual s32 f14(O **);
};
struct CB { u8 *vt; PowerLoader *s; };

extern "C" {
extern u8 PowerLoader_ImpactReceiver_vtable[];
void Puppet_visitEvents(void *, CB *);

/* Checks the loader's current motion for impacts and runs the rider's interaction callback. */
s32 PowerLoader_interact(PowerLoader *p)
{
    CB cb;
    cb.s = p;
    cb.vt = PowerLoader_ImpactReceiver_vtable;
    Puppet_visitEvents(p->body, &cb);
    ((O *)p->part8D0)->f14((O **)&p->part8D0);
    return 0;
}
}
