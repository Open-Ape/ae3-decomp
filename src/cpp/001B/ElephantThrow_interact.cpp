struct S;
struct O {
    virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4();
    virtual int f5(S *s, int v);
};
struct S { int v; O *o; };

/* Lets the action of throwing act on others, once per frame. */
extern "C" int ElephantThrow_interact(void *self, S *s)
{
    s->o->f5(s, s->v);
    return 0;
}
