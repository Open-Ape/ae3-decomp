struct S;
typedef int (S::*Fn)();

struct S {
    char pad[0x2C];
    Fn fn;
};

extern "C" int func_005B2C44(S *s)
{
    return (s->*s->fn)();
}
