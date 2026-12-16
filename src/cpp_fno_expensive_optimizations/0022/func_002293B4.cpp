/* matching device: -Os -G0 -fno-expensive-optimizations for instruction scheduling and register allocation. */
#include "common.h"

struct Vec {
    s32 *start, *finish, *cap;
};
struct Temp { s32 data[2]; };

extern "C" {
void *func_00252E1C();
void func_00252CBC(void *, s32, s32);
void *func_00252CD8(void *, s32, s32);
void func_0026E704(void *, void *);
void func_0026EA7C(void *);
void func_0026E7D8(void *);
void func_00252C88(void *, s32);
void func_0048C270(s32 *, s32);
}

struct B_002293B4 {
    s32 id;
    s32 loaded;
    Vec a, b;
    B_002293B4();
    ~B_002293B4();
};

B_002293B4::~B_002293B4()
{
    void *m = func_00252E1C();
    struct { s32 *i, *j; Temp t; } work;
    {
        /* matching device: use t6 for the initial iterator comparison. */
        register s32 *start asm("t6") = a.start;
        s32 *end = a.finish;
        work.i = start;
        /* matching device: keep the stack iterator separate from the loop cursor. */
        while (0) {}
        if (start != end) {
            /* matching device: carry the cursor into the loop in t7. */
            register s32 *p asm("t7") = start;
            /* matching device: preserve the move from the initial iterator. */
            __asm__("" : "+r"(p));
            do {
                func_00252CBC(m, id, *p);
                p = ++work.i;
            } while (p != a.finish);
        }
    }
    {
        /* matching device: use t6 for the second iterator comparison. */
        register s32 *start asm("t6") = b.start;
        s32 *end = b.finish;
        work.j = start;
        /* matching device: retain the second stack iterator across the calls. */
        while (0) {}
        if (start != end) {
            /* matching device: use t7 for the second loop cursor. */
            register s32 *p asm("t7") = start;
            /* matching device: preserve the move from the initial iterator. */
            __asm__("" : "+r"(p));
            do {
                func_0026E704(&work.t, func_00252CD8(m, id, *p));
                func_0026EA7C(&work.t);
                func_00252CBC(m, id, *work.j);
                func_0026E7D8(&work.t);
                p = ++work.j;
            } while (p != b.finish);
        }
    }
    func_00252C88(m, id);
    func_0048C270(b.start, b.cap - b.start);
    s32 *base = a.start;
    func_0048C270(base, a.cap - base);
}
