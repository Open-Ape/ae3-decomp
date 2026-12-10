#ifndef MMI_H
#define MMI_H

/* The game's idioms for 128-bit (MMI) values, which GCC can't operate on itself. */

/* 1 if a and b are equal. The game compares its 128-bit names with this one asm statement. */
static inline int EQ128(u128 a, u128 b)
{
    int r;
    __asm__("pceqw %0, %1, %2\n\t"
            "ppach %0, $0, %0\n\t"
            "nor %0, $0, %0\n\t"
            "sltiu %0, %0, 1"
            : "=r"(r)
            : "r"(a), "r"(b));
    return r;
}

#endif /* MMI_H */
