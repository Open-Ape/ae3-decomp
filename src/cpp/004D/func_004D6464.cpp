#include "common.h"

typedef int Words __attribute__((vector_size(16)));
typedef short Halves __attribute__((vector_size(16)));

/* matching device: compare four packed words and pack the comparison mask into the low 64 bits. */
static inline s32 Equal(u128 a, u128 b)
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
    u128 lo, hi;
    bool operator==(const Name &b) const
    {
        return Equal(lo, b.lo) && Equal(hi, b.hi);
    }
};

/* matching device: hold the low half until the upper load finishes. */
static inline const Name &load(Name &dest, volatile Name *src)
{
    u128 lo = src->lo;
    u128 hi = src->hi;
    asm("" : "+r"(lo) : "r"(hi));
    dest.lo = lo;
    dest.hi = hi;
    return dest;
}

/* The key, state and timer offsets follow the two name tests and update calls. */
struct Message {
    Name key;
    u8 pad[0x88];
    s32 state;
};

extern "C" {
extern Message D_00772030;
extern s8 D_0072D3C8;
void func_004D6118(Name *);
}

static inline Message &current()
{
    if (!D_0072D3C8) {
        func_004D6118(&D_00772030.key);
        D_0072D3C8 = 1;
    }
    return D_00772030;
}

struct Handler {
    void *vtable;
    void **owner;
    u8 started;
    f32 time;
    u8 sent;
};

extern "C" {
extern Name D_006DF080, D_006DF0A0, D_006DF0C0;
extern f32 D_00635488;
void func_0020AD90(s32 *, s32, s32, s32, s32);
void entities_setRunningKinds(s32);
void func_0020C5CC(s32);
void *func_00207AFC(void *);
void entities_clearRunsAlways();
s32 func_00236B44();
void *func_00207CA0(void *, u8);
void *func_0029157C();
s32 func_00236508();
void func_0029169C(void *, s32);
void *func_00207AB4(void *, s32);
void func_0026CEDC();
void func_00362178(const Name &);
s32 func_0026CC60();
/* The caller passes the result directly to the owner update. */
void *func_004D66E0(Handler *);
void func_0020C2D8(void **, void *);
}

extern "C" void *func_004D6464(Handler *self)
{
    struct Local { Name key; s32 data[4]; } local;
    Message &message = current();
    if (!self->started) {
        func_0020AD90(local.data, 2, 0, 0, 0);
        entities_setRunningKinds(local.data[0]);
        func_0020C5CC(0);
        self->started = 1;
        return 0;
    }
    if (message.key == load(local.key, &D_006DF080)) return func_00207AFC(self->owner);
    if (message.key == load(local.key, &D_006DF0A0)) {
        if (message.state == 2) {
            self->time = 0.0f;
            entities_setRunningKinds(-1);
            entities_clearRunsAlways();
            return 0;
        }
        if (message.state == 1) {
            if (func_00236B44()) return func_00207CA0(self->owner, 1);
            void *target = func_0029157C();
            func_0029169C(target, func_00236508());
        }
        entities_clearRunsAlways();
        return func_00207AB4(self->owner, 0);
    }
    if (self->time >= 0.0f) {
        self->time += D_00635488;
        if (!self->sent) {
            if (self->time > 4.5f) {
                func_0026CEDC();
                func_00362178((local.key = D_006DF0C0));
                self->sent = 1;
            }
        } else if (!func_0026CC60()) {
            void **owner = self->owner;
            func_0020C2D8(owner, func_004D66E0(self));
        }
    }
    return 0;
}
