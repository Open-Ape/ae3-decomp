#include "common.h"
#include "name_compare.h"

typedef float Vec __attribute__((vector_size(16)));

/* matching device: -mvu0-use-vf1-vf31 enables the path offset calculation. */
struct State { int first, second; };
struct Obj { virtual ~Obj(); };
struct Path { u8 data[0x14]; };
struct Key { u128 a, b; };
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
extern f32 game_pictureTime;
extern char gameRandom[];
f32 Random_float(void *, f32, f32);
void *_Znwj(unsigned int);
void _ZdlPv(void *);
void AreaPath_construct(void *, int, u128, int, u128, int, float);
void AreaPath_destruct(Path *);
void routeSlot_set(Path **, Path *);
Obj *monkeyProcess_createWalk(Owner *, Path *, int);
int monkeyTask_update(Obj **, int, int, int);
int monkeyProcess_update(Action *, int);

int monkey_IdleProcess_walk(Action *p, int arg)
{
    Owner *owner = p->owner;
    if (!p->task) {
        Data *data = owner->data;
        Source *source = owner->source;
        int equal = sameName(p->key.a, source->key.a) && sameName(p->key.b, source->key.b);
        if (equal & 0xFF)
            p->remaining = Random_float(gameRandom, 1.0f, 5.0f);
        else
            p->remaining = Random_float(gameRandom, data->minimum, data->maximum);
        Owner *current = p->owner;
        u128 pos = current->body->pos;
        Vec dir = current->body->dir;
        Vec offset = __builtin_mips5900_vmulf(15, dir, 160.0f, dir);
        Vec goal = __builtin_mips5900_vadd(15, (Vec)pos, offset, offset);
        Path *n = (Path *)_Znwj(sizeof(Path));
        int value = current->arg2C;
        AreaPath_construct(n, current->target, pos, value, (u128)goal, 1, 80.0f);
        routeSlot_set(&p->path, n);
        Obj *task = monkeyProcess_createWalk(owner, p->path, 0);
        delete p->task;
        p->task = task;
    }
    if (monkeyTask_update(&p->task, arg, 0, 0)) {
        Path *old = p->path;
        if (old) {
            AreaPath_destruct(old);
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
        return monkeyProcess_update(p, arg);
    }
    p->remaining -= game_pictureTime;
    return 0;
}
}
