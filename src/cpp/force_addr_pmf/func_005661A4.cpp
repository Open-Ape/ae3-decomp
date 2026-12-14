// func_005661A4: 1 when flag bit 0 or 1 is set, otherwise the result of the pointer-to-member at +8; a non-zero
// result also calls func_00316794 on the owner's +0x20.
struct X;
typedef int (X::*Fn)(int);
struct Owner {
    char pad0[0x20];
    void *f20;
};
struct X {
    int unk0;
    Owner *owner;
    Fn fn;
};
extern "C" void func_00316794(void *);
extern "C" int func_005661A4(X *self, int flags)
{
    register int r asm("s0"); /* matching device: register pin */
    if ((flags & 1) != 1) {
        if ((flags >> 1) & 1) {
            r = 1;
        } else {
            Fn &f = self->fn;
            r = (self->*f)(flags);
        }
    } else {
        r = 1;
    }
    if (r != 0)
        func_00316794(self->owner->f20);
    return r;
}
