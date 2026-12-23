/* matching device: -fno-strict-aliasing for the overlapping name and path buffers. */
#include "common.h"
#include "m2c_macros.h"
typedef struct { s128 a,b; } Name;
Name Octaword_fromText(const char *);
int sprintf(char *, const char *, ...);
char *strcpy(char *, const char *);
int strncmp(const char *, const char *, u32);
extern const char D_006E6FB0[];
typedef struct { const char *file, *first, *second; s32 pad[2]; } Entry;
extern Entry D_006E7030[];
extern const char D_006E7240[];
extern const char D_006E7248[];
extern const char D_006E7250[];
extern const char D_006E7258[];

typedef int v4si __attribute__((vector_size(16)));

/* matching device: reduce the packed name comparison to a scalar. */
static inline int Equal(s128 lhs, s128 rhs) {
    v4si eq = __builtin_mips5900_pceqw((v4si)lhs, (v4si)rhs);
    int r;
    __asm__("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(r) : "r"(eq));
    return r;
}

void func_004F0850(void *out, void *arg1) {
    /* matching device: retain the result address across name comparisons. */
    register void *arg0 asm("s0") = out;
    char sp[0x80] __attribute__((aligned(16)));
    s128 var_t6;
    s128 var_t7_2;
    Entry *var_s1;
    const char *temp_s1;
    const char *temp_s1_2;
    s32 var_t5;
    s32 var_t5_2;
    const char *var_t7;

    var_s1 = D_006E7030;
    M2C_FIELD(arg0, s128 *, 0) = 0;
    M2C_FIELD(arg0, s128 *, 0x10) = 0;
    M2C_FIELD(arg0, s128 *, 0x20) = 0;
    M2C_FIELD(arg0, s128 *, 0x30) = 0;
    __asm__("" : "+r"(arg0));
    var_t7 = D_006E7030[0].file;
loop_1:
    if (var_t7 != 0) {
        *(Name *)((sp + 0x0)) = Octaword_fromText(var_s1->first);
        var_t5 = 0;
        if (Equal((s128) M2C_FIELD(arg1, s128 *, 0), M2C_FIELD(sp, s128 *, 0x0)) != 0) {
            var_t5 = Equal((s128) M2C_FIELD(arg1, s128 *, 0x10), M2C_FIELD(sp, s128 *, 0x10)) != 0;
        }
        if (var_t5 & 0xFF) {
            temp_s1 = var_s1->file;
            /* matching device: schedule the comparison arguments. */
            const char *prefix = D_006E6FB0;
            __asm__("" : "+r"(prefix));
            if (strncmp(temp_s1, prefix, 5) == 0) {
                strcpy((sp + 0x20), D_006E7248);
            } else {
                /* matching device: schedule format and text before the buffer address. */
                register const char *text asm("a2") = temp_s1;
                register const char *fmt asm("a1") = D_006E7240;
                __asm__("" : "+r"(fmt), "+r"(text));
                sprintf((sp + 0x20), fmt, text);
            }
            *(Name *)((sp + 0x40)) = Octaword_fromText((const char *)(sp + 0x20));
            var_t6 = M2C_FIELD(sp, s128 *, 0x50);
            var_t7_2 = M2C_FIELD(sp, s128 *, 0x40);
            M2C_FIELD(arg0, s128 *, 0) = var_t7_2;
            M2C_FIELD(arg0, s128 *, 0x10) = var_t6;
            *(Name *)((sp + 0x60)) = Octaword_fromText((const char *)D_006E7250);
            var_t6 = M2C_FIELD(sp, s128 *, 0x70);
            var_t7_2 = M2C_FIELD(sp, s128 *, 0x60);
            goto block_10;
        }
        *(Name *)((sp + 0x60)) = Octaword_fromText(var_s1->second);
        var_t5_2 = 0;
        if (Equal((s128) M2C_FIELD(arg1, s128 *, 0), M2C_FIELD(sp, s128 *, 0x60)) != 0) {
            var_t5_2 = Equal((s128) M2C_FIELD(arg1, s128 *, 0x10), M2C_FIELD(sp, s128 *, 0x70)) != 0;
        }
        if (var_t5_2 & 0xFF) {
            temp_s1_2 = var_s1->file;
            /* matching device: schedule the comparison arguments. */
            const char *prefix = D_006E6FB0;
            __asm__("" : "+r"(prefix));
            if (strncmp(temp_s1_2, prefix, 5) == 0) {
                strcpy((sp + 0x40), D_006E7248);
            } else {
                /* matching device: schedule format and text before the buffer address. */
                register const char *text asm("a2") = temp_s1_2;
                register const char *fmt asm("a1") = D_006E7240;
                __asm__("" : "+r"(fmt), "+r"(text));
                sprintf((sp + 0x40), fmt, text);
            }
            *(Name *)((sp + 0x20)) = Octaword_fromText((const char *)(sp + 0x40));
            var_t6 = M2C_FIELD(sp, s128 *, 0x30);
            var_t7_2 = M2C_FIELD(sp, s128 *, 0x20);
            M2C_FIELD(arg0, s128 *, 0) = var_t7_2;
            M2C_FIELD(arg0, s128 *, 0x10) = var_t6;
            *(Name *)((sp + 0x0)) = Octaword_fromText((const char *)D_006E7258);
            var_t6 = M2C_FIELD(sp, s128 *, 0x10);
            var_t7_2 = M2C_FIELD(sp, s128 *, 0x0);
block_10:
            M2C_FIELD(arg0, s128 *, 0x30) = var_t6;
            M2C_FIELD(arg0, s128 *, 0x20) = var_t7_2;
        } else {
            var_s1++;
            var_t7 = var_s1->file;
            goto loop_1;
        }
    }
}
