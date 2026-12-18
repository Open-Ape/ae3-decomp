#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* The stack pair holds a vector address and a component index. */
struct Ref { v4si *p; s32 lane; };

extern "C" void func_003AEFD0(void *, v4si *, s32 *);

extern "C" s128 func_002536B0(void **self)
{
    Ref w;
    v4si point;
    s32 word;
    v4si *p = &point;
    func_003AEFD0(self[1], p, &word);

    /* matching device: load the scalar in t7 and keep its masked word in t5. */
    register s32 bits asm("t7") = word;
    register v2di part asm("t5");
    v2di mask;

    /* matching device: form a single-word mask with all upper lanes clear. */
    asm volatile("por %0,$0,$0\n\tlui %0,0xffff\n\tdsrl32 %0,%0,0" : "=r"(mask));
    /* matching device: isolate the scalar before rotating both operands. */
    asm volatile("pand %0,%1,%2" : "=r"(part) : "r"(bits), "r"(mask));
    v4si v = point;
    /* matching device: retain the shift setup and rotate both words into lane 3. */
    asm("nop\n\tnop\n\tnop\n\tmtsab %2,0\n\tqfsrv %0,%0,%0\n\tqfsrv %1,%1,%1"
        : "+r"(part), "+r"(mask) : "r"(4));

    /* matching device: publish the reference after the lane rotation. */
    asm("" : "+r"(p) : "r"(part));
    w.p = p;
    mask = __builtin_mips5900_pnor(mask, (v2di)(s128)0);
    w.lane = 3;
    /* matching device: keep both fields of the reference on the stack. */
    asm("" : "+m"(w));
    return (s128)__builtin_mips5900_por(__builtin_mips5900_pand((v2di)v, mask), part);
}
