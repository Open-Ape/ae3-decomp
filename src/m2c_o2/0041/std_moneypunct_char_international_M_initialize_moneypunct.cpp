// std_moneypunct_char_international_M_initialize_moneypunct: std::moneypunct<char, Intl>::_M_initialize_moneypunct(__c_locale, const char *) for the "C"
// locale (GCC 3.2 libstdc++, config/locale/generic/monetary_members.cc), with a minimal copy of the COW
// basic_string template. Out-of-line pieces: __throw_length_error, _M_replace_safe, assign(const string &),
// _Rep::_M_dispose, _Rep::_M_destroy; data: _Rep::_S_max_size, _Rep::_S_terminal, _S_empty_rep_storage,
// money_base::_S_default_pattern (see config/cpp_symbols.txt).
typedef unsigned int size_t;
typedef int ptrdiff_t;
extern "C" {
size_t strlen(const char *);
void *memcpy(void *, const void *, size_t);
void *memmove(void *, const void *, size_t);
}

typedef int _Atomic_word;

static inline _Atomic_word __exchange_and_add(_Atomic_word *__mem, int __val)
{
    _Atomic_word __result = *__mem;
    *__mem = __result + __val;
    return __result;
}

static inline void __atomic_add(_Atomic_word *__mem, int __val)
{
    *__mem = *__mem + __val;
}

namespace std {

void __throw_length_error(const char *);

template <class _CharT>
struct char_traits;

template <>
struct char_traits<char> {
    typedef char char_type;
    static size_t length(const char_type *__s) { return strlen(__s); }
    static char_type *copy(char_type *__s1, const char_type *__s2, size_t __n)
    { return static_cast<char_type *>(memcpy(__s1, __s2, __n)); }
    static char_type *move(char_type *__s1, const char_type *__s2, size_t __n)
    { return static_cast<char_type *>(memmove(__s1, __s2, __n)); }
};

template <typename _Tp>
class allocator {
public:
    allocator() throw() {}
    allocator(const allocator &) throw() {}
    ~allocator() throw() {}
};

template <class _Tp>
struct less {
    bool operator()(const _Tp &__x, const _Tp &__y) const { return __x < __y; }
};

}

namespace __gnu_cxx {
template <typename _Iterator, typename _Container>
class __normal_iterator {
protected:
    _Iterator _M_current;
public:
    __normal_iterator() : _M_current(_Iterator()) {}
    explicit __normal_iterator(const _Iterator &__i) : _M_current(__i) {}
    const _Iterator &base() const { return _M_current; }
};
}

namespace std {

template <typename _CharT, typename _Traits, typename _Alloc>
class basic_string {
public:
    typedef _Traits traits_type;
    typedef size_t size_type;
    typedef __gnu_cxx::__normal_iterator<_CharT *, basic_string> iterator;

private:
    struct _Rep {
        size_type _M_length;
        size_type _M_capacity;
        _Atomic_word _M_references;

        static size_type _S_max_size;
        static _CharT _S_terminal;

        bool _M_is_shared() const { return this->_M_references > 0; }
        _CharT *_M_refdata() throw() { return reinterpret_cast<_CharT *>(this + 1); }
        _CharT *_M_refcopy() throw()
        {
            __atomic_add(&this->_M_references, 1);
            return _M_refdata();
        }
        void _M_dispose(const _Alloc &__a)
        {
            if (__exchange_and_add(&this->_M_references, -1) <= 0)
                _M_destroy(__a);
        }
        void _M_destroy(const _Alloc &) throw();
    };

    struct _Alloc_hider : _Alloc {
        _Alloc_hider(_CharT *__dat, const _Alloc &__a) : _Alloc(__a), _M_p(__dat) {}
        _CharT *_M_p;
    };

    static size_type _S_empty_rep_storage[];

    _Alloc_hider _M_dataplus;

    _CharT *_M_data() const { return _M_dataplus._M_p; }
    _Rep *_M_rep() const { return &((reinterpret_cast<_Rep *>(_M_data()))[-1]); }
    iterator _M_ibegin() const { return iterator(_M_data()); }
    iterator _M_iend() const { return iterator(_M_data() + this->size()); }
    static _Rep &_S_empty_rep() { return *reinterpret_cast<_Rep *>(&_S_empty_rep_storage); }

    template <class _InputIterator>
    basic_string &_M_replace_safe(iterator __i1, iterator __i2, _InputIterator __k1, _InputIterator __k2);

public:
    basic_string() : _M_dataplus(_S_empty_rep()._M_refcopy(), _Alloc()) {}
    ~basic_string() { _M_rep()->_M_dispose(this->get_allocator()); }

    basic_string &operator=(const basic_string &__str) { return this->assign(__str); }
    basic_string &operator=(const _CharT *__s) { return this->assign(__s); }

    size_type size() const { return _M_rep()->_M_length; }
    size_type max_size() const { return _Rep::_S_max_size; }
    _Alloc get_allocator() const { return _M_dataplus; }

    basic_string &assign(const basic_string &__str);
    basic_string &assign(const _CharT *__s, size_type __n)
    {
        if (__n > this->max_size())
            __throw_length_error("basic_string::assign");
        if (_M_rep()->_M_is_shared() || less<const _CharT *>()(__s, _M_data())
            || less<const _CharT *>()(_M_data() + this->size(), __s))
            return _M_replace_safe(_M_ibegin(), _M_iend(), __s, __s + __n);
        else {
            const size_type __pos = __s - _M_data();
            if (__pos >= __n)
                traits_type::copy(_M_data(), __s, __n);
            else if (__pos)
                traits_type::move(_M_data(), __s, __n);
            _M_rep()->_M_length = __n;
            _M_data()[__n] = _Rep::_S_terminal;
            return *this;
        }
    }
    basic_string &assign(const _CharT *__s) { return this->assign(__s, traits_type::length(__s)); }
};

typedef basic_string<char, char_traits<char>, allocator<char> > string;

extern template class basic_string<char, char_traits<char>, allocator<char> >;

struct money_base {
    enum part { none, space, symbol, sign, value };
    struct pattern { char field[4]; };
    static const pattern _S_default_pattern;
};

class locale {
public:
    class facet {
        _Atomic_word _M_references;
    protected:
        virtual ~facet();
    };
};

typedef int *__c_locale;

template <typename _CharT, bool _Intl>
class moneypunct : public locale::facet, public money_base {
public:
    typedef _CharT char_type;
    typedef basic_string<_CharT, char_traits<_CharT>, allocator<_CharT> > string_type;

private:
    char_type _M_decimal_point;
    char_type _M_thousands_sep;
    string _M_grouping;
    string_type _M_curr_symbol;
    string_type _M_positive_sign;
    string_type _M_negative_sign;
    int _M_frac_digits;
    pattern _M_pos_format;
    pattern _M_neg_format;

protected:
    virtual ~moneypunct();
    void _M_initialize_moneypunct(__c_locale __cloc = 0, const char *__name = 0);
};

template <>
void moneypunct<char, true>::_M_initialize_moneypunct(__c_locale, const char *)
{
    _M_decimal_point = '.';
    _M_thousands_sep = ',';
    _M_grouping = "";
    _M_curr_symbol = string_type();
    _M_positive_sign = string_type();
    _M_negative_sign = string_type();
    _M_frac_digits = 0;
    _M_pos_format = money_base::_S_default_pattern;
    _M_neg_format = money_base::_S_default_pattern;
}

}
