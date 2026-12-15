#include "common.h"

typedef struct { u8 pad[12]; int count; u8 gap[8]; char *items; } List;
void *func_0020B3F4(void *, void *);
int func_0020B468(char *);
int func_0020B470(void *);

void func_0035706C(List *list)
{
    int i = 0;
    if (list->count > 0) {
        do {
            int offset = i * 8;
            ++i;
            if (func_0020B470(list->items + offset)) {
                u32 value = *(u32 *)(func_0020B468(list->items + offset) + 0x4C);
                /* matching device: retain the unsigned byte test on the comparison */
                void *nil = 0;
                unsigned small = value < 2;
                asm volatile("" : "+r"(small));
                if (!(u8)small) {
                    func_0020B3F4(list->items + offset, nil);
                }
            }
        } while (i < list->count);
    }
}
