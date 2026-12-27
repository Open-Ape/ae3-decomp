// string_assignCharsN: std::string::assign(const char *s, size_type n) (GCC 3.2 libstdc++ COW string shape).
// Built -O2 -G0 (libstdc++ library code): at -Os the register allocation differs (no t5/t6 flag/data split).
// D_0072BFB0 = _Rep::_S_max_size, D_0072BFB4 = _Rep::_S_terminal, std_throw_length_error = __throw_length_error,
// string_M_iend = _M_iend(), string_M_replace_safe_constCharRange = _M_replace_safe(i1, i2, k1, k2). The call goes through an
// inline member wrapper so _M_ibegin() is evaluated before the _M_iend() call, like retail.
#include "common.h"

struct String;
template <typename _Iterator, typename _Container> class __normal_iterator {
protected:
    _Iterator _M_current;
public:
    __normal_iterator() : _M_current(_Iterator()) {}
    explicit __normal_iterator(const _Iterator &__i) : _M_current(__i) {}
    const _Iterator &base() const { return _M_current; }
};
typedef __normal_iterator<char *, String> iterator;

extern "C" {
extern u32 D_0072BFB0;
extern char D_0072BFB4;
extern char D_00729020[];
void std_throw_length_error(const char *msg);
iterator string_M_iend(const String *s);
String *string_M_replace_safe_constCharRange(String *s, iterator i1, iterator i2, const char *k1, const char *k2);
void *memcpy(void *, const void *, u32) throw();
void *memmove(void *, const void *, u32) throw();
}

struct Rep {
    u32 _M_length;
    u32 _M_capacity;
    s32 _M_references;
    bool _M_is_shared() const { return _M_references > 0; }
};

struct char_traits {
    static char *copy(char *__s1, const char *__s2, u32 __n) { return (char *)memcpy(__s1, __s2, __n); }
    static char *move(char *__s1, const char *__s2, u32 __n) { return (char *)memmove(__s1, __s2, __n); }
};

template <typename T> struct less {
    bool operator()(const T &x, const T &y) const { return x < y; }
};

struct String {
    char *_M_p;
    char *_M_data() const { return _M_p; }
    Rep *_M_rep() const { return &((Rep *)_M_data())[-1]; }
    u32 size() const { return _M_rep()->_M_length; }
    u32 max_size() const { return D_0072BFB0; }
    iterator _M_ibegin() const { return iterator(_M_data()); }
    iterator _M_iend() const { return string_M_iend(this); }
    String *_M_replace_safe(iterator __i1, iterator __i2, const char *__k1, const char *__k2)
    { return string_M_replace_safe_constCharRange(this, __i1, __i2, __k1, __k2); }
};

extern "C" String *string_assignCharsN(String *self, const char *__s, u32 __n)
{
    if (__n > self->max_size())
        std_throw_length_error(D_00729020);
    if (self->_M_rep()->_M_is_shared() || less<const char *>()(__s, self->_M_data())
        || less<const char *>()(self->_M_data() + self->size(), __s))
        return self->_M_replace_safe(self->_M_ibegin(), self->_M_iend(), __s, __s + __n);
    else {
        const u32 __pos = __s - self->_M_data();
        if (__pos >= __n)
            char_traits::copy(self->_M_data(), __s, __n);
        else if (__pos)
            char_traits::move(self->_M_data(), __s, __n);
        self->_M_rep()->_M_length = __n;
        self->_M_data()[__n] = D_0072BFB4;
        return self;
    }
}
