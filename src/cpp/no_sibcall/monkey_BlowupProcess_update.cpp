// monkey_BlowupProcess_update: starts the request at +0x10 once (monkeyProcess_createNormal; returns 2 when it was already started and 1 for
// flag bits 0/1), then polls it through monkeyTask_update and returns monkeyProcess_update's result when it has finished.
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
extern "C" Obj *monkeyProcess_createNormal(int, int, int, int, int);
extern "C" int monkeyTask_update(Holder *, int, int, int);
extern "C" int monkeyProcess_update(X *, int);
extern "C" int monkey_BlowupProcess_update(X *self, int flags)
{
    Holder *h = &self->h;
    if (self->h.p == 0) {
        if (self->started)
            return 2;
        if ((flags & 1) == 1 || ((flags >> 1) & 1))
            return 1;
        Obj *n = monkeyProcess_createNormal(self->owner, 0, self->arg8, self->argC, 0);
        delete self->h.p;
        self->h.p = n;
        self->started = 1;
    }
    if (monkeyTask_update(h, flags, 0, 0))
        return monkeyProcess_update(self, flags);
    return 0;
}




