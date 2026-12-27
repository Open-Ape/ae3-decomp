/*
 * std::for_each(first, last, DeleteObject()) of the library, for the shapes of a ShapeSet: deletes every shape from first to
 * last.
 */
/* Any class with a virtual destructor. */
struct Deletable {
    virtual ~Deletable();
};

struct Iter {
    Deletable **cur;
    Deletable *&operator*() const { return *cur; }
    Iter &operator++() { ++cur; return *this; }
};
inline bool operator!=(const Iter &a, const Iter &b) { return a.cur != b.cur; }

struct DeleteObject {
    void operator()(Deletable *p) const { if (p) delete p; }
};



extern "C" DeleteObject deleteSensors(Iter first, Iter last, DeleteObject f)
{
    for (; first != last; ++first)
        f(*first);
    return f;
}
