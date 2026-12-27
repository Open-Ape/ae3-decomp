struct X;
typedef int (X::*Fn)(int);
static inline int invoke(const Fn &f, X *x, int a) { return (x->*f)(a); }


/* Calls the current step through its member pointer, or returns 1 if no inner process is running and a stop is wanted. */
extern "C" int monkey_DanceWaitProcess_updateStep(const Fn &fn, X *x, int *p, int flags)
{
    if (*p == 0 && ((flags & 1) == 1 || ((flags >> 1) & 1))) return 1;
    return invoke(fn, x, flags);
}
