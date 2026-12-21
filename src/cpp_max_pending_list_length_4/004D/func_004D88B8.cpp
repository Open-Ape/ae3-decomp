#include "common.h"
/* matching device: --param max-pending-list-length=4 keeps the first high load ahead of the comparison. */

typedef int Words __attribute__((vector_size(16)));
typedef short Halves __attribute__((vector_size(16)));

/* Each name is compared as two groups of four words. */
static inline s32 equalHalf(u128 a, u128 b)
{
    Words mask = __builtin_mips5900_pceqw((Words)a, (Words)b);
    Halves packed = __builtin_mips5900_ppach((Halves)(s128)0, (Halves)mask);
    s128 full = (s128)packed;
    u64 bits = full;
    s32 result;
    /* matching device: test the inverted 64-bit mask. */
    asm("sltiu %0,%1,1" : "=r"(result) : "r"(~bits));
    return result;
}

struct Name {
    u128 lo, hi;
};

/* The message fields follow the key tests and the names passed to each handler. */
struct Message {
    u8 pad[0x10];
    Name key, source, target, stage;
    s32 mode;

    bool firstMatch(Name &copy, const Name &n) const
    {
        u128 lo = n.lo, hi = n.hi;
        copy.lo = lo;
        s32 match = equalHalf(key.lo, lo);
        /* matching device: keep the high store in the branch delay slot. */
        asm("" : "+r"(hi) : "r"(match));
        copy.hi = hi;
        return match && equalHalf(key.hi, hi);
    }

    bool matches(const Name &n) const
    {
        return equalHalf(key.lo, n.lo) && equalHalf(key.hi, n.hi);
    }
};
struct Stage { Name key; Name *name; };
struct Entry { u8 pad[0x68]; Stage *stage; };

extern "C" {
extern const Name D_006DF660, D_006DF680, D_006DF6A0, D_006DF6C0;
extern const Name D_006DF6E0, D_006DF700, D_006DF720;
s32 func_00207F84();
s32 func_002BD928(const Name *);
void *func_002BD9EC();
void *func_0020C3F8(Name *, Name *);
void func_00270DA8();
void func_00203660();
void *func_0022051C(Name *, s32);
Entry *func_00290F68(const Name *);
s32 func_00290BC0(Entry *);
void func_00203154(s32);
void *func_0020C2F4(Name *, s32);
Name *func_00207F78();
void *func_00271710();
s32 func_003713F8(void *, const Name &);
void *func_004D8BBC(Message *);
}

extern "C" void *func_004D88B8(Message *self)
{
    Name key, value;
    if (self->firstMatch(key, D_006DF660)) {
        if (func_00207F84() && func_002BD928(&self->source))
            return func_002BD9EC();
        return func_0020C3F8(&self->source, &self->target);
    }

    func_00270DA8();
    if (self->matches(key = D_006DF680)) {
        func_00203660();
        return func_0022051C(&self->stage, self->mode);
    }
    if (self->matches(key = D_006DF6A0)) {
        func_00203660();
        s32 id = func_00290BC0(func_00290F68(&self->stage));
        if (id)
            func_00203154(id);
        return func_0020C2F4(&self->stage, self->mode);
    }
    if (self->matches(key = D_006DF6C0)) {
        func_00203660();
        value = D_006DF6E0;
        return func_0020C2F4(&value, 0);
    }
    if (self->matches(value = D_006DF700)) {
        func_00203660();
        Name *name = func_00290F68(func_00207F78())->stage->name;
        void *table = func_00271710();
        key = D_006DF720;
        return func_0020C2F4(name, func_003713F8(table, key));
    }
    return func_004D8BBC(self);
}
