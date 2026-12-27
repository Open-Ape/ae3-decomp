#include "common.h"

typedef struct { int first, second; } State;
typedef struct { s128 a, b; } Name;
typedef struct {
    char pad[0x20];
    u128 pos;
    char pad2[0x20];
    int *next;
} Node;
typedef struct {
    void *vt;
    char *actor;
    State state;
    char pad[8];
    u8 flag;
    char pad2[0xF];
    Node *node;
} Action;

extern const State monkey_RopeProcess_Step_Turn;
extern char D_00705350[];
extern char D_00705368[];
void Puppet_setPosition(void *, u128 *);
void Octaword_fromText(Name *, const char *);
int Puppet_setMotion(void *, Name *, int, int, f32);
void Puppet_applyMotions(void *);
f32 Puppet_getMotionLength(void *, int, int);
int monkeyProcess_update(void *, int);

/* First step of the monkey on the rope: puts it on the first point and starts its trick motion or tightrope walk. */
int monkey_RopeProcess_mountRope(Action *p, int arg)
{
    void *obj = *(void **)(p->actor + 0x14);
    Name name;
    State copy, next;
    u128 pos = p->node->pos;
    Puppet_setPosition(obj, &pos);
    p->node = (Node *)*p->node->next;
    Octaword_fromText(&name, p->flag ? D_00705350 : D_00705368);
    if (Puppet_setMotion(obj, &name, 0, 0, 0.0f))
        Puppet_applyMotions(obj);
    Puppet_getMotionLength(obj, 0, 0);
    next = monkey_RopeProcess_Step_Turn;
    p->state.first = next.first;
    copy.first = next.first;
    p->state.second = next.second;
    copy.second = next.second;
    return monkeyProcess_update(p, arg);
}
