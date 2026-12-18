#include "common.h"

/* The three pointers and the element counts suggest two vectors of words. */
typedef struct { s32 *begin, *end, *limit; } Vec;
extern Vec D_00646540, D_0073A1E0;
extern s32 D_0073B1F0, D_0073A1D8;
extern char D_006DC618[];

void func_004C59CC(s32 *, s32 *, s32);
void func_004C5AFC(s32 *, s32);
void func_004CFB9C(s32 *, s32);
void func_00626C68(void *);
void func_00626C70(void *);
void func_00626D48(void *, void *);
void func_00627128(s32 *, void *, void *);

void func_001F1FFC(s32 initialize, s32 priority)
{
    /* matching device: align the temporary storage to a quadword. */
    u8 temp[0x30] __attribute__((aligned(16)));
    s32 priorityDiff = priority ^ 0xFFFF;
    if ((priorityDiff | (initialize ^ 1)) == 0) {
        func_00627128(&D_0073A1D8, D_006DC618, temp);
        D_0073A1E0.end = 0;
        D_00646540.begin = 0;
        D_00646540.end = 0;
        D_00646540.limit = 0;
        D_0073A1E0.begin = 0;
        D_0073A1E0.limit = 0;
        D_0073B1F0 = 0;
    }
    if ((priorityDiff | initialize) == 0) {
        func_004CFB9C(D_00646540.begin, D_00646540.limit - D_00646540.begin);
        func_004C59CC(D_0073A1E0.begin, D_0073A1E0.end, 0);
        func_004C5AFC(D_0073A1E0.begin, D_0073A1E0.limit - D_0073A1E0.begin);
        func_00626D48((void *)(D_0073A1D8 - 0xC), temp);
        func_00626C70(temp);
        func_00626C68(&D_0073A1D8);
    }
}
