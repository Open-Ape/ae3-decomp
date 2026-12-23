struct S;
typedef int (S::*Fn)();

struct S {
    char pad[0x30];
    Fn fn;
};



extern "C" int func_00582E10(S *s)
{
    return (s->*s->fn)();
}
