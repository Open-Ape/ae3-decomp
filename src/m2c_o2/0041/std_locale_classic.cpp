// std_locale_classic: std::locale::classic() (libstdc++ GCC 3.2, locale.cc).
namespace std {
struct allocator_char {
    allocator_char() throw() {}
    ~allocator_char() throw() {}
} __attribute__((aligned(16)));
struct string;
}
struct Rep;
extern "C" {
void string_constructWithCString(std::string *s, const char *str, const std::allocator_char *a);
void string_Rep_M_dispose(Rep *r, const std::allocator_char *a);
}
struct Rep { int len, cap, ref; void dispose(const std::allocator_char &a) { string_Rep_M_dispose(this, &a); } };
namespace std {
struct string {
    char *p;
    string(const char *s, const allocator_char &a = allocator_char());
    Rep *rep() const { return &((Rep *)p)[-1]; }
    allocator_char get_allocator() const { return allocator_char(); }
    ~string() { rep()->dispose(get_allocator()); }
} __attribute__((aligned(16)));
}

extern "C" {
int DIntr(void);
int EIntr(void);
}
extern "C" int D_00759680;

struct _STL_mutex_lock {
    int _M_lock;
    void _M_acquire_lock() { D_00759680 = DIntr(); }
    void _M_release_lock() { if (D_00759680) EIntr(); }
};

struct _STL_auto_lock {
    _STL_mutex_lock &_M_lock;
    _STL_auto_lock(_STL_mutex_lock &l) : _M_lock(l) { _M_lock._M_acquire_lock(); }
    ~_STL_auto_lock() { _M_lock._M_release_lock(); }
private:
    void operator=(const _STL_auto_lock &);
    _STL_auto_lock(const _STL_auto_lock &);
};

inline void *operator new(unsigned int, void *p) throw() { return p; }

struct _Impl;
extern "C" {
void std_locale_Impl_constructWithName(_Impl *self, std::string *name, unsigned int refs);
void std_locale_Impl_destruct(_Impl *self);
void std_locale_constructFromImpl(struct locale *self, _Impl *ip);
}

struct _Impl {
    int x;
    _Impl(const std::string &name, unsigned int refs) { std_locale_Impl_constructWithName(this, (std::string *)&name, refs); }
    ~_Impl() { std_locale_Impl_destruct(this); }
};

struct locale {
    _Impl *_M_impl;
    locale(_Impl *ip) { std_locale_constructFromImpl(this, ip); }
};

extern "C" {
extern _STL_mutex_lock D_0069E638;
extern _Impl *D_0069E620;
extern _Impl *D_0069E624;
extern char D_0069E6A0[];
extern char D_0069E6C0[];
extern const char D_00728B30[];
}

extern "C" const locale &std_locale_classic(void)
{
    _STL_auto_lock __auto(D_0069E638);

    if (!D_0069E620) {
        try {
            D_0069E620 = new (&D_0069E6A0) _Impl(D_00728B30, 2);
            D_0069E624 = D_0069E620;
            new (&D_0069E6C0) locale(D_0069E620);
        } catch (...) {
            if (D_0069E620)
                D_0069E620->~_Impl();
            D_0069E620 = D_0069E624 = 0;
            throw;
        }
    }
    return reinterpret_cast<const locale &>(D_0069E6C0);
}
