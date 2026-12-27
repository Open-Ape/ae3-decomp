// monkey_ShieldProcess_update: 1 when flag bit 0 or 1 is set, otherwise the result of the pointer-to-member at +8; on a non-zero
// result with the flag at +0x3C set it passes the name at +0x80 of the object at +0x10 to Puppet_detachModel (owner's
// +0x14) and clears the flag.
typedef unsigned int u128 __attribute__((mode(TI)));
struct Name {
    u128 a, b;
};
struct Item {
    char pad0[0x80];
    Name name;
};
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
    Item *item;
    char pad14[0x28];
    bool pending;
};
extern "C" int Puppet_detachModel(void *, const Name &); // checked-in C definition declares only the first parameter
extern "C" int monkey_ShieldProcess_update(X *self, int flags)
{
    int r;
    if ((flags & 1) == 1 || ((flags >> 1) & 1)) {
        r = 1;
    } else {
        Fn &f = self->fn;
        r = (self->*f)(flags);
    }
    if (r != 0 && self->pending) {
        Puppet_detachModel(self->owner->f14, self->item->name);
        self->pending = false;
    }
    return r;
}
