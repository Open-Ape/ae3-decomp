// CatchAction_update: clears the owner's list at +0x40C, then calls the pointer-to-member at +0x140.
struct X;
typedef int (X::*Fn)();
struct Owner {
    char pad0[0x40C];
    void *list;
};
struct X {
    char pad0[0x20];
    Owner *owner;
    char pad24[0x11C];
    Fn fn;
};
extern "C" void AimList_update(void *list);
extern "C" int CatchAction_update(X *self)
{
    AimList_update(self->owner->list);

    return (self->*self->fn)();
}
