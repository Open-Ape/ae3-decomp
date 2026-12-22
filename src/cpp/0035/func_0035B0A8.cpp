// Creates an object for a 32-byte name: rejects names that func_0035BD30/func_00365F78 flag, looks the
// entry up by its alternate name (func_00366038) or else by the name itself, logs D_00713AC0 if none is
// found; otherwise builds a descriptor (func_005B514C), news a 0xD0-byte object from it, keeps its handle
// in owner->list (std::vector push_back, GCC 3.2 shape) when valid, and calls func_0035AF20(name, 0x7F).
#include "common.h"

typedef unsigned int size_t;
inline void *operator new(size_t, void *p) throw() { return p; }

struct Name { char s[32]; } __attribute__((aligned(16)));

template <typename _Iterator>
class __normal_iterator {
protected:
    _Iterator _M_current;
public:
    __normal_iterator() : _M_current(_Iterator()) {}
    explicit __normal_iterator(const _Iterator &__i) : _M_current(__i) {}
    const _Iterator &base() const { return _M_current; }
};

typedef s32 _Tp;
typedef __normal_iterator<_Tp *> iterator;

struct vector;
extern "C" void func_005B4E14(vector *v, iterator __position, const _Tp &__x) throw();

struct vector {
    _Tp *_M_start;
    _Tp *_M_finish;
    _Tp *_M_end_of_storage;
    iterator end() { return iterator(_M_finish); }
    void push_back(const _Tp &__x)
    {
        if (_M_finish != _M_end_of_storage) {
            new (_M_finish) _Tp(__x);
            ++_M_finish;
        } else
            func_005B4E14(this, end(), __x);
    }
};

struct Owner {
    vector list;
    s32 pad[3];
    s32 f18;
};

struct Elem {
    Name name;
    char pad[0x6C - 0x20];
    s32 f6C;
    s32 pad70;
    s32 f74;
};

struct Desc {
    char pad0[0xC];
    u8 fC;
    char pad[0x80 - 0xD];
};

struct Self {
    Owner *owner;
};

struct Obj;

extern "C" {
extern char D_00713AC0[];
#ifdef VERSION_SCPS_15096
extern char D_JP_006F0B90[];
#endif
extern s32 D_00697F90;
s32 func_0035BD30(const Name *n) throw();
s32 func_00365F78(const Name *n) throw();
Name func_00366038(const Name &n) throw();
Elem *func_0035B010(Self *self, const Name *n) throw();
s32 func_0035AC60(s32 a) throw();
Desc func_005B514C(s32 a, s32 b, s32 c, Name n) throw();
void *func_0041B800(s32 size) throw();
void func_0035C7EC(Obj *o, const Desc &d) throw();
s32 func_00370488(Obj *o) throw();
s32 func_0037052C(s32 h) throw();
s32 func_003704E8(s32 h) throw();
#ifdef VERSION_SCPS_15096
void func_001E0D74(s32 a, const char *fmt, ...) throw();
#else
void func_001E0D74(s32 a, const char *fmt, const char *n) throw();
#endif
void func_0035AF20(Self *self, Name n, s32 c) throw();
}

extern "C" s32 func_0035B0A8(Self *self, const Name &k)
{
    Name key = k;
    if (func_0035BD30(&key))
        return 0;
    if (func_00365F78(&key))
        return 0;
    Name alt = func_00366038(key);
    Elem *e;
    if (func_0035B010(self, &alt))
        e = func_0035B010(self, &alt);
    else
        e = func_0035B010(self, &key);
    if (e != 0) {
        Desc d = func_005B514C(func_0035AC60(self->owner->f18), e->f6C, e->f74, e->name);
        d.fC = 0;
        Obj *o = (Obj *)func_0041B800(0xD0);
        func_0035C7EC(o, d);
        s32 h = func_00370488(o);
        if ((u8)func_0037052C(h))
            self->owner->list.push_back(h);
#ifdef VERSION_SCPS_15096
        func_001E0D74(func_003704E8(D_00697F90), D_JP_006F0B90, e->name.s, e->f6C, e->f74);
#endif
        func_0035AF20(self, e->name, 0x7F);
        return h;
    } else {
        func_001E0D74(func_003704E8(D_00697F90), D_00713AC0, alt.s);
        return 0;
    }
}
