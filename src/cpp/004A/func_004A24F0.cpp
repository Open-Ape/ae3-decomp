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
};
struct S {
    virtual int f0();
    virtual void f1(void *, C *);
};
extern s8 D_0072CB90;
extern void *D_0072CA28;
extern char D_006A70D8[];
extern "C" void *func_004A24F0(S *self, void *a1, C *a2)
{
    if (a2->f8()) {
        self->f1(a1, a2);
        if (!D_0072CB90) {
            D_0072CA28 = D_006A70D8;
            D_0072CB90 = 1;
        }
        return &D_0072CA28;
    }
    return 0;
}
