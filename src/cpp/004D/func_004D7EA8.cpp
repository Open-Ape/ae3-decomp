// func_004D7EA8: once the object at +0x14 is done (virtual +0xC), deletes it; then with the flag at +0x11 installs
// D_006DF540 (&X::func_004D7F84) and calls it, else returns func_00207AB4(owner, 0).
struct Obj {
    virtual ~Obj();
    virtual void v08();
    virtual int Busy();
};
struct X;
typedef int (X::*Fn)();
struct X {
    int unk0;
    int owner;
    Fn fn;
    bool unk10;
    bool next;
    char pad12[2];
    Obj *obj;
};
extern "C" void *func_00207AB4(int, int);
extern const Fn D_006DF540;
extern "C" int func_004D7EA8(X *self)
{
    if ((unsigned char)self->obj->Busy())
        return 0;
    delete self->obj;
    self->obj = 0;
    if (self->next) {
        Fn f = D_006DF540;
        self->fn = f;
        return (self->*self->fn)();
    }
    return (int)func_00207AB4(self->owner, 0);
}

