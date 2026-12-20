/* matching device: -fno-strict-aliasing keeps the header copies near the bound loads. */
#include "common.h"

/* The element size and buffer layout follow the bound loads and pointer arithmetic. */
typedef struct { u128 q[4]; } Element;
typedef struct {
    u128 a, b;
    u8 tag;
    Element *begin, *end, *limit;
} Buffer;
void func_00512334(void *, const u8 *);
void *func_005125E8(s32);
Element *func_0051118C(Element *, Element *, Element *, int);
void func_005124C4(void *, u32);

void func_00512110(Buffer *dst, const Buffer *src)
{
    u8 tag;
    /* matching device: preserve the destination tag address across the calls. */
    register void *base asm("s3") = &dst->tag;
    s32 count;
    Element *p;
    /* matching device: retain the incoming pointer for the end load. */
    register const Buffer *original asm("a1") = src;
    /* matching device: keep a separate saved source for the second vector and the tag. */
    register const Buffer *saved asm("s1") = src;
    u128 lo = original->a;
    u8 t;
    /* matching device: read the tag after the low vector, then retain both addresses. */
    asm("lbu %0,32(%1)" : "=r"(t) : "r"(saved), "m"(saved->tag), "r"(lo));
    /* matching device: retain the two saved addresses after the tag load. */
    asm("" : "+r"(saved), "+r"(base));
    dst->a = lo;
    Element *begin;
    /* matching device: read the lower bound before the high quadword. */
    asm("lw %0,%1" : "=r"(begin) : "m"(saved->begin));
    u128 hi;
    /* matching device: make the upper load depend on the begin pointer. */
    asm("lq %0,%1" : "=r"(hi) : "m"(saved->b), "r"(begin));
    void *arg;
    Element *end;
    /* matching device: pass the tag address after the upper load. */
    asm("move %0,%1" : "=r"(arg) : "r"(base), "r"(hi));
    /* matching device: load the end pointer after assigning the tag argument. */
    asm("" : "+r"(original) : "r"(arg));
    end = original->end;
    /* matching device: store the upper quadword after reading the source bounds. */
    asm("sq %1,%0" : "=m"(dst->b) : "r"(hi), "r"(end));

    count = end - begin;
    tag = t;

    func_00512334(arg, &tag);
    p = func_005125E8(count);
    dst->begin = p;
    dst->end = p;
    dst->limit = p + count;
    dst->end = func_0051118C(saved->begin, saved->end, p, 0);
    func_005124C4(base, saved->limit - saved->begin);
    /* matching device: keep the final call ahead of the register restores. */
    __asm__ volatile("" ::: "memory");
}
