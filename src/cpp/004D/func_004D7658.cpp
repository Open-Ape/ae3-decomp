// func_004D7658: unless func_0026CC60 is busy, creates the object at +0x14 (func_0010BD24) and starts it, then installs
// the handler D_006DF338 and returns its result; without an object reports func_004D7780 to the owner at +4.
struct X;
typedef int (X::*Fn)();
struct Obj {
    virtual void v0();
    virtual void v4();
    virtual void Start();
};
struct X {
    int unk0;
    int owner;
    Fn fn;
    int unk10;
    Obj *obj;
};
extern "C" int func_0026CC60(void);
extern "C" void func_00203660(void);
extern "C" Obj *func_0010BD24(void);
extern "C" int func_004D7780(X *);
extern "C" void func_0020C2D8(int, int);
extern const Fn D_006DF338;
extern "C" int func_004D7658(X *self)
{
    if (func_0026CC60() == 0) {
        func_00203660();
        Obj *o = func_0010BD24();
        self->obj = o;
        if (o != 0) {
            o->Start();
            self->fn = D_006DF338;
            return (self->*self->fn)();
        }
        int owner = self->owner;
        func_0020C2D8(owner, func_004D7780(self));
    }
    return 0;
}
