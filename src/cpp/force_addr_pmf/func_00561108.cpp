// func_00561108: returns 1 when flag bit 1 is set or the object at +4 (or its part at +0x20) is still busy;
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
extern "C" int func_003167B0(void *);
extern "C" int func_003102F0(Obj *);
extern "C" int func_003168B8(void *);
extern "C" int func_00561108(X *self, int flags)
{
    if ((flags >> 1) & 1)
        return 1;
    Obj *o = self->obj;
    void *p = o->part;
    if (func_003167B0(p) || func_003102F0(o) || func_003168B8(p))
        return 1;
    Fn &f = self->fn;
    return (self->*f)(flags);
}
