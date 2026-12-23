struct S;
typedef int (S::*Fn)();

struct S {
    char pad[0x2C];
    Fn fn;
};



extern "C" int func_0059F724(S *s)
{
    return (s->*s->fn)();
}
