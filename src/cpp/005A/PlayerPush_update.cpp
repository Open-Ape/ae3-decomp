struct S;
typedef int (S::*Fn)();

struct S {
    char pad[0x2C];
    Fn fn;
};



/* Once per frame: runs the present step of pushing. */
extern "C" int PlayerPush_update(S *s)
{
    return (s->*s->fn)();
}
