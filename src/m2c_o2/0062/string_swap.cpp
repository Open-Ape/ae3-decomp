// string_swap: std::string::swap(string &) (GCC 3.2 libstdc++ COW string shape, placeholder names).
// Built -O2 like the rest of libstdc++ (0x0061A000-0x0062xxxx region is -O2; see src/m2c_o2/0062).
// string_get_allocator = get_allocator(). The else branch (never taken: allocators always compare equal) is
// optimised away but still takes its stack slots.
struct Alloc { Alloc() {} Alloc(const Alloc &) {} ~Alloc() {} } __attribute__((aligned(16)));
struct String;
extern "C" Alloc string_get_allocator(const String *s) throw();

inline bool operator==(const Alloc &, const Alloc &) { return true; }

struct Rep {
    int _M_length;
    int _M_capacity;
    int _M_references;
    bool _M_is_leaked() const { return _M_references < 0; }
    void _M_set_sharable() { _M_references = 0; }
};

struct _Alloc_hider : Alloc {
    char *_M_p;
};

struct String {
    _Alloc_hider _M_dataplus;
    String(char *b, char *e, const Alloc &a);
    ~String();
    String &operator=(const String &s);
    char *_M_data() const { return _M_dataplus._M_p; }
    void _M_data(char *__p) { _M_dataplus._M_p = __p; }
    Rep *_M_rep() const { return &((reinterpret_cast<Rep *>(_M_data()))[-1]); }
    char *_M_ibegin() const { return _M_data(); }
    char *_M_iend() const { return _M_data() + _M_rep()->_M_length; }
    Alloc get_allocator() const { return string_get_allocator(this); }
};

extern "C" void string_swap(String *self, String &__s)
{
    if (self->_M_rep()->_M_is_leaked())
        self->_M_rep()->_M_set_sharable();
    if (__s._M_rep()->_M_is_leaked())
        __s._M_rep()->_M_set_sharable();
    if (self->get_allocator() == __s.get_allocator()) {
        char *__tmp = self->_M_data();
        self->_M_data(__s._M_data());
        __s._M_data(__tmp);
    } else {
        String __tmp1(self->_M_ibegin(), self->_M_iend(), __s.get_allocator());
        String __tmp2(__s._M_ibegin(), __s._M_iend(), self->get_allocator());
        *self = __tmp2;
        __s = __tmp1;
    }
}

