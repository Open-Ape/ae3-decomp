// func_004D7358: fades in (0.5) or out (1.0) depending on func_00236738, installs the handler D_006DF2E8
// (&X::func_004D7658) and calls it.
struct X;
typedef void (X::*Fn)();
struct X {
    int unk0;
    int unk4;
    Fn fn;
};
extern "C" int func_00236738(void);
extern "C" void func_0026CDE0(float);
extern "C" void func_0026CCF0(float);
extern "C" void func_00202DE8(float, float);
extern const Fn D_006DF2E8;
extern "C" void func_004D7358(X *self)
{
    float t;
    if (func_00236738()) {
        t = 0.5f;
        func_0026CDE0(t);
    } else {
        t = 1.0f;
        func_0026CCF0(t);
    }
    func_00202DE8(0.0f, t);
    self->fn = D_006DF2E8;
    (self->*self->fn)();
}
