// Reconstructed from retail iterator loop; destructor 005D9470.
// std::for_each(first, last, DeleteObject()) over a vector<T *> (GCC 3.2 libstdc++ shape), placeholder names.
// func_005D9470 = T::~T, func_0041A3B0 = operator delete.
struct T { ~T(); };
extern "C" void func_005D9470(T *p);
extern "C" void func_0041A3B0(void *p);
inline T::~T() { func_005D9470(this); }

struct Iter {
    T **cur;
    T *&operator*() const { return *cur; }
    Iter &operator++() { ++cur; return *this; }
};
inline bool operator!=(const Iter &a, const Iter &b) { return a.cur != b.cur; }

struct DeleteObject {
    void operator()(T *p) const { if (p) { p->~T(); func_0041A3B0(p); } }
};
extern "C" void func_005D9470(T *p);


extern "C" DeleteObject func_005D8B84(Iter first, Iter last, DeleteObject f)
{
    for (; first != last; ++first)
        f(*first);
    return f;
}
