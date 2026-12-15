/* Creates the shared 32-byte-entry table D_006AF340 on first use (0x464 bytes, constructor func_00508DE4),
   initialises entry i with func_00508804 and caches the pointer D_00649434[e->index] in the entry. */
#include "common.h"

typedef struct Entry {
    u8 pad[0x14];
    s32 index;
    void *ptr;
    s32 pad1c;
} Entry;

void *_Znwj(u32);
void func_00508DE4(void *);
void func_00508804(Entry *, s32, s32);
extern Entry *D_006AF340;
extern void **D_00649434;

void func_0024CF88(s32 i, s32 a, s32 b)
{
    Entry *e;
    if (D_006AF340 == 0) {
        void *p = _Znwj(0x464);
        func_00508DE4(p);
        D_006AF340 = p;
    }
    e = D_006AF340 + i;
    func_00508804(e, a, b);
    e->ptr = D_00649434[e->index];
}
