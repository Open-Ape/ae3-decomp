#include "common.h"

typedef unsigned int size_t;
struct Name { u128 first, second; };
extern "C" Name Octaword_fromText(const char *) throw();

struct Res_00107898 {
    virtual ~Res_00107898();
    virtual void f2();
    virtual void f3();
    virtual s32 find(const Name &);
};
struct Holder_00107898 {
    Res_00107898 *p;
    ~Holder_00107898() { delete p; }
};

extern "C" void *func_0025F0CC(void) throw();
extern "C" void func_0025F5DC(Holder_00107898 *, void *) throw();
extern "C" void *func_0025F14C(void *, void *) throw();

extern "C" s32 func_00107898(void *key, const char *name)
{
    void *src = func_0025F14C(func_0025F0CC(), key);
    Holder_00107898 *h = (Holder_00107898 *)operator new(sizeof(Holder_00107898));
    func_0025F5DC(h, src);
    s32 r = h->p->find(Octaword_fromText(name));
    delete h;
    return r;
}
