// monkey_RopeProcess_update: calls the pointer-to-member at +8 on the object itself.
// Folder flags: -fforce-addr keeps the member address in t4 and reloads the adjustment word after the join.
struct S;
typedef int (S::*Fn)();
struct S {
    int a0;
    int a4;
    Fn fn;
};
extern "C" int monkey_RopeProcess_update(S *s)
{
    Fn &f = s->fn;
    return (s->*f)();
}
