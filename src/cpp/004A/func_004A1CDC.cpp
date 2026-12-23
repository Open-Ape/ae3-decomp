typedef unsigned char u8;
struct A {
    virtual int f0();
    virtual int f1();
    virtual int f2();
};
struct B {
    virtual int f0();
    virtual int f1();
    virtual int f2();
    virtual int f3();
    virtual int f4();
    virtual int f5();
    virtual int f6();
    virtual int f7();
};
struct Obj { B *b; A *a; };
struct Self { int pad; int *p; };
extern int D_006A6B80[];
extern int D_006A6B90[];
extern "C" void func_0018161C(int *, int, int, int, u8, u8);
static inline int callA(A *a) { return a->f2(); }
static inline int callB(B *b) { return b->f7(); }
extern "C" void func_004A1CDC(Self *self, Obj *obj, int idx, int k, u8 c, u8 d)
{
    int x = D_006A6B80[k];
    int r;
    if (idx == 0) r = callA(obj->a); else r = idx;
    int y = D_006A6B90[r];
    func_0018161C(self->p, callB(obj->b), y, x, c, d);
}
