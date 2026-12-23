struct S;
typedef int (S::*Fn)();

struct S {
    char pad[0x30];
    Fn fn;
};



extern "C" int func_0058B200(S *s)
{
    return (s->*s->fn)();
}
