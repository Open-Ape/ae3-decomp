// monkey_MgsProcess_update: calls the pointer-to-member at +0x30 and clears the flag at +0x40.
struct X;
typedef int (X::*Fn)();
struct X {
    char pad0[0x30];
    Fn fn;
    char pad38[8];
    bool pending;
};
extern "C" int monkey_MgsProcess_update(X *self)
{
    Fn &f = self->fn;
    int result = (self->*f)();
    self->pending = false;
    return result;
}
