// monkey_TurnProcess_update: without a pointer-to-member at +8 it calls Puppet_setDirection on the owner's +0x14 and the vector at
// +0x40 and returns 2; otherwise, unless busy with flag bit 1 set (returns 1), calls the pointer-to-member.
typedef unsigned int u128 __attribute__((mode(TI)));
struct X;
typedef int (X::*Fn)(int);
struct Owner {
    char pad0[0x14];
    void *f14;
};
struct X {
    int unk0;
    Owner *owner;
    Fn fn;
    int busy;
    bool IsSet() const { return fn != 0; }
    char pad14[0x2C];
    u128 v40;
};
extern "C" void Puppet_setDirection(void *, u128);
extern "C" int monkey_TurnProcess_update(X *self, int flags)
{
    if (!self->IsSet()) {
        Puppet_setDirection(self->owner->f14, self->v40);
        return 2;
    }
    if (self->busy == 0 && ((flags >> 1) & 1))
        return 1;
    Fn &f = self->fn;
    return (self->*f)(flags);
}
