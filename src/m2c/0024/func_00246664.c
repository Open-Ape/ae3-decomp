#include "common.h"
#include "mmi.h"

struct Vec;
struct BdIter { struct Vec *p; };

extern void func_0024DA28(struct BdIter *);
extern void func_0024DAC0(struct BdIter *);
extern s32 func_0024DC84(struct BdIter *, const char *);
extern s32 func_00252BC4(void **, void *, const char *, const char *);
extern void **func_00252E1C(void);
extern s32 snprintf(char *, u32, const char *, ...);
extern const char D_006EA730[], D_006EA740[], D_006EA748[];

s32 func_00246664(const char *stage)
{
    char path[0x80];
    /* matching device: reserve the full 16-byte iterator slot. Only the first pointer is used. */
    struct BdIter it[4];
    s32 empty = 0;
    s32 result;

    /* matching device: preserve both uses of stage while preparing the path buffer. */
    register const s128 *name asm("t6") = (const s128 *)stage;
    register const char *text asm("a3");
    register char *buffer asm("a0");

    /* matching device: keep the aligned name loads separate from the string argument. */
    __asm__("" : "+r"(name));
    text = stage;
    buffer = path;
    /* matching device: prepare the string argument before the empty-name check. */
    __asm__("" : "+r"(text));
    if (EQ128_ZERO(name[0]))
        empty = EQ128_ZERO(name[1]) != 0;

    result = 0;
    if (!(u8)empty) {
        void **manager;
        s32 found;

        snprintf(buffer, sizeof(path), D_006EA730, text);
        manager = func_00252E1C();
        func_0024DA28(it);
        func_00252BC4(manager, it, path, D_006EA740);
        found = func_0024DC84(it, D_006EA748);
        func_0024DAC0(it);
        result = found;
    }
    return result;
}
