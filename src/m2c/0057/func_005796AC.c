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
void *func_00317A3C(const Name *);
void *func_0030C2E8(char *, s128, u8, void *);
s32 func_003161B8(void **, int, int, int);
void func_00318148(char *, char *, char *);

int func_005796AC(Action *p, int arg)
{
    char *actor = p->actor;
    if (!p->task) {
        Name name = D_007086C0;
        void *task = func_0030C2E8(actor, *(s128 *)(p->data + 0x20), p->flag, func_00317A3C(&name));
        void *old = p->task;
        if (old)
            (*(void (***)(void *))old)[1](old);
        p->task = task;
    }
    if (func_003161B8(&p->task, arg, 0, 0)) {
        char *a;
        if (p->state == 2) {
            a = *(char **)(p->data + 0x48);
            /* matching device: form the third pointer before the second. */
            register char *last asm("a2") = a + 0x40;
            __asm__("" : "+r"(last));
            func_00318148(a, a + 0x20, last);
            actor[0x3C] = 1;
        } else {
            return 1;
        }
    }
    return 0;
}
