/*
 * Part of puppet.cpp: sets the only variable of the file that has a constructor, the matrix Puppet_noMarkPlace. The compiler
 * wrote this function itself; the reason why it does not come out of the joined file is not known.
 * matching device: -O2, with which both copies of the matrix are written in the order of retail.
 */
#include "game/types.h"
#include "game/models/i3d.h"

typedef int Words __attribute__((vector_size(16)));
typedef long long Doublewords __attribute__((vector_size(16)));

/* matching device: a row as a union, so that the compiler takes every two rows for possibly the same memory. */
union Row {
    Words words;
    Doublewords doublewords;
};

/* matching device: the constant register of the vector unit, (0, 0, 0, 1) */
register simd::Floats unit asm("vf0");

extern "C" Matrix Puppet_noMarkPlace;

/* The identity, first made in `made` and then in `out`; `made` is not used afterwards. Each row is the one below it, turned by
 * one place. */
static inline void setIdentity(Matrix &out, Row *made)
{
    Doublewords zero = (Doublewords)(__int128_t)0;
    Doublewords w = __builtin_mips5900_pcpyud(zero, (Doublewords)__builtin_mips5900_prot3w((Words)unit));
    Doublewords y = __builtin_mips5900_pcpyud(w, zero);
    Words x = __builtin_mips5900_prot3w((Words)y);
    Words z = __builtin_mips5900_prot3w(x);
    Row *rows = (Row *)out.row;
    rows[3].words = (Words)w;
    rows[1].words = (Words)y;
    /* matching device: the two statements without instructions keep the order of the pairs. */
    asm("" : "+m"(rows[3]));
    made[1].words = (Words)y;
    asm("" ::: "memory");
    rows[2].words = z;
    rows[0].words = x;
    made[3].words = (Words)w;
    made[0].words = x;
    made[2].words = z;
}

/* initializes 1 and priority 0xFFFF: the call at the start of the program. */
extern "C" void puppetFile_initStatics(s32 initializes, s32 priority)
{
    if (((priority ^ 0xFFFF) | (initializes ^ 1)) == 0) {
        Matrix made;
        setIdentity(Puppet_noMarkPlace, (Row *)made.row);
    }
}
