// func_0056F5B8: when not busy and flag bit 0 or 1 is set returns 1; otherwise refreshes the object at +4 and calls the
// pointer-to-member at +8.
struct X;
typedef int (X::*Fn)(int);
struct X {
    int unk0;
    void *obj;
    Fn fn;
    int busy;
};
extern "C" int func_0031773C(void *);
extern "C" void func_00310650(void *);
extern "C" int func_0056F5B8(X *self, int flags)
{
    void *o = self->obj;
    if (self->busy == 0 && ((flags & 1) == 1 || ((flags >> 1) & 1)))
        return 1;
    if (func_0031773C(o))
        func_00310650(o);
    Fn &f = self->fn;
    return (self->*f)(flags);
}
