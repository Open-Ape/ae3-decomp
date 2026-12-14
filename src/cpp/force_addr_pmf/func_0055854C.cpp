// func_0055854C: without a pointer-to-member at +8 it calls func_00276538 on the owner's +0x14 and the vector at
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
extern "C" void func_00276538(void *, u128);
extern "C" int func_0055854C(X *self, int flags)
{
    if (!self->IsSet()) {
        func_00276538(self->owner->f14, self->v40);
        return 2;
    }
    if (self->busy == 0 && ((flags >> 1) & 1))
        return 1;
    Fn &f = self->fn;
    return (self->*f)(flags);
}
