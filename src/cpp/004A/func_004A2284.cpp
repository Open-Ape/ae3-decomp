typedef signed char s8;
struct C {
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
};
struct S {
    virtual int f0();
    virtual void f1(void *, C *);
};
extern s8 D_0072C918;
extern void *D_0072CA20;
extern char D_006A7110[];
extern "C" void *func_004A2284(S *self, void *a1, C *a2)
{
    if (a2->f15()) {
        self->f1(a1, a2);
        if (!D_0072C918) {
            D_0072CA20 = D_006A7110;
            D_0072C918 = 1;
        }
        return &D_0072CA20;
    }
    return 0;
}
