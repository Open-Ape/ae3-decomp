#include "common.h"

typedef struct { s128 words[2]; } Key;
typedef struct {
    void *vtable;
    Key key;
    void *handle;
    unsigned char active, pad[15], ready;
} Object;

extern char D_006AF400[], D_006EB940[];
extern void Octaword_fromText(Key *, char *);
extern int func_0037052C(void *);
extern void func_00362D14(void *, int);
extern void func_00362C1C(void *);
extern void _ZdlPv(void *);

static inline __attribute__((always_inline)) void destroy(Object *p)
{
    Key empty;

    p->vtable = D_006AF400;
    Octaword_fromText(&empty, D_006EB940);
    p->key = empty;
    if ((unsigned char)func_0037052C(p->handle)) {
        func_00362D14(p->handle, 0);
        func_00362C1C(p->handle);
        Octaword_fromText(&empty, D_006EB940);
        p->key = empty;
    }
    p->ready = p->active = 0;
}

void func_0025A93C(Object *p)
{
    destroy(p);
}

void func_0025A9DC(Object *p)
{
    destroy(p);
}

void func_0025AA7C(Object *p)
{
    destroy(p);
    _ZdlPv(p);
}
