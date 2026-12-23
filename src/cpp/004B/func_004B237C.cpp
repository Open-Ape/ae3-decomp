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
    virtual int f8();
    virtual int f9();
    virtual int f10();
    virtual int f11();
    virtual int f12();
    virtual int f13();
    virtual int f14();
    virtual int f15();
    virtual int f16();
    virtual int f17();
    virtual int f18();
    virtual int f19();
    virtual int f20();
    virtual int f21();
    virtual int f22();
    virtual int f23();
    virtual int f24();
    virtual int f25();
    virtual int f26();
    virtual int f27();
    virtual int f28();
    virtual int f29();
    virtual int f30();
    virtual int f31();
    virtual int f32();
    virtual int f33();
    virtual int f34();
    virtual int f35();
    virtual int f36();
    virtual int f37();
    virtual int f38();
    virtual int f39();
    virtual int f40();
    virtual int f41();
    virtual int f42();
    virtual int f43();
    virtual int f44();
    virtual int f45();
    virtual int f46();
    virtual int f47();
    virtual int f48();
};
struct Obj { B *b; A *a; };
struct Self { int pad; int *p; };
extern int D_006A8558[];
extern int D_006A85A8[];
extern "C" void func_0018161C(int *, int, int, int, u8, u8);
static inline int callA(A *a) { return a->f2(); }
static inline int callB(B *b) { return b->f48(); }
extern "C" void func_004B237C(Self *self, Obj *obj, int idx, int k, u8 c, u8 d)
{
    int x = D_006A8558[k];
    int r;
    if (idx == 0) r = callA(obj->a); else r = idx;
    int y = D_006A85A8[r];
    func_0018161C(self->p, callB(obj->b), y, x, c, d);
}
