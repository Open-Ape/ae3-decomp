/* matching device: -mno-check-zero-division and -fno-gcse keep the separate
 * remainder and quotient operations in the digit loop. */
#include "common.h"

void func_002B44C4(void *, const char *);
void func_002B450C(void *, const char *);
void func_002B4904(void *, const char *, f32);
int snprintf(char *, u32, const char *, ...);
int strcmp(const char *, const char *);
char *strcpy(char *, const char *);
extern char D_006F19C0[];
extern char D_006F19C8[];

/* The name format and the powers of ten suggest a group of digit displays. */
void func_0029BCF8(void *self, void *group, const char *format, s32 count, s32 number)
{
    char name[32] __attribute__((aligned(16)));
    /* matching device: keep the number and decimal place in saved registers. */
    register s32 value asm("s0");
    s32 i;
    void *target;
    register s32 place asm("s3");
    const char *pattern;
    s32 limit;

    value = number;
    if (count > 0) {
        i = 0;
        /* matching device: initialize the index before the decimal place. */
        __asm__("" : "+r"(i));
        place = 1;
        /* matching device: keep the first place value live at loop entry. */
        __asm__ volatile("" : : "r"(place));
        target = group;
        limit = count;
        pattern = format;
        do {
            snprintf(name, sizeof(name), pattern, place);
            if (strcmp(D_006F19C0, name) == 0)
                strcpy(name, D_006F19C8);
            if (i == 0 || value != 0) {
                /* matching device: transfer the remainder to the FPU through t6. */
                register s32 digit asm("t6") = value % 10;
                __asm__("" : "+r"(digit));
                func_002B4904(target, name, (f32)digit);
                func_002B450C(target, name);
            } else {
                func_002B44C4(target, name);
            }
            ++i;
            value /= 10;
            place *= 10;
        } while (i < limit);
    }
}
