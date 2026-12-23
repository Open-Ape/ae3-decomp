struct S;
typedef int (S::*Fn)();

struct S {
    char pad[0x2C];
    Fn fn;
};



extern "C" int func_0058219C(S *s)
{
    return (s->*s->fn)();
}
