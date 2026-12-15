#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef float Vec __attribute__((vector_size(16)));

/* matching device: ppach/nor/sltiu asm tail of the 128-bit compare (pceqw result to bool), as retail */
static inline s32 Eq128(v4si a, v4si b)
{
    v4si t = __builtin_mips5900_pceqw(a, b);
    s32 r;
    __asm__("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(r) : "r"(t));
    return r;
}

struct State { int first, second; };
struct Obj { virtual ~Obj(); };
struct Body { u8 pad[0x40]; Vec pos; };
struct Actor { u8 pad[0x14]; Body *body; u8 pad18[8]; int h; u8 pad24[0x2E]; bool busy; };
struct Target { u8 pad[0x20]; v4si a; v4si b; };
static inline u8 IsZero(const Target *t)
{
    v4si zero = (v4si)(u128)0;
    return Eq128(t->a, zero) && Eq128(t->b, zero);
}
struct Action {
    void *vt;
    Actor *actor;
    State state;
    Obj *task;
    int pad14;
    Target *target;
    int pad1C;
    Vec pos;
};
extern "C" const State D_00708F40;
extern "C" const State D_00708F48;
extern "C" Vec func_003167D4(int);
extern "C" Obj *func_0030C21C(void *, Vec, int);
extern "C" int func_003161B8(Obj **, int, int, int);
extern "C" int func_00316174(void *, int);

extern "C" int func_0057EA04(Action *p, int arg)
{
    Actor *actor = p->actor;
    Body *body = actor->body;
    if (!p->task) {
        Vec v = func_003167D4(actor->h);
        p->pos = v;
        Vec d = __builtin_mips5900_vsub(15, v, body->pos, v);
        Obj *n = func_0030C21C(actor, d, 1);
        delete p->task;
        p->task = n;
    }
    if (func_003161B8(&p->task, arg, 0, 0)) {
        actor->busy = true;
        Target *t = p->target;
        State next, copy;
        if (IsZero(t)) {
            next = D_00708F40;
            p->state.first = next.first;
            copy.first = next.first;
            p->state.second = next.second;
            copy.second = next.second;
        } else {
            copy = D_00708F48;
            p->state.first = copy.first;
            next.first = copy.first;
            p->state.second = copy.second;
            next.second = copy.second;
        }
        return func_00316174(p, arg);
    }
    return 0;
}
