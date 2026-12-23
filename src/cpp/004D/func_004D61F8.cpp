/* Starts the scene on the first call and reports the next state once it is idle. A "cancelDress"
 * message stops the running step. The purpose is inferred from that name. */
#include "common.h"

typedef int Words __attribute__((vector_size(16)));
typedef short Halves __attribute__((vector_size(16)));

static inline s32 reduce(Words mask)
{
    Halves packed = __builtin_mips5900_ppach((Halves)(s128)0, (Halves)mask);
    s128 full = (s128)packed;
    u64 bits = full;
    s32 result;
    /* matching device: reduce the packed comparison to a single flag. */
    asm("sltiu %0,%1,1" : "=r"(result) : "r"(~bits));
    return result;
}

struct Name { u128 lo, hi; };

/* The state offset follows func_004D6464. */
struct Message {
    Name key;
    u8 pad[0x88];
    s32 state;
};

struct Handler {
    void *vtable;
    void *owner;
    u8 started;
};

extern "C" {
extern Message D_00772030;
extern s8 D_0072D3C8;
extern Name D_006DF030; /* cancelDress */
void func_004D6118(Name *);
void func_0020AD90(s32 *, s32, s32, s32, s32);
void entities_setRunningKinds(s32);
void func_0020C5CC(s32);
void func_00292D64();
void func_00292D74();
s32 func_00292DDC();
void *func_00207AB4(void *, s32);
void *func_004D61F8(Handler *self);
}

static inline Message &current()
{
    if (!D_0072D3C8) {
        func_004D6118(&D_00772030.key);
        D_0072D3C8 = 1;
    }
    return D_00772030;
}

/* Whether the current message has this name. The name is copied to the stack first. */
static inline bool matches(Name &copy, const Name &name)
{
    Name &key = current().key;
    u128 lo = name.lo;
    u128 hi = name.hi;
    copy.lo = lo;
    Words mask = __builtin_mips5900_pceqw((Words)key.lo, (Words)lo);
    /* matching device: finish the upper load before packing the first comparison. */
    asm("" : "+r"(mask) : "r"(hi));
    s32 same = reduce(mask);
    /* matching device: store the upper half after the first comparison and the key address. */
    asm("" : "+r"(same) : "m"(copy.hi), "r"(&key));
    copy.hi = hi;
    return same && reduce(__builtin_mips5900_pceqw((Words)key.hi, (Words)hi));
}

void *func_004D61F8(Handler *self)
{
    struct { Name key; s32 data[4]; } local;
    if (!self->started) {
        func_0020AD90(local.data, 2, 0, 0, 0);
        entities_setRunningKinds(local.data[0]);
        func_0020C5CC(0);
        func_00292D64();
        self->started = 1;
    }
    if (matches(local.key, D_006DF030) && func_00292DDC())
        func_00292D74();
    if (func_00292DDC())
        return 0;
    return func_00207AB4(self->owner, 0);
}
