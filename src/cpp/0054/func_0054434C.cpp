#include "common.h"

/* Sizes inferred from the two array allocations. */
struct Name { u128 a, b; Name() {} };
struct Ref {
    void *p;
    int index;
    Ref() : p(0) {}
    ~Ref();
};

struct Object {
    void *vt;
    u8 pad[0x5C];
    u8 part[0x150];
    Name *names;
    int count;
    Ref *refs;
    int used;
};

extern "C" {
extern u8 D_006B0450[];
extern char D_006F95C0[];
void func_0020AE70(Object *, const char *, s32, const Name *, s32);
void func_00544480(void *);

void func_0054434C(Object *p, const Name *key, const Name *names, s32 count)
{
    func_0020AE70(p, D_006F95C0, 0x1C0, key, 5);
    p->vt = D_006B0450;
    func_00544480(p->part);

    {
        /* matching device: preserve the name slot in s3 across the first allocation. */
        register Name **first asm("s3") = &p->names;
        asm("" : "+r"(first));
        *first = new Name[count];
    }
    p->count = count;

    {
        /* matching device: reuse s3 for the reference slot across the second allocation. */
        register Ref **second asm("s3") = &p->refs;
        asm("" : "+r"(second));
        *second = new Ref[count];
    }
    p->used = 0;

    for (int i = 0; i < count; ++i) {
        p->names[i] = names[i];
    }
}
}
