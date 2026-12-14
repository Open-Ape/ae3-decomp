// func_00561504: as func_0055861C, with the busy flag a word at +0x10.
struct X;
typedef int (X::*Fn)(int);
struct X {
    int unk0;
    int unk4;
    Fn fn;
    int busy;
};
extern "C" int func_00561504(X *self, int flags)
{
    if (self->busy == 0 && ((flags & 1) == 1 || ((flags >> 1) & 1)))
        return 1;
    Fn &f = self->fn;
    return (self->*f)(flags);
}
