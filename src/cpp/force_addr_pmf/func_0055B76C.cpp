// func_0055B76C: calls the pointer-to-member at +8 with flag bits 0 and 1 cleared; on a non-zero result with a
// target at +0x70 it also calls func_0030FFD0(owner, target).
struct X;
typedef int (X::*Fn)(int);
struct X {
    int unk0;
    void *owner;
    Fn fn;
    char pad10[0x60];
    void *target;
};
extern "C" int func_0030FFD0(void *, void *);
extern "C" int func_0055B76C(X *self, int flags)
{
    flags &= ~1;
    flags &= ~2;
    Fn &f = self->fn;
    int r = (self->*f)(flags);
    if (r != 0 && self->target != 0)
        func_0030FFD0(self->owner, self->target);
    return r;
}
