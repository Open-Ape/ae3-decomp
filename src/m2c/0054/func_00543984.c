#include "common.h"
typedef int v4si __attribute__((vector_size(16)));
typedef short v8hi __attribute__((vector_size(16)));
/* matching device: reduce the packed 128-bit equality result with nor and sltiu. */
static inline int same(u128 a, u128 b)
{
    v4si t = __builtin_mips5900_pceqw((v4si)a, (v4si)b);
    v8hi p = __builtin_mips5900_ppach((v8hi)(__int128_t)0, (v8hi)t);
    __int128_t w = (__int128_t)p;
    u64 lo = w;
    s32 r;
    __asm__("nor %0,$0,%1\n\tsltiu %0,%0,1" : "=r"(r) : "r"(lo));
    return r;
}

/* The two quadwords are compared as one key. */
typedef struct { u128 a, b; } Name;
void *func_0020C2F4(Name *, s32);
void *func_002716BC(void);
void func_002BD604(Name *);
void *func_002BD9EC(void);
void *func_002BE028(void);
void func_003714F4(void *, Name *, Name *);
extern const Name D_006F9370;
extern const Name D_006F9390;

void *func_00543984(void)
{
    Name name, key;
    void *owner;
    s32 empty, equal;

    func_002BD604(&name);
    empty = same(name.a, 0) && same(name.b, 0);
    if (empty & 0xFF)
        return func_002BE028();

    owner = func_002716BC();
    key = D_006F9370;
    func_003714F4(owner, &key, &name);

    /* matching device: hold the upper quadword base in t7. */
    register const Name *q asm("t7") = &D_006F9390;
    u128 a = D_006F9390.a;
    /* matching device: finish the low load before using the upper base. */
    asm("" : "+r"(a) : "r"(q));
    u128 b;
    /* matching device: issue the upper load only after both inputs are ready. */
    asm("lq %0,%1" : "=r"(b) : "m"(q->b), "r"(a));
    key.a = a;
    key.b = b;
    equal = same(name.a, key.a) && same(name.b, key.b);
    if (equal & 0xFF)
        return func_002BD9EC();
    return func_0020C2F4(&name, 0);
}
