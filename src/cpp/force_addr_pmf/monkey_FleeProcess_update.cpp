// monkey_FleeProcess_update: returns 0 while the owner has nothing at +0x30; when not busy and flag bit 0 or 1 is set returns 1;
// otherwise calls the pointer-to-member at +8.
struct X;
typedef int (X::*Fn)(int);
struct Owner {
    char pad0[0x30];
    void *f30;
};
struct X {
    int unk0;
    Owner *owner;
    Fn fn;
    int busy;
};
extern "C" int monkey_FleeProcess_update(X *self, int flags)
{
    if (self->owner->f30 == 0)
        return 0;
    if (self->busy == 0 && ((flags & 1) == 1 || ((flags >> 1) & 1)))
        return 1;
    Fn &f = self->fn;
    return (self->*f)(flags);
}
