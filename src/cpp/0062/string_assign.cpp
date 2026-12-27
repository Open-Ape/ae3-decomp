// string_assign: std::string::assign(const string &) (GCC 3.2 libstdc++ COW string shape, placeholder names).
// string_get_allocator = get_allocator() (the nothrow allocator copy), string_Rep_M_grab = _Rep::_M_grab(alloc, alloc),
// string_Rep_M_destroy = _Rep::_M_destroy.
// The allocator has user-written (empty) constructors and destructor, so the function gets an EH cleanup,
// which also keeps sched2 from moving argument setup above the first branch; the allocator copy must be
// nothrow (only _M_grab / _M_destroy can throw) for retail's register allocation.
// The cleanup's landing pad (jal _Unwind_Resume; nop, 8 bytes at 0x006277C8) is part of the function.
struct Alloc { Alloc() {} Alloc(const Alloc &) {} ~Alloc() {} } __attribute__((aligned(16)));
struct Rep;
struct String;
extern "C" {
Alloc string_get_allocator(const String *s) throw();
char *string_Rep_M_grab(Rep *r, const Alloc &a1, const Alloc &a2);
void string_Rep_M_destroy(Rep *r, const Alloc &a);
}

static inline int __exchange_and_add(int *__mem, int __val)
{
    int __result = *__mem;
    *__mem = __result + __val;
    return __result;
}

struct Rep {
    int _M_length;
    int _M_capacity;
    int _M_references;
    void _M_dispose(const Alloc &__a)
    {
        if (__exchange_and_add(&_M_references, -1) <= 0)
            string_Rep_M_destroy(this, __a);
    }
    char *_M_grab(const Alloc &__alloc1, const Alloc &__alloc2) { return string_Rep_M_grab(this, __alloc1, __alloc2); }
};

struct _Alloc_hider : Alloc {
    char *_M_p;
};

struct String {
    _Alloc_hider _M_dataplus;
    char *_M_data() const { return _M_dataplus._M_p; }
    void _M_data(char *__p) { _M_dataplus._M_p = __p; }
    Rep *_M_rep() const { return &((reinterpret_cast<Rep *>(_M_data()))[-1]); }
    Alloc get_allocator() const { return string_get_allocator(this); }
};

extern "C" String *string_assign(String *self, const String &__str)
{
    if (self->_M_rep() != __str._M_rep()) {
        Alloc __a = self->get_allocator();

        char *__tmp = __str._M_rep()->_M_grab(__a, __str.get_allocator());
        self->_M_rep()->_M_dispose(__a);
        self->_M_data(__tmp);
    }
    return self;
}
