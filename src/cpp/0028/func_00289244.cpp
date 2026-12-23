#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

static inline u128 pack(f32 x, f32 y, f32 z, f32 w)
{
    /* matching device: pack the scalar pairs before joining them into one quadword. */
    v4si xy, zw;
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (u128)__builtin_mips5900_ppacw(zw, xy);
}

struct Name { u128 lo, hi; };
/* Partial layout inferred from the old object cleanup and vector stores. */
struct Item_00289244 { u8 data[0x84]; };
struct State_00289244 {
    s32 field0;
    Item_00289244 *item;
    s32 handle;
    f32 fieldC;
    s32 field10, field14, field18;
    u128 first, second;
    u8 enabled;
};

extern "C" {
extern const char D_006EE5D0[];
void func_005210E0(Item_00289244 *);
void func_00520EF8(Item_00289244 *, const char *, const char *);
void *func_002716BC();
Name Octaword_fromText(const char *);
s32 func_003713F8(void *, const Name &);
void func_0028933C(State_00289244 *, u8);
}

static inline u8 lookupEnabled()
{
    void *state = func_002716BC();
    return (u8)func_003713F8(state, Octaword_fromText(D_006EE5D0));
}

#ifdef VERSION_SCES_53642
extern "C" void func_00289244(State_00289244 *self, const char *first, const char *second, u8 force)
#else
extern "C" void func_00289244(State_00289244 *self, const char *first, const char *second)
#endif
{
    Item_00289244 *item = self->item;
    if (item) {
        func_005210E0(item);
        ::operator delete(item);
    }
    item = new Item_00289244;
    func_00520EF8(item, first, second);
    self->item = item;
    self->first = pack(0.75f, 0.75f, 1.0f, 0.0f);
    self->fieldC = 0.0f;
    self->second = pack(0.5f, 0.81f, 0.0f, 0.0f);
    self->field10 = -1;
#ifdef VERSION_SCPS_15096
    void *state = func_002716BC();
    self->enabled = func_003713F8(state, Octaword_fromText(D_006EE5D0));
#elif defined(VERSION_SCES_53642)
    func_0028933C(self, force || lookupEnabled());
#else
    func_0028933C(self, lookupEnabled());
#endif
    self->field18 = self->field14 = 0;
}
