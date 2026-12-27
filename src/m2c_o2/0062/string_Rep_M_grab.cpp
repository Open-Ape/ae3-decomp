// std::string::_Rep::_M_grab(const allocator &, const allocator &) (GCC 3.2 libstdc++ COW string):
// a non-leaked rep gets its reference count raised, a leaked one is cloned (string_Rep_M_clone = _M_clone).
struct Alloc { };
inline bool operator==(const Alloc &, const Alloc &) { return true; }
struct Rep;
extern "C" char *string_Rep_M_clone(Rep *r, const Alloc &a, int res) throw();

struct Rep {
    int _M_length;
    int _M_capacity;
    int _M_references;
    bool _M_is_leaked() const { return _M_references < 0; }
    char *_M_refdata() throw() { return (char *)(this + 1); }
    char *_M_refcopy() throw() { ++_M_references; return _M_refdata(); }
    char *_M_clone(const Alloc &a, int res = 0) { return string_Rep_M_clone(this, a, res); }
};

extern "C" char *string_Rep_M_grab(Rep *r, const Alloc &a1, const Alloc &a2)
{
    if (r->_M_is_leaked() || !(a1 == a2))
        return r->_M_clone(a1);
    return r->_M_refcopy();
}
