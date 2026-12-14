// func_004D8148: calls the pointer-to-member at +8; when it returns an object, calls func_0020318C. Returns the object.
struct X;
typedef void *(X::*Fn)();
struct X {
    int unk0;
    int unk4;
    Fn fn;
};
extern "C" void func_0020318C(void);
extern "C" void *func_004D8148(X *self)
{

    void *r = (self->*self->fn)();
    if (r != 0)
        func_0020318C();
    return r;
}
