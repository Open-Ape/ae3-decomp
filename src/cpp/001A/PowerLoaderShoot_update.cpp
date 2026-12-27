struct S;
struct O {
    virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3();
    virtual void f4(); virtual void f5();
    virtual int f6(S *s, int v);
};
struct S { int v; O *o; };



/* Delegates each shooting action update to the action machine's current state. */
extern "C" int PowerLoaderShoot_update(void *self, S *s)
{
    s->o->f6(s, s->v);
    return 0;
}
