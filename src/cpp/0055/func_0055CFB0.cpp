// func_0055CFB0: request-poll sibling of func_0055CBF4. On first use creates the request at +8, either through
// func_0030CACC (no source object at +0x10) or through func_0030C280 with the object's quad at +0x20 and the
// D_00704E50 name (then the D_00704E70 name and func_003103A8 when +0x1C is set); then polls it through
// func_003161B8 and, when finished, releases the source object and returns func_00316174's result.
#include "common.h"

struct Name {
    s128 a, b;
};
struct Obj {
    virtual ~Obj();
};
struct Holder {
    Obj *p;
    int result;
};
struct Src {
    u8 pad[0x20];
    u128 q;
};
struct X {
    int unk0;
    void *owner;
    Holder h;
    Src *src;
    int arg14;
    int arg18;
    bool flag;
};
extern const Name D_00704E50;
extern const Name D_00704E70;
extern "C" Obj *func_0030CACC(void *, int, int, int, int);
extern "C" int func_00317A3C(const Name &);
extern "C" u128 func_00312CB8(void *, u128);
extern "C" Obj *func_0030C280(void *, u128, int);
extern "C" int func_00362178(const Name &);
extern "C" void func_003103A8(void *, int);
extern "C" void func_0030FFD0(void *, int);
extern "C" int func_003161B8(Holder *, int, int, int);
extern "C" int func_00316174(X *, int);
extern "C" int func_0055CFB0(X *self, int flags)
{
    Holder *h = &self->h;
    void *owner = self->owner;
    if (self->h.p == 0) {
        if ((flags & 1) == 1 || ((flags >> 1) & 1))
            return 1;
        if (self->src) {
            int id = func_00317A3C(Name(D_00704E50));
            char buf[32];
            Obj *n = func_0030C280(owner, func_00312CB8(buf, self->src->q), id);
            delete self->h.p;
            self->h.p = n;
            if (self->flag) {
                func_00362178(Name(D_00704E70));
                func_003103A8(owner, 2);
            }
        } else {
            Obj *n = func_0030CACC(owner, 0, self->arg14, self->arg18, self->flag ? 2 : 1);
            delete self->h.p;
            self->h.p = n;
        }
    }
    if (func_003161B8(h, flags, 0, 0)) {
        if (self->src) {
            func_0030FFD0(owner, 0);
            self->src = 0;
        }
        return func_00316174(self, flags);
    }
    return 0;
}
