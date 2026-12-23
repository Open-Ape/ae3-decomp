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

extern const State D_00705348;
extern char D_00705350[];
extern char D_00705368[];
void func_00276234(void *, u128 *);
void Octaword_fromText(Name *, const char *);
int func_00276B68(void *, Name *, int, int, f32);
void func_002767F4(void *);
f32 func_002773D4(void *, int, int);
int func_00316174(void *, int);

int func_0055EEB0(Action *p, int arg)
{
    void *obj = *(void **)(p->actor + 0x14);
    Name name;
    State copy, next;
    u128 pos = p->node->pos;
    func_00276234(obj, &pos);
    p->node = (Node *)*p->node->next;
    Octaword_fromText(&name, p->flag ? D_00705350 : D_00705368);
    if (func_00276B68(obj, &name, 0, 0, 0.0f))
        func_002767F4(obj);
    func_002773D4(obj, 0, 0);
    next = D_00705348;
    p->state.first = next.first;
    copy.first = next.first;
    p->state.second = next.second;
    copy.second = next.second;
    return func_00316174(p, arg);
}
