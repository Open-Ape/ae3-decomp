// std::for_each(first, last, DeleteObject()) over a vector<T *> (GCC 3.2 libstdc++ shape), placeholder names.
// T::~T is inline: it destroys the members at 0x54, 0x50 and 0x40; func_0041A3B0 = operator delete.
struct T;
extern "C" void func_00512228(void *p);
extern "C" void func_00512278(void *p);
extern "C" void func_00512398(void *p);
extern "C" void func_0041A3B0(void *p);
struct T {
    char pad[0x58];
    ~T() { func_00512228((char *)this + 0x54); func_00512278((char *)this + 0x50); func_00512398((char *)this + 0x40); }
};

struct Iter {
    T **cur;
    T *&operator*() const { return *cur; }
    Iter &operator++() { ++cur; return *this; }
};
inline bool operator!=(const Iter &a, const Iter &b) { return a.cur != b.cur; }

struct DeleteObject {
    void operator()(T *p) const { if (p) { p->~T(); func_0041A3B0(p); } }
};

extern "C" DeleteObject func_005101E4(Iter first, Iter last, DeleteObject f)
{
    for (; first != last; ++first)
        f(*first);
    return f;
}
