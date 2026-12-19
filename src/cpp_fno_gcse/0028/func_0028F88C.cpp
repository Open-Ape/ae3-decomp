/* Handle a named element: the first name queues the held entry in a global list created on first use, the
   two others clear the flag. The list is a std::vector of pointers (GCC 3.2 libstdc++ shape). */
#include "common.h"

typedef unsigned int size_t;
inline void *operator new(size_t, void *p) throw() { return p; }

template <typename _Iterator>
class __normal_iterator {
protected:
    _Iterator _M_current;
public:
    __normal_iterator() : _M_current(_Iterator()) {}
    explicit __normal_iterator(const _Iterator &__i) : _M_current(__i) {}
    const _Iterator &base() const { return _M_current; }
};

typedef void *_Tp;
typedef __normal_iterator<_Tp *> iterator;

struct vector;
extern "C" void func_0052285C(vector *v, iterator __position, const _Tp &__x);

struct vector {
    _Tp *_M_start;
    _Tp *_M_finish;
    _Tp *_M_end_of_storage;
    vector() : _M_start(0), _M_finish(0), _M_end_of_storage(0) {}
    iterator end() { return iterator(_M_finish); }
    void push_back(const _Tp &__x)
    {
        if (_M_finish != _M_end_of_storage) {
            new (_M_finish) _Tp(__x);
            ++_M_finish;
        } else
            func_0052285C(this, end(), __x);
    }
};

struct Node28F88C {
    u8 pad0[8];
    s32 pending;
    s32 flag;
};

extern "C" {
extern vector *D_00691FCC;
extern char D_006EF408[], D_006EF410[], D_006EF430[];
int strcmp(const char *, const char *);
void func_0028F88C(Node28F88C *self, const char *name);
}

void func_0028F88C(Node28F88C *self, const char *name)
{
    if (strcmp(name, D_006EF408) == 0) {
        /* matching device: unused local array, reserves the retail 16-byte stack area */
        s32 spare[2];

        if (D_00691FCC == 0) {
            D_00691FCC = new vector;
        }
        D_00691FCC->push_back((_Tp)self->pending);
        self->pending = 0;
    } else if (strcmp(name, D_006EF410) == 0 || strcmp(name, D_006EF430) == 0) {
        self->flag = 0;
    }
}
