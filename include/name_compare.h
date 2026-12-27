#ifndef NAME_COMPARE_H
#define NAME_COMPARE_H

/*
 * Comparing 16-byte names. The game keeps short texts (names of objects, models, bones, motions) in one 128-bit integer,
 * filled up with zeros, and compares all 16 letters at once. A long name (simd::Octaword) is two of them. A few functions
 * compare vectors of four floats the same way, bit by bit.
 *
 * The compiler has no == for 128 bits. Retail takes four instructions, and each function here is made of them:
 *
 *   pceqw   compares the four words: all ones in each word that is equal
 *   ppach   packs the result into the low 64 bits, 16 bits for each word: all ones if the names are the same
 *   nor     inverts it: 0 if the names are the same
 *   sltiu   turns that into the answer 1 (the same) or 0
 *
 * Between ppach and sltiu the value is a mask of 64 bits. Keep it in a u64: an int has only the half of it that stands for
 * the first eight letters. The answer is 0 or 1 and fits everywhere.
 *
 * Which one to take:
 *
 *   sameName, emptyName, differentName    the answer 1 or 0. Try these first.
 *   nameDifference, equalWords            the mask, where retail tests or selects with the mask itself.
 *   sameNameAsm2, -Asm3, -Asm4            sameName with the last two, the last three or all four instructions in one asm
 *                                         statement, so that the compiler cannot move other code between them. Only for
 *                                         functions that do not match with sameName.
 */

#include "m2c_ee_packed.h"

/* For each of the four words that is equal in a and b, 16 bits that are ones. All ones: the names are the same. */
static inline u64 equalWords(u128 a, u128 b)
{
    return m2c_ee_ppach(0, m2c_ee_pceqw(a, b));
}

/* 0 if the names are the same. Otherwise a mask with 16 ones for each word that differs: never store it in an int. */
static inline u64 nameDifference(u128 a, u128 b)
{
    return ~equalWords(a, b);
}

/* 1 if the names are the same, otherwise 0. */
static inline s32 sameName(u128 a, u128 b)
{
    s32 same;
    /* matching device: written as == 0, the compiler would merge the test with the branch that uses the answer. */
    __asm__("sltiu %0,%1,1" : "=r"(same) : "r"(nameDifference(a, b)));
    return same;
}

/* 1 if the name is empty, otherwise 0. */
static inline s32 emptyName(u128 name)
{
    return sameName(name, 0);
}

/* 1 if the names are different, otherwise 0. */
static inline s32 differentName(u128 a, u128 b)
{
    s32 different;
    __asm__("nor %0,$0,%1\n\tsltu %0,$0,%0" : "=r"(different) : "r"(equalWords(a, b)));
    return different;
}

/* sameName with the last two instructions in one piece. */
static inline s32 sameNameAsm2(u128 a, u128 b)
{
    s32 same;
    __asm__("nor %0,$0,%1\n\tsltiu %0,%0,1" : "=r"(same) : "r"(equalWords(a, b)));
    return same;
}

/* sameName with the last three instructions in one piece. */
static inline s32 sameNameAsm3(u128 a, u128 b)
{
    s32 same;
    __asm__("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(same) : "r"(m2c_ee_pceqw(a, b)));
    return same;
}

/* sameName with all four instructions in one piece. */
static inline s32 sameNameAsm4(u128 a, u128 b)
{
    s32 same;
    __asm__("pceqw %0,%1,%2\n\tppach %0,$0,%0\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(same) : "r"(a), "r"(b));
    return same;
}

/* emptyName with all four instructions in one piece. volatile: several of them in a row keep their order. */
static inline s32 emptyNameAsm4(u128 name)
{
    s32 same;
    __asm__ volatile("pceqw %0,%1,$0\n\tppach %0,$0,%0\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(same) : "r"(name));
    return same;
}

#endif
