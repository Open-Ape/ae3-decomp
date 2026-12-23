#include "common.h"
#include "m2c_macros.h"
#include "mmi.h"
#include "quadword_pair.h"

s32 func_002364E8(const void *);
s32 *func_002716BC(void);
s32 func_00290EC4(s32);
void Octaword_fromText(QuadwordPair *, const char *);
s32 func_003713F8(void *, const QuadwordPair *);
QuadwordPair *func_003714A0(QuadwordPair *, s32 *, void *);
char *strcat(char *, const char *);
char *strcpy(char *, const char *);

/* Each eight-byte entry starts with the text used to construct a name. */
typedef struct { const char *text; s32 unknown; } Entry;
extern s32 D_00647C38;
extern u8 *D_00691FD8;
extern const char D_006E5988[], D_006E5998[], D_006E59A0[], D_006E59A8[];
extern Entry D_006E5B78[];

static inline int sameName(const QuadwordPair *a, const QuadwordPair *b)
{
    int same = 0;
    s128 right = b->words[0];
    s128 left = a->words[0];
    if (EQ128(left, right)) {
        s128 high = b->words[1];
        same = EQ128(a->words[1], high) != 0;
    }
    return same;
}

s32 func_002282B4(s32 code)
{
    /* The three name addresses are 0, 0x20 and 0x80 bytes into the local frame. */
    struct {
        QuadwordPair current, key;
        char text[64];
        QuadwordPair other;
    } local;
    /* matching device: reuse s0 for the lookup table and the constructed name. */
    register void *work asm("s0");
    QuadwordPair *key = &local.key;
    s32 index, result, found;
    /* matching device: keep the common threshold test in t7. */
    register s32 below asm("t7");

    work = func_002716BC();
    /* matching device: keep the owner across construction of the key. */
    __asm__("" : "+r"(work));
    Octaword_fromText(key, D_006E5988);
    func_003714A0(&local.current, work, key);
    if (code & 0xFF000000) {
        const char *text = D_006E5B78[code >> 24].text;
        index = code & 15;
        /* matching device: reuse the selector register for the stack buffer address. */
        code = (s32)local.text;
        Octaword_fromText(key, text);
        s32 offset = func_00290EC4((s32)key) << 6;
        index *= 0x70;
        /* matching device: keep the item offset in a saved register across strcpy. */
        __asm__("" : "+r"(index));
        /* matching device: form the 64-byte record address in t6. */
        register u8 *table asm("t6") = D_00691FD8;
        work = M2C_FIELD(table + offset, char **, 0x20);
        char *copy = strcpy((char *)code, D_006E5998);
        /* matching device: delay the addition until the copy has returned. */
        __asm__("" : "+r"(index) : "r"(copy));
        work = (char *)work + index;
        /* matching device: keep the source pointer in s0 before the call. */
        __asm__("" : "+r"(work));
        strcat((char *)code, work);
        work = func_002716BC();
        Octaword_fromText(key, (char *)code);
        found = func_003713F8(work, key);
        goto lowByte;
    }

    switch (code) {
    case 0:
    case 1:
        result = 1;
        break;
    case 2 ... 28:
        Octaword_fromText(key, D_006E59A0);
        int same = sameName(&local.current, &local.key);
        result = 1;
        if (!(same & 0xFF)) {
            work = &local.other;
            index = func_00290EC4((s32)&local.current);
            Octaword_fromText(work, D_006E5B78[code].text);
            result = func_00290EC4((s32)work) < index;
        }
        break;
    case 29:
        work = &local.other;
        Octaword_fromText(work, D_006E59A8);
        result = func_002364E8(work) == 0;
        break;
    case 30:
        Octaword_fromText(&local.other, D_006E59A0);
        found = sameName(&local.current, &local.other);
lowByte:
        result = found & 0xFF;
        break;
    default:
        result = 0;
        break;
    case 32:
        below = D_00647C38 < 300;
        /* matching device: retain the shared inversion for all threshold cases. */
        __asm__("" : "+r"(below));
threshold:
        result = below ^ 1;
        break;
    case 33: below = D_00647C38 < 310; goto threshold;
    case 34: below = D_00647C38 < 320; goto threshold;
    case 35: below = D_00647C38 < 330; goto threshold;
    case 36: below = D_00647C38 < 340; goto threshold;
    case 37: below = D_00647C38 < 350; goto threshold;
    case 38: below = D_00647C38 < 360; goto threshold;
    case 39: below = D_00647C38 < 370; goto threshold;
    case 40: below = D_00647C38 < 380; goto threshold;
    }
    return result;
}
