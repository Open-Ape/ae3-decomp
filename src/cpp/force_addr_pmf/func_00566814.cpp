// func_00566814: returns 1 when flag bit 1 is set, otherwise calls the pointer-to-member at +8.
struct X;
typedef int (X::*Fn)(int);
struct X {
    int unk0;
    int unk4;
    Fn fn;
};
extern "C" int func_00566814(X *self, int flags)
{
    if ((flags >> 1) & 1)
        return 1;
    Fn &f = self->fn;
    return (self->*f)(flags);
}
