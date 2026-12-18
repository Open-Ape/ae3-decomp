/* matching device: -Os -G0 -fforce-addr -fno-strict-aliasing preserves the load and store order. */
#include "common.h"
#include "m2c_macros.h"

int atexit(void (*)(void));
s32 func_0049BF08(s32, s32, s32);
void func_00626C68(void *);
void func_00626C70(void *);
void func_00626D48(void *, void *);
typedef struct String String;
String *func_00627718(void **, const s32 *);
extern u8 D_0072BFB4;
extern s8 D_00731F08;
extern void *D_00731F10;
typedef struct { s32 len, cap, refs; u8 text[1]; } EmptyRep;
extern EmptyRep D_00772900;
void func_0016F4F8(void);

const char *func_0016F0D8(void **self) {
    /* matching device: preserve the alignment of the local buffer. */
    u8 allocator[0x10] __attribute__((aligned(16)));
    s32 copy;
    void *cursor;
    void *list;
    void *src;
    const char *result;

    result = NULL;
    list = *self;
    if ((u32) M2C_FIELD(list, u32 *, 0x10) < (u32) ((s32) (M2C_FIELD(list, s32 *, 8) - M2C_FIELD(list, s32 *, 4)) >> 2)) {
        if (D_00731F08 == 0) {
            /* matching device: keep the string representation address available for the reference count. */
            EmptyRep *rep = &D_00772900;
            D_00731F10 = rep->text;
            rep->refs++;
            func_00626C70(allocator);
            D_00731F08 = 1;
            atexit(&func_0016F4F8);
        }
        src = *self;
        func_0049BF08((s32)&copy, (s32)src, M2C_FIELD(src, s32 *, 4) + (M2C_FIELD(src, s32 *, 0x10) * 4));
        func_00627718(&D_00731F10, &copy);
        func_00626D48((void *)(copy - 0xC), allocator);
        func_00626C70(allocator);
        func_00626C68(&copy);
        u8 *text = (u8 *)D_00731F10;
        cursor = *self;
        /* matching device: read the string and cursor before incrementing the index. */
        __asm__ volatile("" ::: "memory");
        M2C_FIELD(cursor, s32 *, 0x10) = (s32) (M2C_FIELD(cursor, s32 *, 0x10) + 1);
        /* matching device: leave the text pointer live across the cursor update. */
        asm("" : "+r"(text) : : "memory");
        s32 len;
        /* matching device: schedule the length read between the two parts of the byte address. */
        __asm__("lw %0,%1" : "=r"(len) : "m"(M2C_FIELD(text, s32 *, -0xC)));
        u8 ch = D_0072BFB4;
        text[len] = ch;
        result = D_00731F10;
    }
    return result;
}
