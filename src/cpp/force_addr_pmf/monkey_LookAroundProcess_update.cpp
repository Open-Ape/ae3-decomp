// monkey_LookAroundProcess_update: returns 1 when flag bit 1 is set or the object at +4 (or its part at +0x20) is still busy;
// otherwise calls the pointer-to-member at +8.
struct X;
typedef int (X::*Fn)(int);
struct Obj {
    char pad0[0x20];
    void *part;
};
struct X {
    int unk0;
    Obj *obj;
    Fn fn;
};
extern "C" int senses_getAlarm(void *);
extern "C" int monkeyBody_canPickUpGadget(Obj *);
extern "C" int senses_getGirl(void *);
extern "C" int monkey_LookAroundProcess_update(X *self, int flags)
{
    if ((flags >> 1) & 1)
        return 1;
    Obj *o = self->obj;
    void *p = o->part;
    if (senses_getAlarm(p) || monkeyBody_canPickUpGadget(o) || senses_getGirl(p))
        return 1;
    Fn &f = self->fn;
    return (self->*f)(flags);
}
