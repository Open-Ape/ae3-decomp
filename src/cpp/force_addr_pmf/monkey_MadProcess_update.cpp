// monkey_MadProcess_update: when not busy and flag bit 0 or 1 is set returns 1; otherwise refreshes the object at +4 and calls the
// pointer-to-member at +8.
struct X;
typedef int (X::*Fn)(int);
struct X {
    int unk0;
    void *obj;
    Fn fn;
    int busy;
};
extern "C" int monkeyBody_seesFriend(void *);
extern "C" void monkeyBody_endMadness(void *);
extern "C" int monkey_MadProcess_update(X *self, int flags)
{
    void *o = self->obj;
    if (self->busy == 0 && ((flags & 1) == 1 || ((flags >> 1) & 1)))
        return 1;
    if (monkeyBody_seesFriend(o))
        monkeyBody_endMadness(o);
    Fn &f = self->fn;
    return (self->*f)(flags);
}
