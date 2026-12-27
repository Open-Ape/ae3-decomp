struct S;
typedef int (S::*Fn)();

struct S {
    char pad[0x2C];
    Fn fn;
};



extern "C" int PlayerSpringDamage_update(S *s)
{
    return (s->*s->fn)();
}
