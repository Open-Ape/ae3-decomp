// func_00575610: request-poll sibling of func_0055CBF4. Needs the owner's target (+0x30) and the object at +0x20;
// on first use builds a 0x14-byte path object (func_002207D4) into the owned pointer at +0x28 and starts the request
// at +8 through func_0031759C; then polls it through func_003161B8 and returns 2 or func_00316174's result.
#include "common.h"

struct Obj {
    virtual ~Obj();
};
struct Holder {
    Obj *p;
    int result;
};
struct Path {
    u8 pad[0x14];
};
struct Body {
    u8 pad[0x40];
    u128 pos;
};
struct Owner {
    u8 pad[0x14];
    Body *body;
    u8 pad18[0x14];
    int arg2C;
    int target;
};
struct X {
    int unk0;
    Owner *owner;
    Holder h;
    u128 q;
    int target;
    bool once;
    u8 mode;
    Path *path;
};
extern "C" void *_Znwj(unsigned int);
extern "C" void _ZdlPv(void *);
extern "C" u128 func_0021B468(int);
extern "C" void func_002207D4(void *, int, u128, int, u128, int, float);
extern "C" void func_00220A78(Path *);
extern "C" Obj *func_0031759C(Owner *, Path *, u128, int);
extern "C" int func_003161B8(Holder *, int, int, int);
extern "C" int func_00316174(X *, int);
extern "C" int func_00575610(X *self, int flags)
{
    Owner *owner = self->owner;
    int target = owner->target;
    if (target) {
        if (self->target == 0)
            return 0;
        if (self->h.p == 0) {
            if ((flags & 1) == 1 || ((flags >> 1) & 1))
                return 1;
            if (self->once && target == self->target)
                return 2;
            Path *n = (Path *)_Znwj(0x14);
            u128 pos = owner->body->pos;
            int arg = owner->arg2C;
            func_002207D4(n, target, pos, arg, func_0021B468(self->target), 1, 100.0f);
            Path *old = self->path;
            if (n != old) {
                if (old) {
                    func_00220A78(old);
                    _ZdlPv(old);
                }
                self->path = n;
            }
            Path *path = self->path;
            Obj *r = func_0031759C(owner, path, self->q, self->mode);
            delete self->h.p;
            self->h.p = r;
        }
        if (func_003161B8(&self->h, flags, 0, 0)) {
            if (self->h.result == 2)
                return 2;
            return func_00316174(self, flags);
        }
    }
    return 0;
}
