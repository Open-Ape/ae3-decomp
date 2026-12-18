#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));

struct Obj {
    virtual ~Obj();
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
    u8 pad18[8];
    void **position;
    u8 pad24[8];
    int arg2C;
    int target;
};
/* Request and path slots inferred from the replacement and deletion calls. */
struct Action {
    void *vt;
    Owner *owner;
    Obj *req;
    int unkC;
    Path *path;
};

extern char D_00698E48[];
extern "C" void *_Znwj(unsigned int);
extern "C" void _ZdlPv(void *);
extern "C" s128 func_003167D4(void **);
extern "C" v4sf func_00359D08();
extern "C" f32 func_0036F548(void *, f32, f32);
extern "C" u128 func_00312F18(void *, u128, u128);
extern "C" void func_002207D4(void *, int, u128, int, u128, int, float);
extern "C" void func_00220A78(Path *);
extern "C" Obj *func_0031759C(Owner *, Path *, u128, int);
extern "C" int func_00316174(Obj *, int);

extern "C" int func_005750F4(Action *self, int flags)
{
    Owner *owner = self->owner;
    int target = owner->target;
    if (target == 0)
        return 0;
    if (self->req == 0) {
        u128 pos = owner->body->pos;
        if ((flags & 1) == 1 || ((flags >> 1) & 1))
            return 1;

        /* matching device: preserve the source vector in s1 across the direction and distance calls. */
        register v4sf from asm("s1") = (v4sf)func_003167D4(owner->position);
        v4sf dir = func_00359D08();
        f32 d = func_0036F548(D_00698E48, 0.0f, 20.0f);
        /* matching device: keep the source in a general register until the VU0 product is ready. */
        asm("" : "+r"(from));

        /* matching device: -mvu0-use-vf1-vf31 and the vf1 destination let vmulx overwrite the scale. */
        register v4sf product asm("vf1");
        asm("vmulx.xyzw %0,%1,%2x" : "=j"(product) : "j"(dir), "j"(d));
        v4sf offset = product;
        /* matching device: reuse vf1 for the source after copying the product to vf2. */
        register v4sf src asm("vf1") = from;
        v4sf v = __builtin_mips5900_vadd(15, src, offset, offset);
        /* matching device: keep the sum in vf2 for the argument transfer. */
        asm("" : "+j"(v) : : "vf1");

        s128 buf[2];
        u128 goal = func_00312F18(buf, (u128)v, pos);
        Path *n = (Path *)_Znwj(sizeof(Path));
        func_002207D4(n, target, pos, owner->arg2C, goal, 1, 100.0f);
        Path *old = self->path;
        if (n != old) {
            if (old) {
                func_00220A78(old);
                _ZdlPv(old);
            }
            self->path = n;
        }
        Obj *r = func_0031759C(owner, self->path, goal, 1);
        delete self->req;
        self->req = r;
    }
    return func_00316174(self->req, flags);
}
