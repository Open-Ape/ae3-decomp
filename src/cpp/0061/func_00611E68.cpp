#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

/* matching device: ppacw asm helpers, the game's Vec4(x, y, z, w) as in src/m2c/no_sibcall/func_005C4EC0.c */
static inline u128 MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy;
    u128 zw;
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (u128)__builtin_mips5900_ppacw((v4si)zw, xy);
}

struct Obj;

template <typename _Iterator>
class __normal_iterator {
protected:
    _Iterator _M_current;
public:
    __normal_iterator() : _M_current(_Iterator()) {}
    explicit __normal_iterator(const _Iterator &__i) : _M_current(__i) {}
    const _Iterator &base() const { return _M_current; }
    __normal_iterator &operator++() { ++_M_current; return *this; }
    Obj *&operator*() const { return *_M_current; }
};
template <typename _I>
inline bool operator!=(const __normal_iterator<_I> &a, const __normal_iterator<_I> &b) { return a.base() != b.base(); }

typedef __normal_iterator<Obj **> iterator;

struct vector {
    Obj **_M_start;
    Obj **_M_finish;
    Obj **_M_end_of_storage;
    iterator begin() { return iterator(_M_start); }
    iterator end() { return iterator(_M_finish); }
};

extern "C" {
void func_00379EF8(void *, u128, s32);
void func_00379128(void);
void func_0037913C(void);
void func_00612120(Obj *);
}

struct Self {
    u8 pad0[0x270];
    u8 color[0xB4];
    vector list;
};

extern "C" void func_00611E68(Self *self)
{
    func_00379EF8(self->color, MakeVec4(1.0f, 1.0f, 0.0f, 1.0f), 0);
    func_00379128();
    func_0037913C();
    for (iterator it = self->list.begin(); it != self->list.end(); ++it)
        func_00612120(*it);
}
