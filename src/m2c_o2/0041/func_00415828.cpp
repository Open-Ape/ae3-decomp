// Three functions of GCC 3.2 libstdc++'s functexcept.cc:
//   0x00415828 std::__throw_logic_error(const char *)
//   0x004158A8 std::__throw_domain_error(const char *)
//   0x00415918 std::__throw_invalid_argument(const char *)
// Written with a minimal template copy of the COW basic_string: the first function inlines _Rep::_M_dispose
// (__exchange_and_add + _M_destroy), after which GCC 3.2 marks the template member DECL_UNINLINABLE and the
// later functions call it out of line (func_00626D48), exactly as retail. _M_destroy is nothrow, so the first
// function has no terminate landing pad. Same shape as the matched __throw_out_of_range (func_004159F8.cpp).
namespace std {
template<typename _Tp> struct allocator {
    allocator() throw() {}
    allocator(const allocator &) throw() {}
    ~allocator() throw() {}
};

static inline int __exchange_and_add(int *__mem, int __val)
{
    int __result = *__mem;
    *__mem = __result + __val;
    return __result;
}

template<typename _CharT, typename _Alloc> class basic_string {
public:
    struct _Rep {
        int _M_length;
        int _M_capacity;
        int _M_references;
        void _M_dispose(const _Alloc &__a)
        {
            if (__exchange_and_add(&_M_references, -1) <= 0)
                _M_destroy(__a);
        }
        void _M_destroy(const _Alloc &) throw();
    };
    struct _Alloc_hider : _Alloc {
        _CharT *_M_p;
    };
    _Alloc_hider _M_dataplus;
    _CharT *_M_data() const { return _M_dataplus._M_p; }
    _Rep *_M_rep() const { return &((reinterpret_cast<_Rep *>(_M_data()))[-1]); }
    basic_string(const _CharT *__s, const _Alloc &__a = _Alloc());
    ~basic_string() { _M_rep()->_M_dispose(this->get_allocator()); }
    _Alloc get_allocator() const { return _M_dataplus; }
};
typedef basic_string<char, allocator<char> > string;
extern template class basic_string<char, allocator<char> >;

class exception {
public:
    virtual ~exception() throw();
    virtual const char *what() const throw();
};
class logic_error : public exception {
    string _M_msg;
public:
    explicit logic_error(const string &);
    virtual ~logic_error() throw();
    virtual const char *what() const throw();
};
class domain_error : public logic_error {
public:
    explicit domain_error(const string &);
    virtual ~domain_error() throw();
};
class invalid_argument : public logic_error {
public:
    explicit invalid_argument(const string &);
    virtual ~invalid_argument() throw();
};
}

extern "C" void func_00415828(const char *__s) // std::__throw_logic_error
{
    throw std::logic_error(__s);
}

extern "C" void func_004158A8(const char *__s) // std::__throw_domain_error
{
    throw std::domain_error(__s);
}

extern "C" void func_00415918(const char *__s) // std::__throw_invalid_argument
{
    throw std::invalid_argument(__s);
}
