// func_004D715C: starts the two fades (0 to 0.083) and installs the next handler: D_006DF2B0 (&X::func_004D7414)
// when the flag at +0x10 is set, else D_006DF2B8 (&X::func_004D7358) after entities_setRunningKinds(0); then calls it.
struct X;
typedef int (X::*Fn)();
struct X {
    int unk0;
    int unk4;
    Fn fn;
    bool flag;
};
extern "C" void func_002ABCA0(int, float, float);
extern "C" void func_002B8354(int, float, float);
extern "C" void entities_setRunningKinds(int);
extern "C" int D_006A3318;
extern "C" int D_006A331C;
extern const Fn D_006DF2B0;
extern const Fn D_006DF2B8;
extern "C" int func_004D715C(X *self)
{
    float to = 0.083f;
    float from = 0.0f;
    func_002ABCA0(D_006A3318, from, to);
    func_002B8354(D_006A331C, from, to);
    if (self->flag) {
        self->fn = D_006DF2B0;
    } else {
        entities_setRunningKinds(0);
        self->fn = D_006DF2B8;
    }
    return (self->*self->fn)();
}

