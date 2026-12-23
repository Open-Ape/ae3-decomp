struct T { char data[0x80]; char member; ~T(); };
extern "C" void func_005124A8(void *p);
extern "C" void _ZdlPv(void *p);
inline T::~T() { func_005124A8(&member); }

struct Iter {
    T **cur;
    T *&operator*() const { return *cur; }
    Iter &operator++() { ++cur; return *this; }
};
inline bool operator!=(const Iter &a, const Iter &b) { return a.cur != b.cur; }

struct DeleteObject {
    void operator()(T *p) const { if (p) { p->~T(); _ZdlPv(p); } }
};

extern "C" DeleteObject func_0051009C(Iter first, Iter last, DeleteObject f)
{
    for (; first != last; ++first)
        f(*first);
    return f;
}
