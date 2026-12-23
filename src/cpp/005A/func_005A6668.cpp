// func_005A6668: calls the pointer-to-member at +0x2C.
struct X;
typedef int (X::*Fn)();
struct X {
    char pad0[0x2C];
    Fn fn;
};
extern "C" int func_005A6668(X *self)
{
    return (self->*self->fn)();
}
