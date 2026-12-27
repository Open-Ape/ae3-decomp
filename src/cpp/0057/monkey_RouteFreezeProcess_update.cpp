// monkey_RouteFreezeProcess_update: creates the request at +8 on first use (0x1C bytes, monkey_RouteMotionProcess_construct), then polls it through
// monkeyTask_update; when it has finished returns its result (flag bits 0/1) or monkeyProcess_update's.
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
extern "C" void monkey_RouteMotionProcess_construct(void *, void *, int, int);
extern "C" int monkeyTask_update(Holder *, int, int, int);
extern "C" int monkeyProcess_update(X *, int);
extern "C" int monkey_RouteFreezeProcess_update(X *self, int flags)
{
    void *owner = self->owner;
    if (self->h.p == 0) {
        void *n = _Znwj(0x1C);
        monkey_RouteMotionProcess_construct(n, owner, self->arg, 1);
        delete self->h.p;
        self->h.p = (Obj *)n;
    }
    int done = monkeyTask_update(&self->h, flags, 0, 0);
    int r = 0;
    if (done) {
        if ((flags & 1) == 1 || ((flags >> 1) & 1))
            r = self->h.result;
        else
            r = monkeyProcess_update(self, flags);
    }
    return r;
}

