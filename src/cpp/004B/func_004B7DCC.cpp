typedef signed char s8;
struct C {
    virtual int f0();
    virtual int f1();
    virtual int f2();
    virtual int f3();
    virtual int f4();
    virtual int f5();
    virtual int f6();
    virtual int f7(void *);
};
struct S {
    virtual int f0();
    virtual void f1(void *, C *);
};
extern s8 D_0072CC70;
extern void *D_0072CF00;
extern char D_006A9C38[];
extern s8 D_0072CC80;
extern void *D_0072D148;
extern char D_006A9C68[];

extern "C" void *func_004B7DCC(S *self, void *a1, C *a2)
{
    a2->f5();
    if (a2->f7(a1)) {
        self->f1(a1, a2);
        if (!D_0072CC80) {
            D_0072D148 = D_006A9C68;
            D_0072CC80 = 1;
        }
        return &D_0072D148;
    }
    return 0;
}
