#include "common.h"

struct Name {
    u128 a, b;
    Name(const Name &o) : a(o.a), b(o.b) {}
};
struct Target;
struct Finder {
    virtual void v00();
    virtual void v04();
    virtual Target *Find(u128 name);
};
struct Obj {
    u8 pad0[0x50];
    Name name;
    u8 list[0x20];
    bool started;
    bool done;
};
extern "C" {
extern const u128 D_00717760;
Finder *entities_find_0020B150(void *);
void func_00375BF4(Target *, Name, bool *);
}

extern "C" bool func_005D226C(Obj *p)
{
    if (!p->started) {
        Finder *f = entities_find_0020B150(p->list);
        if (f) {
            Target *t = f->Find(D_00717760);
            if (t) {
                func_00375BF4(t, p->name, &p->done);
                p->started = true;
            }
        }
    }
    if (p->done) {
        p->done = false;
        p->started = false;
        return true;
    }
    return false;
}
