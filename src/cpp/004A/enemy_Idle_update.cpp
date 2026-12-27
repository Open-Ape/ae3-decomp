struct S;
struct O {
    virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4();
    virtual int f5(S *s, int v);
};
struct S { int v; O *o; };

/* Runs the current idle state's update with the machine and controller and returns zero. */
extern "C" int enemy_Idle_update(void *self, S *s)
{
    s->o->f5(s, s->v);
    return 0;
}
