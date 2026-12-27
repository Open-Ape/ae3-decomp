// monkey_BerserkProcess_update: calls the pointer-to-member at +8 with flag bits 0 and 1 cleared; on a non-zero result with a
// target at +0x70 it also calls monkeyBody_findTriangle(owner, target).
struct X;
typedef int (X::*Fn)(int);
struct X {
    int unk0;
    void *owner;
    Fn fn;
    char pad10[0x60];
    void *target;
};
extern "C" int monkeyBody_findTriangle(void *, void *);
extern "C" int monkey_BerserkProcess_update(X *self, int flags)
{
    flags &= ~1;
    flags &= ~2;
    Fn &f = self->fn;
    int r = (self->*f)(flags);
    if (r != 0 && self->target != 0)
        monkeyBody_findTriangle(self->owner, self->target);
    return r;
}
