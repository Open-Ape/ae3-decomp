/* matching device: -fno-schedule-insns preserves the instruction order. */
#include "common.h"

struct Name { u128 a, b; };

struct Vec_0048565C {
    void **start;
    void **finish;
    void **end_of_storage;
    s32 capacity() const { return end_of_storage - start; }
};

extern "C" {
extern char D_006C1480[];
void ***func_00281870();
void Octaword_fromText(Name *, const char *);
s32 func_0028197C(void ***, const Name *);
void func_002801EC(void *, s32);
void func_00485C84(void **, s32);
}

extern "C" void func_0048565C(Vec_0048565C *v)
{
    s32 i;
    for (i = 0; i < 9; i++) {
        void ***mgr = func_00281870();
        Name n;
        Octaword_fromText(&n, D_006C1480);
        /* matching device: retain the vector base across the index shift. */
        s32 id = func_0028197C(mgr, &n);
        void **base = v->start;
        s32 off = i * 4;
        func_002801EC((void *)id, (s32)*(void **)((u8 *)base + off));
    }
    s32 n = v->capacity();
    func_00485C84(v->start, n);
}
