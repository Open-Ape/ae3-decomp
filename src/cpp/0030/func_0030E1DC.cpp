#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef short v8hi __attribute__((vector_size(16)));

/* matching device: reduce the four packed equality results to a scalar flag. */
static inline bool equalHalf(u128 a, u128 b)
{
    v4si t = __builtin_mips5900_pceqw((v4si)a, (v4si)b);
    v8hi p = __builtin_mips5900_ppach((v8hi)(__int128_t)0, (v8hi)t);
    __int128_t w = (__int128_t)p;
    u64 lo = w;
    s32 r;
    u64 n = ~lo;
    __asm__("sltiu %0,%1,1" : "=r"(r) : "r"(n));
    return r;
}

/* matching device: keep the first half comparison separate from the flag clear. */
static inline bool firstHalf(u128 a, u128 b)
{
    v4si t = __builtin_mips5900_pceqw((v4si)a, (v4si)b);
    v8hi p = __builtin_mips5900_ppach((v8hi)(__int128_t)0, (v8hi)t);
    __int128_t w = (__int128_t)p;
    u64 lo = w;
    s32 r;
    __asm__("nor %0,$0,%1\n\tsltiu %0,%0,1" : "=r"(r) : "r"(lo));
    /* matching device: release the comparison register before clearing the result. */
    __asm__ volatile ("" : "+r"(r));
    return r;
}

struct Name {
    u128 a, b;
    Name(const Name &o) { __builtin_memcpy(this, &o, sizeof(Name)); }
    bool matches(Name o) const
    {
        /* matching device: keep the byte test at the short-circuit join. */
        s32 same;
        bool first = firstHalf(a, o.a);
        same = 0;
        if (first) same = equalHalf(b, o.b);
        __asm__("" : "+r"(same));
        return (u8)same;
    }
    bool operator==(Name o) const { return equalHalf(a, o.a) && equalHalf(b, o.b); }
};

struct State;
extern "C" {
extern Name D_00705CB0, D_00705CD0, D_00705CF0, D_00705D10, D_00705D30, D_00705D50;
extern Name D_00705D70, D_00705D90, D_00705DB0, D_00705DD0, D_00705DF0, D_00705E10;
extern Name D_00705E30, D_00705E50, D_00705E70, D_00705E90, D_00705EB0, D_00705ED0;
extern Name D_00705EF0, D_00705F10, D_00705F30, D_00705F50, D_00705F70, D_00705F90;
extern Name D_00705FB0, D_00705FD0;
void *func_00317AB8(const Name *);
void *func_003178C8(const Name *);
void *func_00317A3C(const Name *);
void *func_003179C0(const Name *);
void func_00318578(void *, void *);
void *func_0030CA68(void *, void *, u8);
s128 *func_0030C96C(void *, void *);
s128 *func_00310CC4(void *, Name, const Name *);
void *func_00312534(void *, void *);
void *func_0031844C(void *, void *);
void func_0030C4CC(void *, void *);
s128 *func_0030C908(void *, void *, u8);
void *func_003183F8(void *, void *);
State *func_003184F4(void *, void *);
s128 *func_0030C9C0(void *, void *);
void *func_003183A0(void *, void *);
void *func_003128A4(void *, const Name &, void *);
void *func_00318348(void *, void *);
void *func_0030C670(void *);
s128 *func_0030C6D4(void *, Name);
s128 *func_0030CA14(void *, void *);
void *func_003184A0(void *, void *);
void *func_0030C15C(void *, Name, f32, f32);
}

extern "C" void func_0030E1DC(void *owner, const Name &key, const Name *source)
{
    if (key.matches(D_00705CB0)) {
        func_00318578(owner, func_00317AB8(source));
        return;
    }
    if (key == D_00705CD0) {
        func_0030CA68(owner, func_003178C8(source), 0);
        return;
    }
    if (key == D_00705CF0) {
        func_0030C96C(owner, func_003178C8(source));
        return;
    }
    if (key == D_00705D10) {
        func_00310CC4(owner, D_00705D30, source);
        return;
    }
    if (key == D_00705D50) {
        func_00312534(owner, func_00317AB8(source));
        return;
    }
    if (key == D_00705D70) {
        func_0031844C(owner, func_00317AB8(source));
        return;
    }
    if (key == D_00705D90) {
        func_0030C4CC(owner, func_00317A3C(source));
        return;
    }
    if (key == D_00705DB0) {
        func_0030C908(owner, func_003178C8(source), 0);
        return;
    }
    if (key == D_00705DD0) {
        func_003183F8(owner, func_00317AB8(source));
        return;
    }
    if (key == D_00705DF0) {
        func_003184F4(owner, func_00317AB8(source));
        return;
    }
    if (key == D_00705E10) {
        func_0030C9C0(owner, func_003178C8(source));
        return;
    }
    if (key == D_00705E30) {
        func_003183A0(owner, func_00317AB8(source));
        return;
    }
    if (key == D_00705E50) {
        func_00310CC4(owner, D_00705E70, source);
        return;
    }
    if (key == D_00705E90 || key == D_00705EB0) {
        func_003128A4(owner, key, func_003179C0(source));
        return;
    }
    if (key.matches(D_00705ED0)) {
        func_00318348(owner, func_00317AB8(source));
        return;
    }
    if (key == D_00705EF0) {
        func_0030C670(owner);
        return;
    }
    if (key == D_00705F10) {
        func_0030C6D4(owner, D_00705F30);
        return;
    }
    if (key == D_00705F50) {
        func_0030CA14(owner, func_003178C8(source));
        return;
    }
    if (key == D_00705F70) {
        func_003184A0(owner, func_00317AB8(source));
        return;
    }
    if (key == D_00705F90) {
        func_00310CC4(owner, D_00705FB0, source);
        return;
    }
    func_0030C15C(owner, D_00705FD0, 1.0f, 0.0f);
}
