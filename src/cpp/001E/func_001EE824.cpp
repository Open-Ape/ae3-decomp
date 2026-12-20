#include "common.h"

/* The argument is copied in two quadwords and passed to each vector element. */
struct Payload { u128 first, second; };
struct Vector { void **begin, **end; };
struct Iterator { void **p; Iterator(void **x) : p(x) {} };

extern "C" {
extern Vector D_0063F980;
void func_001EE298(void *, Payload *);

void func_001EE824(Payload value)
{
    void **first = D_0063F980.begin;
    Iterator it(first);

    /* matching device: keep the current element address in t4. */
    register void **cur asm("t4");
    /* matching device: copy the cursor after its spill, leaving t7 for the argument copy. */
    asm("move %0,%1" : "=r"(cur), "+r"(first) : "m"(it.p) : "t7");
    if (cur == D_0063F980.end)
        return;

    do {
        func_001EE298(*cur, &value);
        ++it.p;
        cur = it.p;
    } while (it.p != D_0063F980.end);
}
}
