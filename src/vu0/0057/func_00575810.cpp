#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef float Vec __attribute__((vector_size(16)));

/* matching device: reduce the four equality masks to a single truth value. */
static inline s32 Eq128(v4si a, v4si b)
{
    v4si t = __builtin_mips5900_pceqw(a, b);
    s32 r;
    __asm__("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(r) : "r"(t));
    return r;
}

/* matching device: -mvu0-use-vf1-vf31 enables the path offset calculation. */
struct State { int first, second; };
struct Obj { virtual ~Obj(); };
struct Path { u8 data[0x14]; };
struct Key { v4si a, b; };
struct Source { u8 pad[0x100]; Key key; };
struct Data { u8 pad[0x34C]; f32 maximum, minimum; };
struct Body { u8 pad[0x40]; u128 pos; Vec dir; };
struct Owner {
    u8 pad[8];
    Data *data;
    int pad0C;
    Source *source;
    Body *body;
    u8 pad18[0x14];
    int arg2C;
    int target;
};
struct Action {
    void *vt;
    Owner *owner;
    State state;
    Obj *task;
    u8 pad14[12];
    Key key;
    u8 pad40[0x40];
    int pending;
    f32 remaining;
    Path *path;
};

extern "C" {
extern const State D_007081F8;
extern f32 D_00635488;
extern char D_00698E48[];
f32 func_0036F548(void *, f32, f32);
void *_Znwj(unsigned int);
void _ZdlPv(void *);
void func_002207D4(void *, int, u128, int, u128, int, float);
void func_00220A78(Path *);
void func_00575EC0(Path **, Path *);
Obj *func_00317538(Owner *, Path *, int);
int func_003161B8(Obj **, int, int, int);
int func_00316174(Action *, int);

int func_00575810(Action *p, int arg)
{
    Owner *owner = p->owner;
    if (!p->task) {
        Data *data = owner->data;
        Source *source = owner->source;
        int equal = Eq128(p->key.a, source->key.a) && Eq128(p->key.b, source->key.b);
        if (equal & 0xFF)
            p->remaining = func_0036F548(D_00698E48, 1.0f, 5.0f);
        else
            p->remaining = func_0036F548(D_00698E48, data->minimum, data->maximum);
        Owner *current = p->owner;
        u128 pos = current->body->pos;
        Vec dir = current->body->dir;
        Vec offset = __builtin_mips5900_vmulf(15, dir, 160.0f, dir);
        Vec goal = __builtin_mips5900_vadd(15, (Vec)pos, offset, offset);
        Path *n = (Path *)_Znwj(sizeof(Path));
        int value = current->arg2C;
        func_002207D4(n, current->target, pos, value, (u128)goal, 1, 80.0f);
        func_00575EC0(&p->path, n);
        Obj *task = func_00317538(owner, p->path, 0);
        delete p->task;
        p->task = task;
    }
    if (func_003161B8(&p->task, arg, 0, 0)) {
        Path *old = p->path;
        if (old) {
            func_00220A78(old);
            _ZdlPv(old);
            p->path = 0;
        }
        if (p->pending && p->remaining < 0.0f) {
            State copy, next;
            next = D_007081F8;
            p->state.first = next.first;
            copy.first = next.first;
            p->state.second = next.second;
            copy.second = next.second;
        }
        return func_00316174(p, arg);
    }
    p->remaining -= D_00635488;
    return 0;
}
}
