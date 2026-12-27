struct Y;
struct X;
typedef void (Y::*PostFn)(X *);
typedef int (X::*StepFn)(PostFn *);

struct A { virtual void f0(); virtual void f1(); virtual int get(); };
struct B {
    virtual void f0(); virtual void f1();
    virtual int begin(X *x, int t, int idx);
    virtual void end(X *x, int t, int idx, int u, int r);
};
struct X {
    Y *y; A *a; B *b;
    Y *getY() { return y; }
};

extern StepFn zak_sky_nrm_handlers_object[];
extern StepFn enemy_Action_EventHandlers[];


/* Dispatches an approved action event, runs any deferred callback and reports the result to the tracer. */
extern "C" int enemy_ActionMachine_dispatch(X *x, int idx)
{
    int r = 0;
    int t = x->a->get();
    int u = x->b->begin(x, t, idx);
    PostFn pm = 0;
    if (u) r = (x->*enemy_Action_EventHandlers[idx])(&pm);
    if (pm) (x->getY()->*pm)(x);
    x->b->end(x, t, idx, u, r);
    return r;
}
