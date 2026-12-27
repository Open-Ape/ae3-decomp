#include "m2c_ee_packed.h"

extern int snprintf(char *, unsigned int, const char *, ...);
extern const char D_007139A0[];

static inline float lane(s128 v)
{
    union { int bits; float value; } word;
    __asm__("sll %0,%1,0" : "=&r"(word.bits) : "r"(v));
    return word.value;
}

#define ROW(v) lane(v), lane(m2c_ee_prot3w(v)), \
               lane(m2c_ee_pcpyud(v, 0)), lane(m2c_ee_prot3w(m2c_ee_pcpyud(v, 0)))

/* Writes a 4x4 matrix as text into a buffer of 1024 characters; probably the constructor copy for derived classes, not
 * used. */
int MatrixText_construct_base(char *out, const s128 *matrix)
{
    return snprintf(out, 1024, D_007139A0,
                    ROW(matrix[0]), ROW(matrix[1]), ROW(matrix[2]), ROW(matrix[3]));
}

/* Writes a 4x4 matrix as text into a buffer of 1024 characters; probably the constructor for complete objects, not used. */
int MatrixText_construct(char *out, const s128 *matrix)
{
    return snprintf(out, 1024, D_007139A0,
                    ROW(matrix[0]), ROW(matrix[1]), ROW(matrix[2]), ROW(matrix[3]));
}
