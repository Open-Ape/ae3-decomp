// moneypunct<char, false>::_M_initialize_moneypunct for the "C" locale (GCC 3.2 libstdc++ generic config).
struct Alloc { Alloc() throw() {} Alloc(const Alloc &) throw() {} ~Alloc() throw() {} };
struct Rep;
extern "C" {
extern char D_00728C68[];
extern Rep D_00772900;
unsigned int strlen(const char *s);
}
struct Rep {
    int _M_length;
    int _M_capacity;
    int _M_references;
    char *_M_refcopy() { _M_references++; return (char *)(this + 1); }
    void _M_dispose(const Alloc &a);
};
extern "C" void string_Rep_M_dispose(Rep *r, const Alloc &a);
inline void Rep::_M_dispose(const Alloc &a) { string_Rep_M_dispose(this, a); }

struct _Alloc_hider : Alloc {
    _Alloc_hider(char *p, const Alloc &) : _M_p(p) {}
    char *_M_p;
};
struct String;
extern "C" String &string_assignCharsN(String *s, const char *str, unsigned int n);
extern "C" String &string_assign(String *s, const String &o);
struct String {
    _Alloc_hider _M_dataplus;
    String() : _M_dataplus(D_00772900._M_refcopy(), Alloc()) {}
    ~String() { _M_rep()->_M_dispose(get_allocator()); }
    Alloc get_allocator() const { return _M_dataplus; }
    Rep *_M_rep() const { return &((Rep *)_M_dataplus._M_p)[-1]; }
    String &assign(const char *s, unsigned int n) { return string_assignCharsN(this, s, n); }
    String &operator=(const char *s) { return assign(s, strlen(s)); }
    String &operator=(const String &o) { return string_assign(this, o); }
};

struct pattern { char field[4]; };
extern "C" pattern D_00728C20;

struct Moneypunct {
    void *vt;
    int refs;
    char _M_decimal_point;
    char _M_thousands_sep;
    String _M_grouping;
    String _M_curr_symbol;
    String _M_positive_sign;
    String _M_negative_sign;
    int _M_frac_digits;
    pattern _M_pos_format;
    pattern _M_neg_format;
};

extern "C" void std_moneypunct_char_local_M_initialize_moneypunct(Moneypunct *self)
{
    self->_M_decimal_point = '.';
    self->_M_thousands_sep = ',';
    self->_M_grouping = D_00728C68;
    self->_M_curr_symbol = String();
    self->_M_positive_sign = String();
    self->_M_negative_sign = String();
    self->_M_frac_digits = 0;
    self->_M_pos_format = D_00728C20;
    self->_M_neg_format = D_00728C20;
}
