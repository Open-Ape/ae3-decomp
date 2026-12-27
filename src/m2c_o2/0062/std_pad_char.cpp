// GCC 3.2 libstdc++ __pad<char, char_traits<char> >::_S_pad (num_put field padding), built -O2 like the rest of
// libstdc++. std_locale_copy_construct = locale copy ctor, std_locale_destruct = ~locale, std_use_facet_ctype_char = use_facet<ctype<char> >,
// vtable+0x28 = do_widen.
typedef unsigned int size_t;
extern "C" void *memset(void *, int, size_t);
extern "C" void *memcpy(void *, const void *, size_t);

struct Locale;
extern "C" void std_locale_copy_construct(Locale *l, const Locale *o) throw();
extern "C" void std_locale_destruct(Locale *l) throw();

struct Locale {
    void *impl;
    Locale(const Locale &o) { std_locale_copy_construct(this, &o); }
    ~Locale() { std_locale_destruct(this); }
};

struct Ctype {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual char do_widen(char c) const;
    char widen(char c) const { return do_widen(c); }
};
extern "C" const Ctype &std_use_facet_ctype_char(const Locale &l);

struct IosBase {
    int pad0;
    int pad4;
    int _M_flags;
    char pad[0xA8 - 0xC];
    Locale _M_ios_locale;
    int flags() const { return _M_flags; }
    Locale getloc() const { return _M_ios_locale; }
};

struct Traits {
    static bool eq(const char a, const char b) { return a == b; }
    static char *assign(char *s, size_t n, char a) { return (char *)memset(s, a, n); }
    static char *copy(char *d, const char *s, size_t n) { return (char *)memcpy(d, s, n); }
};

extern "C" void std_pad_char(IosBase &__io, char __fill, char *__news, const char *__olds,
                              const int __newlen, const int __oldlen, const bool __num)
{
    size_t __plen = static_cast<size_t>(__newlen - __oldlen);
    char *__pads = static_cast<char *>(__builtin_alloca(sizeof(char) * __plen));
    Traits::assign(__pads, __plen, __fill);

    char *__beg;
    char *__end;
    size_t __mod = 0;
    size_t __beglen;
    int __adjust = __io.flags() & 0xB0;

    if (__adjust == 0x20) {
        __beg = const_cast<char *>(__olds);
        __beglen = __oldlen;
        __end = __pads;
    } else if (__adjust == 0x10 && __num) {
        Locale __loc = __io.getloc();
        const Ctype &__ctype = std_use_facet_ctype_char(__loc);
        const char __minus = __ctype.widen('-');
        const char __plus = __ctype.widen('+');
        bool __testsign = Traits::eq(__olds[0], __minus) || Traits::eq(__olds[0], __plus);

        bool __testhex = Traits::eq(__ctype.widen('0'), __olds[0])
                         && (Traits::eq(__ctype.widen('x'), __olds[1])
                             || Traits::eq(__ctype.widen('X'), __olds[1]));
        if (__testhex) {
            __news[0] = __olds[0];
            __news[1] = __olds[1];
            __mod += 2;
            __news += 2;
            __beg = __pads;
            __beglen = __plen;
            __end = const_cast<char *>(__olds + __mod);
        } else if (__testsign) {
            __news[0] = Traits::eq(__olds[0], __plus) ? __plus : __minus;
            ++__mod;
            ++__news;
            __beg = __pads;
            __beglen = __plen;
            __end = const_cast<char *>(__olds + __mod);
        } else {
            __beg = __pads;
            __beglen = __plen;
            __end = const_cast<char *>(__olds);
        }
    } else {
        __beg = __pads;
        __beglen = __plen;
        __end = const_cast<char *>(__olds);
    }
    Traits::copy(__news, __beg, __beglen);
    Traits::copy(__news + __beglen, __end, __newlen - __beglen - __mod);
}
