#include "common.h"

/* GCC 3.2 libstdc++ string, cut down to the members that std::string::replace expands to here. */
typedef unsigned int size_type;
struct String;
struct iterator {
    char *_M_current;
    iterator() {}
    explicit iterator(char *const &p) : _M_current(p) {}
    iterator operator+(const size_type &n) const { return iterator(_M_current + n); }
};
extern "C" {
extern const size_type D_0072BFB0;
extern const char D_006DC838[], D_006DC850[];
void _ZSt20__throw_out_of_rangePKc(const char *);
void _ZSt20__throw_length_errorPKc(const char *);
size_type func_00627C68(const String *, const char *, size_type, size_type);
void func_00626FB0(String *, const String *) throw();
String &func_0049C0A4(String *, iterator, iterator, const char *, const char *);
String &func_004CDAAC(String *, iterator, iterator, const char *, const char *, s32);
}
template <class T> struct less {
    bool operator()(const T &x, const T &y) const { return x < y; }
};
struct Rep {
    size_type length, capacity;
    s32 refs;
    bool is_shared() const { return refs > 0; }
};
struct String {
    char *p;
    String(const String &o) { func_00626FB0(this, &o); }
    char *data() const { return p; }
    Rep *rep() const { return &((Rep *)data())[-1]; }
    size_type size() const { return rep()->length; }
    size_type max_size() const { return D_0072BFB0; }
    iterator ibegin() const { return iterator(data()); }
    iterator check(size_type pos) const
    {
        if (pos > size())
            _ZSt20__throw_out_of_rangePKc(D_006DC850);
        return ibegin() + pos;
    }
    iterator fold(size_type pos, size_type off) const
    {
        bool testoff = off < size() - pos;
        size_type newoff = testoff ? off : size() - pos;
        return ibegin() + pos + newoff;
    }
    String &replace(iterator i1, iterator i2, const char *k1, const char *k2)
    { return func_004CDAAC(this, i1, i2, k1, k2, 0); }
    /* matching device: the library body has to be expanded in place. */
    __attribute__((always_inline)) String &replace(size_type pos, size_type n1, const char *s, size_type n2)
    {
        const size_type len = size();
        if (pos > len)
            _ZSt20__throw_out_of_rangePKc(D_006DC838);
        if (len - n1 > max_size() - n2)
            _ZSt20__throw_length_errorPKc(D_006DC838);
        const bool testn1 = n1 < len - pos;
        const size_type foldn1 = testn1 ? n1 : len - pos;
        if (rep()->is_shared() || less<const char *>()(s, data()) || less<const char *>()(data() + len, s))
            return func_0049C0A4(this, ibegin() + pos, ibegin() + pos + foldn1, s, s + n2);
        else
            return this->replace(check(pos), fold(pos, n1), s, s + n2);
    }
    String &replace(size_type pos, size_type n1, const String &s) { return replace(pos, n1, s.data(), s.size()); }
    size_type find(const String &s, size_type pos) const { return func_00627C68(this, s.data(), pos, s.size()); }
};

/* Returns the text after replacing every occurrence of one string with another. */
extern "C" String func_001F2BB8(String &text, const String &from, const String &to)
{
    size_type start = 0, pos;
    while ((pos = text.find(from, start)) != (size_type)-1) {
        text.replace(pos, from.size(), to);
        start = pos + to.size();
    }
    return text;
}
