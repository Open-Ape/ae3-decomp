#include "common.h"

typedef struct { void *vt; char *out; s32 count; } Visitor;
extern char D_006B4120[], D_006B40F0[], D_006B4108[], D_006B4138[];
void func_0036D844(void *, Visitor *);
void func_004E3D9C(char *);

s32 func_0037100C(void **tables, char *dest)
{
    Visitor first, second;
    s32 n;
    char *out = dest;
    first.vt = D_006B4120;
    first.out = out;
    first.count = 0;
    func_0036D844(tables, &first);
    n = first.count;
    if (out) out += n;
    /* matching device: preserve the output cursor across visitor calls. */
    asm("" : "+r"(out));
    second.vt = D_006B40F0;
    second.out = out;
    second.count = 0;
    func_0036D844(tables + 1, &second);
    n += second.count;
    n++;
    if (out && (out += second.count)) *out = 0;
    second.vt = D_006B4108;
    func_004E3D9C((char *)&second);
    first.vt = D_006B4138;
    func_004E3D9C((char *)&first);
    return n;
}
