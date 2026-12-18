/* matching device: -fno-strict-aliasing keeps the counter clears after the key loads. */
#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef signed char v16qi __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* Guessed from the 64-byte table stride and 48-byte list entries. */
struct Key { u128 lo, hi; };
struct Record { Key key; u8 pad[32]; };
struct Entry { Key key; int index, value; unsigned type; int tail; };
struct List { Entry *entries; int count; };

extern "C" {
extern const Key D_006EBC10, D_006EBC30, D_006EBC50, D_006EBC70;
extern Record *D_00691FD8;
extern int D_00691FDC;
extern u8 D_00649910[];
extern s8 D_0072D450;
extern u8 D_0072D458[];
void func_0036D498(void *);
void func_0025D474();
int atexit(void (*)());
s32 func_0036D6F4(void *, const Key *);
s32 func_00290EC4(const Key &);
s32 func_0044BDD8(s128, s128);
u8 func_0025C450(s32);
}

static inline u8 *registry(s8 ready = D_0072D450)
{
    if (!ready) {
        func_0036D498(D_0072D458);
        D_0072D450 = 1;
        atexit(func_0025D474);
    }
    return D_0072D458;
}

static inline bool matches(const Key &key, const Key &pattern)
{

    u128 subject = key.lo;

    /* matching device: load the subject before the mask. */
    __asm__("" : "+r"(subject));
    u128 patternLo = pattern.lo;
    v16qi mask;

    /* matching device: use the zero register to find wildcard bytes. */
    __asm__("pceqb %0,%1,$0" : "=r"(mask) : "r"(patternLo));

    mask = __builtin_mips5900_pceqb(mask, (v16qi)(s128)0);

    /* matching device: finish copying the pattern before filtering. */
    asm("" : "+r"(mask) : "m"(pattern));
    v2di filtered = __builtin_mips5900_pand((v2di)subject, (v2di)mask);

    v4si equal = __builtin_mips5900_pceqw((v4si)filtered, (v4si)patternLo);
    int same;

    /* matching device: reduce the four packed comparisons to one flag. */
    __asm__("ppach %0,$0,%1\n\tnot %0,%0\n\tsltiu %0,%0,1" : "=r"(same) : "r"(equal));
    return same && func_0044BDD8(key.hi, pattern.hi);
}

struct Counts {
    int total, active, other, otherActive, special, specialActive, final;
};

extern "C" void func_0025CD68(Counts *self)
{
    self->total = 0;
    self->active = 0;
    self->other = 0;
    self->otherActive = 0;
    self->special = 0;
    self->specialActive = 0;
    self->final = 0;
    u32 flags = (u32)D_00649910;

    Key first = D_006EBC10;
    Key key;
    Key second;
    for (int i = func_00290EC4(first); i < D_00691FDC; ++i) {
        const Record *table = D_00691FD8;
        u32 offset = i * sizeof(Record);
        s8 gate = D_0072D450;
        key = *(const Key *)((const u8 *)table + offset);
        List *list = (List *)func_0036D6F4(registry(gate), &key);
        if (!list) continue;
        first = D_006EBC30;
        if (matches(key, first)) continue;
        second = D_006EBC50;
        if (matches(key, second)) {
            if (*(u8 *)(list->entries[0].index + flags + 0xCC)) ++self->specialActive;
            ++self->special;
        } else {
            for (int j = 0; j < list->count; ++j) {
                Entry &e = list->entries[j];
                u8 on = *(u8 *)(e.index + flags + 0xCC);
                if (e.type < 2) {
                    ++self->total;
                    if (on) ++self->active;
                } else if (func_0025C450(e.type - 2)) {
                    ++self->other;
                    if (on) ++self->otherActive;
                }
            }
        }
    }

    u8 *reg = registry();
    second = D_006EBC70;
    List *list = (List *)func_0036D6F4(reg, &second);
    if (list) self->final = *(u8 *)(list->entries[0].index + flags + 0xCC) != 0;
}
