#include "common.h"
#include "m2c_ee_packed.h"

/* matching device: insert the scalar bits without a numeric conversion.
 * The subsequent copy uses only the first three words of the interleave. */
#define interleave(scalar, vector) __extension__ ({ \
    s128 result; \
    asm("pextlw %0,%1,%2" : "=r"(result) : "r"(scalar), "r"(vector)); \
    result; \
})

f32 atoff(const char *);

/* The four insertion cases build a vector of float bits in the return register. */
s128 func_0029C30C(void *self, const char *text)
{
    /* The token copy assumes at most 63 characters before the separator.
     * The conversion reads the beginning of the token in the input string. */
    char token[64];
    /* matching device: pack two zero words and duplicate the defined lanes. */
    s128 pair = m2c_ee_ppacw_bits(0.0f, 0.0f);
    s128 value = m2c_ee_ppacw(pair, pair);
    int lane = 0;
    u32 c = *(const u8 *)text;
    while (c) {
        const char *p = text;
        char *dst = token;
        int current = (s8)c;
        while (current && current != ' ') {
            *dst++ = *p++;
            current = *p;
        }
        *dst = 0;
        /* matching device: pass the scalar bits to the four insertion paths. */
        register f32 x asm("t5") = atoff(text);
        switch (lane) {
        case 0:
            value = m2c_ee_pcpyld(m2c_ee_pcpyud(value, value), m2c_ee_prot3w(interleave(x, value)));
            break;
        case 1:
            value = m2c_ee_pcpyld(m2c_ee_pcpyud(value, value), interleave(x, value));
            break;
        case 2:
            value = m2c_ee_pcpyld(m2c_ee_prot3w(interleave(x, m2c_ee_pcpyud(value, value))), value);
            break;
        case 3:
            /* matching device: form the high pair from Z and the scalar low word. */
            value = m2c_ee_pcpyld(m2c_ee_prot3w(m2c_ee_ppacw_bits(x, value)), value);
            break;
        }
        ++lane;
        while (*p == ' ')
            ++p;
        text = p;
        c = *(const u8 *)p;
    }
    return value;
}
