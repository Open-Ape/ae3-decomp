#include "common.h"

typedef struct { u128 a, b; } Name;
typedef struct {
    void *vtable;
    char *actor;
    void *task;
    int state;
    char *data;
    u8 flag;
} Action;

extern const Name D_007086C0;
void *monkeyJump_find(const Name *);
void *monkeyProcess_createHopWithJump(char *, s128, u8, void *);
s32 monkeyTask_update(void **, int, int, int);
void monkey_createGenerator(char *, char *, char *);

/* Lets the monkey jump to its hiding place; there it is removed, and a generator is made that can bring it out again. */
int monkey_RouteHideProcess_update(Action *p, int arg)
{
    char *actor = p->actor;
    if (!p->task) {
        Name name = D_007086C0;
        void *task = monkeyProcess_createHopWithJump(actor, *(s128 *)(p->data + 0x20), p->flag, monkeyJump_find(&name));
        void *old = p->task;
        if (old)
            (*(void (***)(void *))old)[1](old);
        p->task = task;
    }
    if (monkeyTask_update(&p->task, arg, 0, 0)) {
        char *a;
        if (p->state == 2) {
            a = *(char **)(p->data + 0x48);
            /* matching device: form the third pointer before the second. */
            register char *last asm("a2") = a + 0x40;
            __asm__("" : "+r"(last));
            monkey_createGenerator(a, a + 0x20, last);
            actor[0x3C] = 1;
        } else {
            return 1;
        }
    }
    return 0;
}
