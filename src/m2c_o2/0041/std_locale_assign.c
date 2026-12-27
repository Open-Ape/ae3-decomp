#include "common.h"

typedef struct LocaleImpl {
    s32 refs;
} LocaleImpl;

typedef struct Locale {
    LocaleImpl *impl;
} Locale;

void std_locale_Impl_destruct(LocaleImpl *impl);
void operator_delete(void *p);

static inline s32 exchange_and_add(s32 *mem, s32 val)
{
    s32 result = *mem;
    *mem += val;
    return result;
}

static inline void atomic_add(s32 *mem, s32 val)
{
    *mem += val;
}

/* Replaces a locale with a copy of another, releasing the previous implementation if no references remain. */
Locale *std_locale_assign(Locale *self, Locale *other)
{
    LocaleImpl *impl;
    atomic_add(&other->impl->refs, 1);
    impl = self->impl;
    if (exchange_and_add(&impl->refs, -1) == 1) {
        std_locale_Impl_destruct(impl);
        operator_delete(impl);
    }
    self->impl = other->impl;
    return self;
}
