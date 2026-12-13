#include "common.h"

struct Name {
    union {
        char s[32];
        u128 q[2];
    };
};

struct Entry {
    Name name;
    char *data;
    s32 pad[3];
};

template <typename _Iterator, typename _Ref>
class __normal_iterator {
protected:
    _Iterator _M_current;
public:
    explicit __normal_iterator(const _Iterator &__i) : _M_current(__i) {}
    const _Iterator &base() const { return _M_current; }
    __normal_iterator operator+(const int &__n) const { return __normal_iterator(_M_current + __n); }
    _Ref operator*() const { return *_M_current; }
};
template <typename _IL, typename _IR, typename _RL, typename _RR>
inline int operator-(const __normal_iterator<_IL, _RL> &a, const __normal_iterator<_IR, _RR> &b) { return a.base() - b.base(); }
typedef __normal_iterator<Entry *, Entry &> iterator;
typedef __normal_iterator<const Entry *, const Entry &> const_iterator;

struct Vec {
    Entry *_M_start;
    Entry *_M_finish;
    Entry *_M_end_of_storage;
    iterator begin() { return iterator(_M_start); }
    const_iterator begin() const { return const_iterator(_M_start); }
    iterator end() { return iterator(_M_finish); }
    const_iterator end() const { return const_iterator(_M_finish); }
    u32 size() const { return u32(end() - begin()); }
    Entry &operator[](u32 n) { return *(begin() + n); }
};

struct Lists {
    Vec anims;   // 0x00 i3r
    Vec texs;    // 0x0C tm2
    Vec models;  // 0x18 i3m
};

extern "C" {
s32 func_0028A31C();
s32 func_00253074();
s32 func_0025F0CC();
void func_0028A820(s32, char *, char *);
void func_00253324(s32, Name *, char *);
void func_0025F1A4(s32, Name *, char *);
}

extern "C" void func_0026E584(Lists *self)
{
    s32 m = func_0028A31C();
    for (u32 i = 0; i < self->texs.size(); i++) {
        func_0028A820(m, self->texs[i].name.s, self->texs[i].data);
    }
    s32 a = func_00253074();
    for (u32 i = 0; i < self->anims.size(); i++) {
        func_00253324(a, &self->anims[i].name, self->anims[i].data);
    }
    s32 b = func_0025F0CC();
    for (u32 i = 0; i < self->models.size(); i++) {
        func_0025F1A4(b, &self->models[i].name, self->models[i].data);
    }
}
