// func_005713AC: calls the pointer-to-member at +0x30 and clears the flag at +0x40.
struct X;
typedef void (X::*Fn)();
struct X {
    char pad0[0x30];
    Fn fn;
    char pad38[8];
    bool pending;
};
extern "C" void func_005713AC(X *self)
{
    Fn &f = self->fn;
    (self->*f)();
    self->pending = false;
}
