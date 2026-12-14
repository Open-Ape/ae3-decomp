#include "common.h"

typedef int _Atomic_word;

static inline void __atomic_add(volatile _Atomic_word *__mem, int __val) {
    *__mem += __val;
}

struct LocaleImpl {
    _Atomic_word _M_references;
    inline void _M_add_reference() throw() { __atomic_add(&_M_references, 1); }
};

extern "C" LocaleImpl *D_0069E620; /* locale::_S_classic */
extern "C" LocaleImpl *D_0069E624; /* locale::_S_global */
extern "C" void func_00416FE8(void); /* locale::classic() */

struct Locale {
    LocaleImpl *_M_impl;
};

static inline void _S_initialize() {
    if (!D_0069E620) {
        func_00416FE8();
    }
}

extern "C" void func_00416558(Locale *self) throw() {
    _S_initialize();
    (self->_M_impl = D_0069E624)->_M_add_reference();
}
