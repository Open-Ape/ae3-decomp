// func_005A6668: calls the pointer-to-member at +0x2C.
struct X;
typedef void (X::*Fn)();
struct X {
    char pad0[0x2C];
    Fn fn;
};
extern "C" void func_005A6668(X *self)
{
    (self->*self->fn)();
}
