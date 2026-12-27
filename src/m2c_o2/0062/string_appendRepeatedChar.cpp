// string_appendRepeatedChar: std::string::append(size_type __n, char __c) (GCC 3.2 libstdc++ COW string).
// string_reserve = reserve, string_M_iend = _M_iend (out of line), string_replaceRepeatedChar = replace/_M_replace_aux.
// Built at -O2 -G0 like its neighbour string_appendCharsN (append(const char *, n), src/m2c_o2/0062).
typedef unsigned int size_t;
struct _Rep {
    size_t _M_length;
    size_t _M_capacity;
    int _M_references;
};
struct string;
extern "C" {
char *string_M_iend(string *s);
void string_reserve(string *s, size_t n);
string &string_replaceRepeatedChar(string *s, char *i1, char *i2, size_t n, char c);
}
struct _Alloc_hider {
    char *_M_p;
};
struct string {
    _Alloc_hider _M_dataplus;
    char *_M_data() const { return _M_dataplus._M_p; }
    _Rep *_M_rep() const { return &((reinterpret_cast<_Rep *>(_M_data()))[-1]); }
    size_t size() const { return _M_rep()->_M_length; }
    size_t capacity() const { return _M_rep()->_M_capacity; }
    void reserve(size_t n) { string_reserve(this, n); }
    char *_M_iend() { return string_M_iend(this); }
    string &replace(char *i1, char *i2, size_t n, char c) { return string_replaceRepeatedChar(this, i1, i2, n, c); }
};

extern "C" string &string_appendRepeatedChar(string *self, size_t __n, char __c)
{
    size_t __len = __n + self->size();
    if (__len > self->capacity())
        self->reserve(__len);
    return self->replace(self->_M_iend(), self->_M_iend(), __n, __c);
}
