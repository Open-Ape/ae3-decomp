// SoundEffectManager_print: prints a resource table into a debug text window: header, then one line per handle of the
// owner's std::vector (name at +0x30, handle, and fields of the resolved object), with a different format for
// entries whose loaded flag (+0xC) is clear. The handle argument goes through a by-value helper (getp): retail
// evaluates it in argument order (between the calls) and shares its load with the neighbouring call's argument.
#include "common.h"

struct Res {
    s32 f0, f4, f8;
    u8 loaded;
    char pad[0x30 - 0xD];
    char name[0x30];
    s32 f60;
    s32 pad64[2];
    s32 f6C;
};

extern "C" {
void *debugConsoles_get(void) throw();
void *DebugConsoles_getConsole(void *a, s32 b) throw();
s32 Console_moveTo(void *a, s32 b, s32 c) throw();
s32 Console_print(void *a, const char *fmt, ...) throw();
Res *SHandle_h2p(void *h) throw();
extern char D_00713BF0[];
extern char D_00713C08[];
extern char D_00713C48[];
}

template <typename _Iterator>
class __normal_iterator {
protected:
    _Iterator _M_current;
public:
    __normal_iterator() : _M_current(_Iterator()) {}
    explicit __normal_iterator(const _Iterator &__i) : _M_current(__i) {}
    void *&operator*() const { return *_M_current; }
    __normal_iterator &operator++() { ++_M_current; return *this; }
    const _Iterator &base() const { return _M_current; }
};

template <typename _Iterator>
inline bool operator!=(const __normal_iterator<_Iterator> &__lhs, const __normal_iterator<_Iterator> &__rhs)
{ return __lhs.base() != __rhs.base(); }

typedef __normal_iterator<void **> Iter;

struct Vec {
    void **_M_start;
    void **_M_finish;
    Iter begin() { return Iter(_M_start); }
    Iter end() { return Iter(_M_finish); }
};

struct Owner { Vec *v; };
static inline void *getp(Iter i) { return *i; }

extern "C" void SoundEffectManager_print(Owner *self)
{
    void *w = DebugConsoles_getConsole(debugConsoles_get(), 2);
    Console_moveTo(w, 12, 200);
    Console_print(w, D_00713BF0);
    for (Iter it = self->v->begin(); it != self->v->end(); ++it) {
        if (SHandle_h2p(*it)->loaded) {
            Console_print(w, D_00713C08, SHandle_h2p(*it)->name, getp(it), SHandle_h2p(*it)->f60,
                          SHandle_h2p(*it)->f0, SHandle_h2p(*it)->f4, SHandle_h2p(*it)->f8,
                          SHandle_h2p(*it)->f6C);
        } else {
            Console_print(w, D_00713C48, SHandle_h2p(*it)->name, getp(it), SHandle_h2p(*it)->f60,
                          SHandle_h2p(*it)->f0, SHandle_h2p(*it)->f4, SHandle_h2p(*it)->f8);
        }
    }
}
