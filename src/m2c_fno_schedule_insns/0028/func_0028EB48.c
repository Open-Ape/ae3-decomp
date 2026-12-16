/* matching device: compile with -fno-schedule-insns to retain retail instruction order. */
#include "common.h"

typedef struct {
    s32 unk0;
    s32 obj[96];
    s32 id[96];
} S_0028EB48;

s32 func_0038E4BC(s32 obj, s32 key);
void *func_0038EBA0(s32 obj, s32 id);

void *func_0028EB48(S_0028EB48 *p, s32 i, s32 key)
{
    s32 *arr = p->obj;
    s32 *e = (s32 *)(i * 4 + (s32)arr);
    void *r = 0;

    if (*e != 0) {
        s32 saved = e[96];
        /* matching device: reload the object before passing the lookup result. */
        register s32 id asm("a1") = saved;
        s32 obj = *e;
        if (saved == -1) {
            id = 0;
            if (key != 0) {
                s32 result = func_0038E4BC(obj, key);
                obj = *e;
                asm("" : "+r"(obj));
                id = result;
            }
        }
        r = func_0038EBA0(obj, id);
    }
    return r;
}
