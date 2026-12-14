// func_00578AF4: creates the request at +8 on first use (0x1C bytes, func_0057880C), then polls it through
// func_003161B8; when it has finished returns its result (flag bits 0/1) or func_00316174's.
struct Obj {
    virtual ~Obj();
};
struct Holder {
    Obj *p;
    int result;
};
struct X {
    int unk0;
    void *owner;
    Holder h;
    int arg;
};
extern "C" void *_Znwj(unsigned int);
extern "C" void func_0057880C(void *, void *, int, int);
extern "C" int func_003161B8(Holder *, int, int, int);
extern "C" int func_00316174(X *, int);
extern "C" int func_00578AF4(X *self, int flags)
{
    void *owner = self->owner;
    if (self->h.p == 0) {
        void *n = _Znwj(0x1C);
        func_0057880C(n, owner, self->arg, 1);
        delete self->h.p;
        self->h.p = (Obj *)n;
    }
    int done = func_003161B8(&self->h, flags, 0, 0);
    int r = 0;
    if (done) {
        if ((flags & 1) == 1 || ((flags >> 1) & 1))
            r = self->h.result;
        else
            r = func_00316174(self, flags);
    }
    return r;
}

