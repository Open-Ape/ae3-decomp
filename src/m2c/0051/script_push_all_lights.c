#include "common.h"

/* Each 0x30-byte record starts with two quadwords followed by one flag. */
typedef struct {
    s128 first, second;
    u8 flag;
} Record;

typedef struct {
    u8 pad00[8];
    u8 *records;
} Table;

extern Table *D_00649690;
void ***func_00281870(void);
s32 func_00281994(void ****);
s32 func_0027D520(void *);
void func_0027D5CC(void *, s32 *);
s32 func_0027D5AC(s32, s32);
u8 func_0027D0B4(s32, s32);
void func_0027D0D4(s32, s32, s32);
void func_0051399C(void *, u32, s32);

s32 script_push_all_lights(void)
{
    Record scratch;
    s32 owner = func_00281994((void ****)func_00281870());
    s32 count = func_0027D520((void *)owner);
    s32 ids[count];
    s32 *id;
    s32 i = 0;

    func_0027D5CC((void *)owner, ids);
    func_0051399C(&D_00649690->records, count, (s32)&scratch);
    if (count > 0) {
        id = ids;
        do {
            s32 offset = i * sizeof(Record);
            u8 *records = D_00649690->records;
            s128 *src = (s128 *)func_0027D5AC(owner, *id);
            s128 *dst = (s128 *)(records + offset);
            Record *entry;
            u8 flag;
            s32 current;

            dst[0] = src[0];
            i++;
            entry = (Record *)(D_00649690->records + offset);
            dst[1] = src[1];
            flag = func_0027D0B4(owner, *id);
            current = *id;
            /* matching device: keep the ID live with the flag destination before setting a2. */
            __asm__("" : "+r"(current) : "r"(entry));
            entry->flag = flag;
            id++;
            func_0027D0D4(owner, current, 1);
        } while (i < count);
    }
    return 0;
}
