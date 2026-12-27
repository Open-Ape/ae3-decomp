struct S;
struct O {
    virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3();
    virtual void f4(); virtual void f5();
    virtual int f6(S *s, int v);
};
struct S { int v; O *o; };



/* Forwards each movement update to the current action state and returns zero. */
extern "C" int enemy_Move2_update(void *self, S *s)
{
    s->o->f6(s, s->v);
    return 0;
}
