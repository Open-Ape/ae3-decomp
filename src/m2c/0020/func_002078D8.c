#include "common.h"

typedef struct {
    u128 a, b;
} Name;

extern u8 *D_006478D0;
Name Octaword_fromText(const char *);
void func_00237DF0(void *, Name *);

void func_002078D8(const char *s) {
    /* matching device: retain the 32-byte prefix of the name buffer. */
    Name reserved;
    u8 *base = D_006478D0;
    Name n = Octaword_fromText(s);
    func_00237DF0(base + 0x80, &n);
}
