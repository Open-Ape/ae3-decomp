// string_append: std::string::append(const string &) (GCC 3.2 libstdc++ COW string, -O2).
// string_reserve = reserve, string_M_iend = _M_iend(), string_M_replace_safe_iteratorRange = _M_replace_safe<const_iterator>(i1, i2, k1, k2).
// The call goes through an inline member wrapper so the arguments are evaluated left to right like retail.
typedef unsigned int size_t;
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
typedef __normal_iterator<const char *, String> const_iterator;

struct Rep { size_t _M_length; size_t _M_capacity; int _M_references; };

extern "C" {
void string_reserve(String *s, size_t n);
iterator string_M_iend(const String *s);
String &string_M_replace_safe_iteratorRange(String *s, iterator i1, iterator i2, iterator k1, iterator k2);
}

struct String {
    char *_M_p;
    char *_M_data() const { return _M_p; }
    Rep *_M_rep() const { return &((Rep *)_M_data())[-1]; }
    size_t size() const { return _M_rep()->_M_length; }
    size_t capacity() const { return _M_rep()->_M_capacity; }
    void reserve(size_t n) { string_reserve(this, n); }
    iterator _M_ibegin() const { return iterator(_M_data()); }
    iterator _M_iend() const { return string_M_iend(this); }
    String &_M_replace_safe(iterator __i1, iterator __i2, iterator __k1, iterator __k2)
    { return string_M_replace_safe_iteratorRange(this, __i1, __i2, __k1, __k2); }
};

extern "C" String &string_append(String *self, const String &__str)
{
    size_t __size = __str.size();
    size_t __len = __size + self->size();
    if (__len > self->capacity())
        self->reserve(__len);
    iterator __b = __str._M_ibegin();
    return self->_M_replace_safe(self->_M_iend(), self->_M_iend(),
                                 __b, __str._M_iend());
}
