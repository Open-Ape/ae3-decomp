#include "common.h"
extern "C" {
void func_00263B08(void *) throw();
extern s32 D_00649690;
void func_00513388(void *) throw();
void func_00512100(void *, void *, s32) throw();
void func_005120B0(void *) throw();
void func_0036CD6C(void *) throw();
void func_00513824(void *, void *, s32) throw();
void func_005137E4(void *) throw();
void func_005138B4(s32 *, s32) throw();
void func_00513894(s32 *, s32) throw();
void func_00513874(s32 *, s32) throw();
void func_00513854(s32 *, s32) throw();
void func_00513834(s32 *, s32) throw();
void func_005137B4(s32 *, s32) throw();
void func_00513794(s32 *, s32) throw();
}
void operator delete(void *) throw();

#define VEC(name, fn)                                 \
    struct name {                                     \
        s32 *start, *end, *cap;                       \
        static void Release(s32 *p, s32 n) throw() { fn(p, n); } \
        ~name() throw() { Release(start, cap - start); }   \
    }
VEC(VecA, func_00513794);
struct Vec { s32 *start, *end, *cap; };
typedef Vec VecB, VecC, VecD, VecE, VecF, VecG;

extern "C" void func_0024B92C(void *) throw();
extern char D_006AF558[];
struct MotStreamChunkHandler {
    void *vt;
    u8 pad04[0x10];
    ~MotStreamChunkHandler() throw() { vt = D_006AF558; func_0024B92C(this); }
};
struct Tree {
    s32 f0;
    void *root, *end;
    u8 padC[0x10];
};
struct Obj {
    ~Obj() throw() { func_00513388(this); }
};
struct State {
    s32 f0, f4;
};
struct Range {
    void *start, *end;
};
struct B_00263840 {
    u8 pad[0x20];
    VecA a;
    MotStreamChunkHandler base;
    VecB b;
    Tree tree;
    VecC c;
    VecD d;
    VecE e;
    VecF f;
    VecG g;
    Obj *obj;
    State state;
    Range range;
    ~B_00263840() throw();
};

B_00263840::~B_00263840() throw()
{
    /* matching device: retain the incoming pointer for member addresses */
    register B_00263840 *basePtr asm("a0") = this;

    Range *r = &basePtr->range;
    State *s = &basePtr->state;
    Tree *t = &basePtr->tree;
    func_00263B08(basePtr);
    /* matching device: keep the owned object in s0 for both cleanup calls */
    register Obj *owned asm("s0") = obj;
    __asm__("" : "+r"(owned));
    delete owned;
    D_00649690 = 0;
    func_00512100(range.start, range.end, 0);
    func_005120B0(r);
    func_0036CD6C(s);
    func_005138B4(g.start, g.cap - g.start);
    func_00513894(f.start, f.cap - f.start);
    func_00513874(e.start, e.cap - e.start);
    func_00513854(d.start, d.cap - d.start);
    func_00513834(c.start, c.cap - c.start);
    func_00513824(tree.root, tree.end, 0);
    func_005137E4(t);
    func_005137B4(b.start, b.cap - b.start);
}
