#include "dropped_gadget.h"

typedef int v4si __attribute__((vector_size(16)));
typedef short v8hi __attribute__((vector_size(16)));

static inline bool equal(u128 a, u128 b) {
    v4si lanes = __builtin_mips5900_pceqw((v4si)a, (v4si)b);
    v8hi packed = __builtin_mips5900_ppach((v8hi)(__int128_t)0, (v8hi)lanes);
    __int128_t wide = (__int128_t)packed;
    u64 low = wide;
    u64 unequal = ~low;
    s32 result;
    /* matching device: test the inverted lane mask with sltiu. */
    __asm__("sltiu %0,%1,1" : "=r"(result) : "r"(unequal));
    return result;
}

/* The two halves of a name occupy consecutive quadwords. */
struct Name {
    u128 a, b;
    bool operator==(const Name &o) const { return equal(a, o.a) && equal(b, o.b); }
    bool operator!=(const Name &o) const { return !(*this == o); }
};

struct List;
extern "C" void func_0025CC5C(List *self, s32 key) throw();

/* Field names in this file are inferred from their use here. */
struct List {
    s32 *entries;
    s32 count;
    List(s32 key) { func_0025CC5C(this, key); }
};
struct Record {
    u8 pad[0x68];
    s32 key;
};

extern "C" {
extern s8 D_0072D520;
extern List *D_0072D528;
extern bool D_00696D04;
extern s32 D_00696D00; /* frames until func_00316F3C ends the wait */
extern const Name D_00708910;
extern const char D_00708930[];
Name *func_00207F78(void) throw();
Record *func_00290F68(Name *name) throw();
void *func_002716BC(void) throw();
s32 func_003713F8(void *table, const Name &name) throw();
Name Octaword_fromText(const char *text) throw();
s32 func_00370660(f32 seconds) throw();
}
void *operator new(unsigned size);

static inline void startWait(DroppedGadget &gadget)
{
    gadget.waits = true;
    gadget.known = false;
}

/* Reads the current stage's record, sets the flag at D_00696D04 and lets both gadgets wait for two seconds. */
extern "C" void func_00316D50(void) {
    if (!D_0072D520) {
        D_0072D520 = 1;
        D_0072D528 = 0;
    }
    Record *record = func_00290F68(func_00207F78());
    D_0072D528 = new List(record->key);

    D_00696D04 = func_003713F8(func_002716BC(), Name(D_00708910)) != 0;
    D_00696D04 = D_00696D04 && *func_00207F78() != Octaword_fromText(D_00708930);

    startWait(D_00696CA0);
    startWait(D_00696CD0);
    D_00696D00 = func_00370660(2.0f);
}
