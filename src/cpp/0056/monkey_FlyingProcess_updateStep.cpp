struct X;
typedef int (X::*Fn)(int);
static inline int invoke(const Fn &f, X *x, int a) { return (x->*f)(a); }


/* Calls the current step of the flying monkey, or ends the behaviour if it was told to stop and no inner action runs. */
extern "C" int monkey_FlyingProcess_updateStep(const Fn &fn, X *x, int *p, int flags)
{
    if (*p == 0 && ((flags & 1) == 1 || ((flags >> 1) & 1))) return 1;
    return invoke(fn, x, flags);
}
