// monkey_JumpProcess_update: when not busy and flag bit 0 or 1 is set returns 1; otherwise calls the pointer-to-member at +8.
struct X;
typedef int (X::*Fn)(int);
struct X {
    int unk0;
    int unk4;
    Fn fn;
    char pad10[0x64];
    unsigned char busy;
};
extern "C" int monkey_JumpProcess_update(X *self, int flags)
{
    if (self->busy == 0 && ((flags & 1) == 1 || ((flags >> 1) & 1)))
        return 1;
    Fn &f = self->fn;
    return (self->*f)(flags);
}
