struct X;
typedef int (X::*Fn)(int);
static inline int invoke(const Fn &f, X *x, int a) { return (x->*f)(a); }


/* Calls the member function of the current step; reports the end at once if no process runs and the monkey is to stop. */
extern "C" int monkey_MadShovelProcess_updateStep(const Fn &fn, X *x, int *p, int flags)
{
    if (*p == 0 && ((flags & 1) == 1 || ((flags >> 1) & 1))) return 1;
    return invoke(fn, x, flags);
}
