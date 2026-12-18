#include "common.h"
#include "m2c_macros.h"

s32 DIntr(void);
s32 func_0043FBF0(void);

/* The list head and 16-byte records are inferred from the two byte links. */
/* matching device: reload the head when splicing the new record. */
extern volatile s32 D_0062EB90;
extern u8 *D_0062EB94;
extern u8 *D_0062EB98;
extern s32 D_0062EB9C;
extern s32 D_0062EBA0;

s32 func_00101160(s32 arg0, s32 arg1, u16 arg2, u16 arg3, u8 arg4, u8 arg5)
{
    s32 wasEnabled;
    u8 index;
    u8 nextIndex;
    s32 result = -1;
    void *record;
    void *head;

    if (D_0062EB9C < D_0062EBA0) {
        wasEnabled = DIntr();
        index = D_0062EB98[D_0062EB9C];
        record = D_0062EB94 + (index * 0x10);
        M2C_FIELD(record, u8 *, 2) = arg4;
        M2C_FIELD(record, u8 *, 3) = arg5;
        M2C_FIELD(record, s32 *, 8) = arg0;
        M2C_FIELD(record, s32 *, 0xC) = arg1;
        M2C_FIELD(record, u16 *, 4) = arg2;
        M2C_FIELD(record, u16 *, 6) = arg3;
        if (D_0062EB90 < 0) {
            M2C_FIELD(record, u8 *, 0) = index;
            M2C_FIELD(record, u8 *, 1) = index;
        } else {
            u8 *base = D_0062EB94;
            head = base + (D_0062EB90 * 0x10);
            nextIndex = M2C_FIELD(head, u8 *, 1);
            u8 *next = base + (nextIndex * 0x10);
            M2C_FIELD(record, u8 *, 0) = (u8) D_0062EB90;
            M2C_FIELD(record, u8 *, 1) = nextIndex;
            M2C_FIELD(head, u8 *, 1) = index;
            *next = index;
        }
        D_0062EB90 = index;
        D_0062EB9C += 1;
        if (wasEnabled != 0) {
            func_0043FBF0();
        }
        result = index;
    }
    return result;
}
