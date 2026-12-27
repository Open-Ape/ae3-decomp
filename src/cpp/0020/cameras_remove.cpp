#include "common.h"

extern "C" void *memmove(void *, const void *, unsigned int);

struct Obj {
    virtual ~Obj();
};

struct Iter {
    Obj **p;
    Iter(Obj **q) : p(q) {}
    Obj *&operator*() const { return *p; }
    Iter &operator++()
    {
        p++;
        return *this;
    }
    bool operator!=(const Iter &o) const { return p != o.p; }
};

struct Vec {
    Obj **begin_;
    Obj **end_;
    Iter begin() { return Iter(begin_); }
    Iter end() { return Iter(end_); }
    void erase(Iter pos)
    {
        Obj **first = pos.p + 1;
        if (first != end_)
            memmove(pos.p, first, sizeof(Obj *) * (end_ - first));
        --end_;
    }
};

extern "C" {
extern Vec D_00647A78;
}

/* Deletes a camera and takes it out of the list; returns false if it is not in the list. */
extern "C" bool cameras_remove(Obj *obj)
{
    for (Iter it = D_00647A78.begin(); it != D_00647A78.end(); ++it) {
        if (*it == obj) {
            delete *it;
            D_00647A78.erase(it);
            return true;
        }
    }
    return false;
}
