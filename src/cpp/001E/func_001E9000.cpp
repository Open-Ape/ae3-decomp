// func_001E9000: builds D_006DBAA0 + a + D_006DBAE8 + b as a COW std::string (func_0049BF08 = operator+(string,
// string), the string + const char * overload inline: copy func_00626FB0 and append func_00627600), hands it to
// func_001EFA94 and returns the result. Inline ~string as in func_005B53C8.
typedef unsigned int size_t;
struct __attribute__((aligned(16))) Alloc {
    Alloc() throw() {}
    ~Alloc() throw();
};
struct __attribute__((aligned(16))) CtorAlloc {
    CtorAlloc() throw() {}
};
struct Rep;
extern "C" void func_00626D48(Rep *r, const Alloc &a) throw();
extern "C" void func_00626C70(Alloc *a) throw();
extern "C" void func_00626C68(void *a) throw();
inline Alloc::~Alloc() throw() { func_00626C70(this); }

extern "C" size_t strlen(const char *);

struct Hider {
    char *p;
    ~Hider() { func_00626C68(this); }
};
struct Str;
extern "C" {
void func_00627128(Str *self, const char *s, const CtorAlloc &a) throw();
void func_00626FB0(Str *self, const Str &o) throw();
Str *func_00627600(Str *self, const char *s, size_t n) throw();
}
struct __attribute__((aligned(16))) Str {
    Hider h;
    Str(const char *s, const CtorAlloc &a = CtorAlloc()) { func_00627128(this, s, a); }
    Str(const Str &o) { func_00626FB0(this, o); }
    Rep *rep() const { return (Rep *)(h.p - 12); }
    ~Str() { func_00626D48(rep(), Alloc()); }
    Str &append(const char *s) { func_00627600(this, s, strlen(s)); return *this; }
};
Str operator+(const Str &a, const Str &b) throw() __asm__("func_0049BF08");
inline Str operator+(const Str &a, const char *s)
{
    Str r(a);
    r.append(s);
    return r;
}

extern "C" {
#ifdef VERSION_SCPS_15096
extern char D_006DBAA0[], D_006DBAD8[];
#else
extern char D_006DBAA0[], D_006DBAE8[];
#endif
void *func_001EEE34(void) throw();
void *func_003704E8(void *) throw();
int func_001EFA94(void *, const Str &) throw();
int func_0037052C(int) throw();

int func_001E9000(const char *a, const char *b)
{
#ifdef VERSION_SCPS_15096
    Str s = Str(D_006DBAA0) + Str(a) + Str(D_006DBAD8) + Str(b);
#else
    Str s = Str(D_006DBAA0) + Str(a) + D_006DBAE8 + Str(b);
#endif
    int r = func_001EFA94(func_003704E8(func_001EEE34()), s);
    func_0037052C(r);
    return r;
}
}
