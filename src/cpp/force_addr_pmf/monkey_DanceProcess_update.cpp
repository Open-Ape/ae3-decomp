// monkey_DanceProcess_update: 1 when flag bit 0 or 1 is set, otherwise the result of the pointer-to-member at +8; a non-zero
// result also calls senses_switchOn on the owner's +0x20.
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
extern "C" void senses_switchOn(void *);
extern "C" int monkey_DanceProcess_update(X *self, int flags)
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
        senses_switchOn(self->owner->f20);
    return r;
}
