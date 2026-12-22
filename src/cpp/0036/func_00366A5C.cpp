// func_00366A5C: adds a name to the vector D_00698198 with the time stamp D_006980F4, unless it is already listed.
#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

static inline s32 Eq128(u128 a, u128 b)
{
    v4si t = __builtin_mips5900_pceqw((v4si)a, (v4si)b);
    s32 r;
    /* matching device: reduce the four comparison lanes to one flag. */
    __asm__("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(r) : "r"(t));
    return r;
}

struct Name {
    u128 a, b;
    Name()
    {
        a = 0;
        b = 0;
    }
};

struct Entry50 {
    s32 time;
    Name name;
    Name unk30;
    Entry50(const Name &n, s32 t) : time(t) { name = n; }
    bool operator==(const Name &o) const { return Eq128(name.a, o.a) && Eq128(name.b, o.b); }
};

template <class _Tp>
struct __normal_iterator {
    _Tp _M_current;
    __normal_iterator() : _M_current(_Tp()) {}
    explicit __normal_iterator(const _Tp &i) : _M_current(i) {}
    const _Tp &base() const { return _M_current; }
    _Tp operator->() const { return _M_current; }
    Entry50 &operator*() const { return *_M_current; }
    __normal_iterator &operator++()
    {
        ++_M_current;
        return *this;
    }
    __normal_iterator operator++(int) { return __normal_iterator(_M_current++); }
};
template <class _Tp>
inline bool operator!=(const __normal_iterator<_Tp> &a, const __normal_iterator<_Tp> &b)
{
    return a.base() != b.base();
}

typedef __normal_iterator<Entry50 *> iterator;

struct Vec;
extern "C" void func_005B7FB4(Vec *v, const Entry50 &item);

struct Vec {
    Entry50 *_M_start;
    Entry50 *_M_finish;
    Entry50 *_M_end_of_storage;
    iterator begin() { return iterator(_M_start); }
    iterator end() { return iterator(_M_finish); }
    void push_back(const Entry50 &item) { func_005B7FB4(this, item); }
};

extern "C" {
extern Vec D_00698198;
extern s32 D_006980F4;
}

extern "C" void func_00366A5C(Name n)
{
    for (iterator it = D_00698198.begin(); it != D_00698198.end(); it++) {
        if (*it == n)
            return;
    }
    Entry50 entry(n, D_006980F4);
    D_00698198.push_back(entry);
}
