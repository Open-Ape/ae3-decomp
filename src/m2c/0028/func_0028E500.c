#include "common.h"
#include "m2c_macros.h"

extern const char D_00691FC0[], D_006EF3A8[];
int strcmp(const char *, const char *);
char *strcat(char *, const char *);

#ifdef VERSION_SCPS_15096
/* One or two rows of ten eight-byte entries. */
char *func_0028E500(char *self)
{
    self[0x36C] = 0;
    if (M2C_FIELD(self, s32 *, 0x328)) {
        s32 i;
        s32 len = 9;
        if (M2C_FIELD(self, s32 *, 0x238))
            len = 19;
        for (; len >= 0; --len) {
            if (strcmp(self + 0x46C + len * 8, D_00691FC0))
                break;
        }
        ++len;
        for (i = 0; i < len; ++i) {
            if (i == 10)
                strcat(self + 0x36C, D_006EF3A8);
            strcat(self + 0x36C, self + 0x46C + 8 * i);
        }
    }
    return self + 0x36C;
}
#else
/* The eight-byte fields appear to be strings. The output starts at 0x3B0. */
char *func_0028E500(char *self)
{
    self[0x3B0] = 0;

    if (M2C_FIELD(self, s32 *, 0x350)) {
        s32 n;
        if (M2C_FIELD(self, s32 *, 0x238))
            goto twice;
        n = M2C_FIELD(self, s32 *, 0x23C);
trim: ;

        s32 len = n - 1;
        if (len >= 0) {
            char *last = (char *)(8 * len + (u32)self) + 0x530;
            do {
                if (strcmp(last, D_00691FC0))
                    break;
                --len;
                last -= 8;
            } while (len >= 0);
        }
        ++len;
        if (len > 0) {
            /* matching device: keep the length live separately from the cursor. */
            s32 total = len;
            asm("" : "+r"(total));
            asm("" : "+r"(self));
            s32 i = 0;
            char *p = self + 0x530;
            do {
                if (i == M2C_FIELD(self, s32 *, 0x23C))
                    strcat(self + 0x3B0, D_006EF3A8);
                strcat(self + 0x3B0, p);
                ++i;
                p += 8;
            } while (i < total);
        }
        goto done;
twice:
        n = 2 * M2C_FIELD(self, s32 *, 0x23C);
        goto trim;
    }
done: ;
    /* matching device: form the result once from the receiver in s1. */
    register char *receiver asm("s1") = self;
    asm("" : "+r"(receiver));
    return receiver + 0x3B0;
}
#endif
