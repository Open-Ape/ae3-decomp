struct S;
typedef int (S::*Fn)();

struct S {
    char pad[0x2C];
    Fn fn;
};



extern "C" int func_005AA9C4(S *s)
{
    return (s->*s->fn)();
}
