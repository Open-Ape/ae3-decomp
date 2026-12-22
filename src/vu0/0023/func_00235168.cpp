#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef short Halves __attribute__((vector_size(16)));
/* matching device: the constant vector register (0, 0, 0, 1). */
register Vec vz asm("vf0");

/* True when all four words of the quadwords are equal. */
static inline s32 equalHalf(Words a, Words b)
{
    Words mask = __builtin_mips5900_pceqw(a, b);
    Halves packed = __builtin_mips5900_ppach((Halves)(s128)0, (Halves)mask);
    s128 full = (s128)packed;
    u64 bits = full;
    s32 result;
    /* matching device: test the inverted 64-bit mask. */
    asm("sltiu %0,%1,1" : "=r"(result) : "r"(~bits));
    return result;
}

struct Name {
    Words lo, hi;
};

struct Matrix {
    u128 rows[4];
};

struct Entry {
    Name name;
    Matrix matrix;
    s32 id;
};

struct Tracker {
    virtual void first();
    virtual void second();
    virtual u128 position();
};

/* Partial layout: the entries, the tracked position and the current entry. */
struct Group {
    Entry *begin, *end, *limit;
    u8 pad0C[0x404];
    Tracker *tracker;
    u8 pad414[0xC];
    Matrix matrix;
    u128 offset;
    Name current;
    bool idle() const { return equalHalf(current.lo, (Words)(s128)0) && equalHalf(current.hi, (Words)(s128)0); }
};

extern "C" {
extern Group *D_00649090;
extern Entry *D_00649094;
extern s32 D_00649098;
Entry *func_004F2090(Group *, const Name *);
u128 func_00468E24(Matrix *, Vec);
}

/* Refreshes the shared entry range and copies the placement of the current entry. */
extern "C" void func_00235168()
{
    Group *group = D_00649090;
    D_00649094 = group->begin;
    D_00649098 = group->end - group->begin;
    const Name *name = &group->current;
    if (group->idle())
        return;
    Entry *entry = func_004F2090(group, name);
    if (entry) {
        u128 origin = func_00468E24(&entry->matrix, vz);
        Vec position = (Vec)((Tracker *)&group->tracker)->position();
        position = __builtin_mips5900_vsub(15, (Vec)origin, position, position);
        group->offset = (u128)position;
        group->matrix.rows[0] = entry->matrix.rows[0];
        group->matrix.rows[1] = entry->matrix.rows[1];
        group->matrix.rows[2] = entry->matrix.rows[2];
        group->matrix.rows[3] = entry->matrix.rows[3];
    }
}
