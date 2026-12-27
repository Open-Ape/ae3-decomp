// std_numpunct_char_M_initialize_numpunct: numpunct<char>::_M_initialize_numpunct(__c_locale) for the "C" locale (GCC 3.2 libstdc++):
//   _M_decimal_point = '.'; _M_thousands_sep = ','; _M_grouping = ""; _M_truename = "true"; _M_falsename = "false";
// The first string assignment inlines basic_string::assign(const char *, size_type); after it the inline budget is
// used up, so the other two call the out-of-line instance (string_assignCharsN, linked from another object).
// D_0072BFB0 = _Rep::_S_max_size, D_0072BFB4 = _Rep::_S_terminal, std_throw_length_error = __throw_length_error,
// string_M_replace_safe_constCharRange = _M_replace_safe, D_00728C88 = "", D_00728C90 = "basic_string::assign", D_00728CA8 = "true",
// D_00728CB0 = "false".
typedef unsigned int size_t;
extern "C" {
size_t strlen(const char *) throw();
void *memcpy(void *, const void *, size_t) throw();
void *memmove(void *, const void *, size_t) throw();
void std_throw_length_error(const char *);
extern char D_00728C88[];
extern char D_00728C90[];
extern char D_00728CA8[];
extern char D_00728CB0[];
extern size_t D_0072BFB0;
extern char D_0072BFB4;
}
template <typename T> struct less { bool operator()(const T &x, const T &y) const { return x < y; } };
struct Rep {
    size_t _M_length;
    size_t _M_capacity;
    int _M_references;
};
struct string;
extern "C" string *string_assignCharsN(string *, const char *, size_t);
extern "C" string *string_M_replace_safe_constCharRange(string *, char *, char *, const char *, const char *);
struct string {
    char *_M_p;
    // basic_string::assign(const char *, size_type), inlined copy
    string &assign_inl(const char *__s, size_t __n)
    {
        if (__n > D_0072BFB0)
            std_throw_length_error(D_00728C90);
        if (((Rep *)_M_p)[-1]._M_references > 0 || less<const char *>()(__s, _M_p) ||
            less<const char *>()(_M_p + ((Rep *)_M_p)[-1]._M_length, __s))
            return *string_M_replace_safe_constCharRange(this, _M_p, _M_p + ((Rep *)_M_p)[-1]._M_length, __s, __s + __n);
        // Work in-place
        size_t __pos = __s - _M_p;
        __pos >= __n ? memcpy(_M_p, __s, __n) : __pos ? memmove(_M_p, __s, __n) : 0;
        ((Rep *)_M_p)[-1]._M_length = __n;
        _M_p[__n] = D_0072BFB4;
        return *this;
    }
    string &operator=(const char *__s) { return *string_assignCharsN(this, __s, strlen(__s)); }
};
struct numpunct {
    void *vptr;
    int refcount;
    char _M_decimal_point;
    char _M_thousands_sep;
    string _M_grouping;
    string _M_truename;
    string _M_falsename;
};

extern "C" void std_numpunct_char_M_initialize_numpunct(numpunct *p)
{
    p->_M_decimal_point = '.';
    p->_M_thousands_sep = ',';
    p->_M_grouping.assign_inl(D_00728C88, strlen(D_00728C88));
    p->_M_truename = D_00728CA8;
    p->_M_falsename = D_00728CB0;
}
