struct X;
typedef int (X::*Fn)(int);
static inline int invoke(const Fn &f, X *x, int a) { return (x->*f)(a); }


/* Runs the current step of the route action !ambush; stops instead if that is wanted and no other process is running
 * for it. */
extern "C" int monkey_RouteAmbushProcess_updateStep(const Fn &fn, X *x, int *p, int flags)
{
    if (*p == 0 && ((flags & 1) == 1 || ((flags >> 1) & 1))) return 1;
    return invoke(fn, x, flags);
}
