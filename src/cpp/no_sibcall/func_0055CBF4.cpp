// func_0055CBF4: starts the request at +0x10 once (func_0030CACC; returns 2 when it was already started and 1 for
// flag bits 0/1), then polls it through func_003161B8 and returns func_00316174's result when it has finished.
struct Obj {
    virtual ~Obj();
};
struct Holder {
    Obj *p;
    int result;
};
struct X {
    int unk0;
    int owner;
    int arg8;
    int argC;
    Holder h;
    bool started;
};
extern "C" Obj *func_0030CACC(int, int, int, int, int);
extern "C" int func_003161B8(Holder *, int, int, int);
extern "C" int func_00316174(X *, int);
extern "C" int func_0055CBF4(X *self, int flags)
{
    Holder *h = &self->h;
    if (self->h.p == 0) {
        if (self->started)
            return 2;
        if ((flags & 1) == 1 || ((flags >> 1) & 1))
            return 1;
        Obj *n = func_0030CACC(self->owner, 0, self->arg8, self->argC, 0);
        delete self->h.p;
        self->h.p = n;
        self->started = 1;
    }
    if (func_003161B8(h, flags, 0, 0))
        return func_00316174(self, flags);
    return 0;
}




