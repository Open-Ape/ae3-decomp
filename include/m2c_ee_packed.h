#ifndef M2C_EE_PACKED_H
#define M2C_EE_PACKED_H
#include "common.h"

/* EE GCC 3.2 register modes. These helpers require real 128-bit input values. */
typedef int m2c_ee_v4si __attribute__((mode(V4SI)));
typedef short m2c_ee_v8hi __attribute__((mode(V8HI)));
typedef long m2c_ee_v2di __attribute__((mode(V2DI)));

/* Word lanes are listed low to high. ppacw(rs,rt) = {rt[0],rt[2],rs[0],rs[2]}. */
static inline s128 m2c_ee_ppacw(s128 rs, s128 rt)
{
    m2c_ee_v4si packed = __builtin_mips5900_ppacw((m2c_ee_v4si)rs, (m2c_ee_v4si)rt);
    return (s128)packed;
}

/* Bit-preserving scalar/float input route: each argument is evaluated once, with no C numeric conversion.
 * Scalar inputs do not define every 128-bit lane. The nested Vec4 pattern below uses only each scalar's low word.
 * This is a mnemonic intrinsic, not an encoded instruction blob or fixed-register implementation. */
#define m2c_ee_ppacw_bits(rs, rt) __extension__ ({ \
    s128 _m2c_ee_packed_result; \
    __asm__("ppacw %0,%1,%2" : "=r"(_m2c_ee_packed_result) : "r"(rs), "r"(rt)); \
    _m2c_ee_packed_result; \
})

/* Float bit patterns, including signed zero and NaN payloads, reach {x,y,z,w} unchanged. */
static inline s128 m2c_ee_vec4_bits(f32 x, f32 y, f32 z, f32 w)
{
    s128 zw = m2c_ee_ppacw_bits(w, z);
    s128 xy = m2c_ee_ppacw_bits(y, x);
    return m2c_ee_ppacw(zw, xy);
}

/* Each output word is all ones iff the corresponding input words are bitwise equal. */
static inline s128 m2c_ee_pceqw(s128 rs, s128 rt)
{
    m2c_ee_v4si eq = __builtin_mips5900_pceqw((m2c_ee_v4si)rs, (m2c_ee_v4si)rt);
    return (s128)eq;
}

/* Halfword lanes low to high: {rt[0],rt[2],rt[4],rt[6],rs[0],rs[2],rs[4],rs[6]}. */
static inline s128 m2c_ee_ppach(s128 rs, s128 rt)
{
    m2c_ee_v8hi packed = __builtin_mips5900_ppach((m2c_ee_v8hi)rs, (m2c_ee_v8hi)rt);
    return (s128)packed;
}

static inline s128 m2c_ee_por(s128 rs, s128 rt)
{
    m2c_ee_v2di result = __builtin_mips5900_por((m2c_ee_v2di)rs, (m2c_ee_v2di)rt);
    return (s128)result;
}

/* Rotates the low three words left; preserves word3: {rt[1],rt[2],rt[0],rt[3]}. */
static inline s128 m2c_ee_prot3w(s128 rt)
{
    m2c_ee_v4si result = __builtin_mips5900_prot3w((m2c_ee_v4si)rt);
    return (s128)result;
}

/* Doublewords low to high: {rs[1],rt[1]}. Operand order differs from pcpyld. */
static inline s128 m2c_ee_pcpyud(s128 rs, s128 rt)
{
    m2c_ee_v2di result = __builtin_mips5900_pcpyud((m2c_ee_v2di)rs, (m2c_ee_v2di)rt);
    return (s128)result;
}

/* Doublewords low to high: {rt[0],rs[0]}. */
static inline s128 m2c_ee_pcpyld(s128 rs, s128 rt)
{
    m2c_ee_v2di result = __builtin_mips5900_pcpyld((m2c_ee_v2di)rs, (m2c_ee_v2di)rt);
    return (s128)result;
}
/* Nonzero iff any word differs. This is a mask, not a canonical 0/1 boolean. */
static inline s64 m2c_ee_ne128(s128 rs, s128 rt)
{
    m2c_ee_v4si eq = __builtin_mips5900_pceqw((m2c_ee_v4si)rs, (m2c_ee_v4si)rt);
    s64 difference;
    __asm__("ppach %0,$0,%1\n\tnor %0,$0,%0" : "=r"(difference) : "r"(eq));
    return difference;
}

/* Canonical 0/1 flag. Keep the final reduction together when retail scheduling requires this form. */
static inline s64 m2c_ee_eq128(s128 rs, s128 rt)
{
    m2c_ee_v4si eq = __builtin_mips5900_pceqw((m2c_ee_v4si)rs, (m2c_ee_v4si)rt);
    s64 equal;
    __asm__("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(equal) : "r"(eq));
    return equal;
}
#endif
