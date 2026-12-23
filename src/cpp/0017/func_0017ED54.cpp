#include "common.h"

typedef int Words __attribute__((vector_size(16)));
typedef short Halves __attribute__((vector_size(16)));

/* matching device: compare four packed words and pack the comparison mask into the low 64 bits. */
static inline s32 equalHalf(s128 a, s128 b)
{
    Words mask = __builtin_mips5900_pceqw((Words)a, (Words)b);
    Halves packed = __builtin_mips5900_ppach((Halves)(s128)0, (Halves)mask);
    s128 full = (s128)packed;
    u64 bits = full;
    s32 result;
    u64 n = ~bits;
    /* matching device: reduce the packed comparison to a single flag. */
    __asm__("sltiu %0,%1,1" : "=r"(result) : "r"(n));
    return result;
}

struct Name {
    s128 lo, hi;
    /* matching device: short-circuit after the low quadword comparison. */
    bool operator==(const Name &n) const { return equalHalf(lo, n.lo) && equalHalf(hi, n.hi); }
};

extern "C" {
void Octaword_fromText(Name *, const char *);
f32 atoff(const char *);
extern Name D_006CF1B0, D_006CF1D0;
s32 func_0018B5E8(void *, int);
struct Transform { u8 pad[0x30]; s128 position; };
Transform *func_00275FF8(void *);
s32 func_0036252C(const Name *, s128, s32, s32, u8, s32, u8, f32);
}

/* Inferred from the fallback virtual call and the step pointer at offset 8. */
struct Context;
struct Handler {
    virtual void dispatch(Context *, s32, const char **);
};
struct Context {
    u8 pad[0x18];
    Handler *handler;
};
struct Owner {
    void *vtable;
    Context *context;
    void *steps;
};

extern "C" void func_0017ED54(Owner *self, void *object, s32 count, const char **args)
{
    Name key, expected;
    Octaword_fromText(&key, args[0]);
    expected = D_006CF1B0;
    if (key == expected) {
        func_0018B5E8(self->steps, 2);
        return;
    }
    expected = D_006CF1D0;
    if (key == expected) {
        /* The sound command requires a name and accepts an optional volume. */
        f32 volume = count >= 3 ? atoff(args[2]) : 1.0f;
        s128 position = func_00275FF8(object)->position;
        Name name;
        Octaword_fromText(&name, args[1]);
        func_0036252C(&name, position, 64, 64, 0, 0, 0, volume);
    } else {
        Context *context = self->context;
        context->handler->dispatch(context, count, args);
    }
}
